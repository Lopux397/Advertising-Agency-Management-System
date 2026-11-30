#include "../headers/projectDialogHelpers.h"
#include "../headers/designService.h"
#include "../headers/copywritingService.h"
#include "../headers/promotionService.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/logger.h"
#include "ui_addServiceDialog.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include <algorithm>
#include <exception>
#include <functional>
#include <memory>
#include <ranges>
#include <string>
#include <vector>
#include <utility>

using namespace MainWindowUtils;

namespace ProjectDialogHelpers
{
void reportDialogException(QDialog* dialog, const QString& context, const std::exception& error) noexcept
{
    try
    {
        Logger::logEmergency(LogLevel::ERROR, context.toUtf8().toStdString() + ": " + error.what());
    }
    catch (...) {}

    try
    {
        QMessageBox::critical(dialog, context,
                              QStringLiteral("Не удалось выполнить операцию:\n%1")
                                  .arg(QString::fromUtf8(error.what())));
    }
    catch (...) {}
}

void reportUnknownDialogException(QDialog* dialog, const QString& context) noexcept
{
    try
    {
        Logger::logEmergency(LogLevel::ERROR, context.toUtf8().toStdString() + ": unknown non-standard exception");
    }
    catch (...) {}

    try
    {
        QMessageBox::critical(dialog, context,
                              QStringLiteral("Произошла неизвестная ошибка. Подробности записаны в logs/agency.log."));
    }
    catch (...) {}
}

template <typename Callback>
auto guardedDialogSlot(QDialog* dialog, QString context, Callback callback)
{
    // A concrete zero-argument lambda is required here. Qt cannot reliably
    // introspect a generic lambda when connecting it to a signal such as clicked(bool).
    return [dialog, context = std::move(context), callback = std::move(callback)]() mutable
    {
        try
        {
            std::invoke(callback);
        }
        catch (const std::exception& error)
        {
            reportDialogException(dialog, context, error);
        }
        catch (...)
        {
            reportUnknownDialogException(dialog, context);
        }
    };
}

template <typename Argument, typename Callback>
auto guardedDialogSlot(QDialog* dialog, QString context, Callback callback)
{
    // Keep signal argument types explicit (int/double) for Qt's functor traits.
    return [dialog, context = std::move(context), callback = std::move(callback)](Argument argument) mutable
    {
        try
        {
            std::invoke(callback, argument);
        }
        catch (const std::exception& error)
        {
            reportDialogException(dialog, context, error);
        }
        catch (...)
        {
            reportUnknownDialogException(dialog, context);
        }
    };
}

ServicePtr cloneService(const Service& service)
{
    const int id = service.getId();
    const auto& specialists = service.getSpecialistIds();

    if (const auto* design = dynamic_cast<const DesignService*>(&service))
        return DesignService::restore(id, design->getName(), design->getDescription(), specialists,
                                      design->getPricePerUnit(), design->getQuantity(), design->getComplexity());
    if (const auto* copywriting = dynamic_cast<const CopywritingService*>(&service))
        return CopywritingService::restore(id, copywriting->getName(), copywriting->getDescription(), specialists,
                                           copywriting->getPricePerThousandWords(), copywriting->getWordCount());
    if (const auto* promotion = dynamic_cast<const PromotionService*>(&service))
        return PromotionService::restore(id, promotion->getName(), promotion->getDescription(), specialists,
                                         promotion->getPricePerChannel(), promotion->getChannelCount(), promotion->getDurationMonths());

    return nullptr;
}

int serviceTypeIndex(const Service& service)
{
    const std::string_view type = service.getType();
    if (type == "DesignService") return 0;
    if (type == "CopywritingService") return 1;
    if (type == "PromotionService") return 2;
    return 0;
}

ServicePtr showServiceDialog(QWidget* parent,
                             const Collection<Specialist>& specialists,
                             const Service* existingService)
{
    QDialog dialog(parent);
    Ui::AddServiceDialog form;
    form.setupUi(&dialog);

    const bool editing = existingService != nullptr;
    form.dialogTitleLabel->setText(editing ? QStringLiteral("Редактирование услуги") : QStringLiteral("Новая услуга"));
    dialog.setWindowTitle(editing ? QStringLiteral("Редактирование услуги") : QStringLiteral("Новая услуга"));
    form.addButton->setText(editing ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));
    form.specialistsListWidget->setSelectionMode(QAbstractItemView::MultiSelection);

    for (const auto& specialist : specialists)
    {
        const QString label = QStringLiteral("%1 — %2")
                                  .arg(fromUtf8(specialist.getName()), specialistTypeText(specialist.getSpecialization()));
        auto* item = new QListWidgetItem(label, form.specialistsListWidget);
        item->setData(Qt::UserRole, specialist.getId());
        if (existingService && std::ranges::find(existingService->getSpecialistIds(), specialist.getId()) != existingService->getSpecialistIds().end())
            item->setSelected(true);
    }

    if (existingService)
    {
        form.serviceTypeComboBox->setCurrentIndex(serviceTypeIndex(*existingService));
        form.serviceTypeComboBox->setEnabled(false); // Тип уже созданной услуги не меняем.
        form.serviceNameEdit->setText(fromUtf8(existingService->getName()));
        form.serviceDescriptionEdit->setPlainText(fromUtf8(existingService->getDescription()));

        if (const auto* design = dynamic_cast<const DesignService*>(existingService))
        {
            form.designPricePerUnitSpinBox->setValue(design->getPricePerUnit());
            form.designQuantitySpinBox->setValue(design->getQuantity());
            form.designComplexityComboBox->setCurrentIndex(static_cast<int>(design->getComplexity()));
        }
        else if (const auto* copywriting = dynamic_cast<const CopywritingService*>(existingService))
        {
            form.pricePerThousandWordsSpinBox->setValue(copywriting->getPricePerThousandWords());
            form.wordCountSpinBox->setValue(copywriting->getWordCount());
        }
        else if (const auto* promotion = dynamic_cast<const PromotionService*>(existingService))
        {
            form.pricePerChannelSpinBox->setValue(promotion->getPricePerChannel());
            form.channelCountSpinBox->setValue(promotion->getChannelCount());
            form.durationMonthsSpinBox->setValue(promotion->getDurationMonths());
        }
    }

    auto updateParameterPage = [&form](int index)
    {
        form.serviceParametersStack->setCurrentIndex(std::clamp(index, 0, 2));
    };
    QObject::connect(form.serviceTypeComboBox, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Выбор типа услуги"), updateParameterPage));

    auto calculateDisplayedCost = [&form]()
    {
        double value = 0.0;
        switch (form.serviceTypeComboBox->currentIndex())
        {
        case 0:
        {
            const double multiplier[] = {1.0, 1.5, 2.0};
            const int complexity = std::clamp(form.designComplexityComboBox->currentIndex(), 0, 2);
            value = form.designPricePerUnitSpinBox->value() * form.designQuantitySpinBox->value() * multiplier[complexity];
            break;
        }
        case 1:
            value = form.pricePerThousandWordsSpinBox->value() * form.wordCountSpinBox->value() / 1000.0;
            break;
        case 2:
            value = form.pricePerChannelSpinBox->value() * form.channelCountSpinBox->value() * form.durationMonthsSpinBox->value();
            break;
        default:
            break;
        }
        form.serviceCostValueLabel->setText(money(value));
    };

    QObject::connect(form.designPricePerUnitSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<double>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](double) { calculateDisplayedCost(); }));
    QObject::connect(form.designQuantitySpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](int) { calculateDisplayedCost(); }));
    QObject::connect(form.designComplexityComboBox, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](int) { calculateDisplayedCost(); }));
    QObject::connect(form.pricePerThousandWordsSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<double>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](double) { calculateDisplayedCost(); }));
    QObject::connect(form.wordCountSpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](int) { calculateDisplayedCost(); }));
    QObject::connect(form.pricePerChannelSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<double>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](double) { calculateDisplayedCost(); }));
    QObject::connect(form.channelCountSpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](int) { calculateDisplayedCost(); }));
    QObject::connect(form.durationMonthsSpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Расчёт стоимости услуги"), [calculateDisplayedCost](int) { calculateDisplayedCost(); }));
    updateParameterPage(form.serviceTypeComboBox->currentIndex());
    calculateDisplayedCost();

    QObject::connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(form.addButton, &QPushButton::clicked, &dialog,
                     guardedDialogSlot(&dialog, QStringLiteral("Проверка данных услуги"), [&form, &dialog]()
    {
        if (form.serviceNameEdit->text().trimmed().isEmpty())
        {
            QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"), QStringLiteral("Введите название услуги."));
            form.serviceNameEdit->setFocus();
            return;
        }
        if (form.specialistsListWidget->selectedItems().isEmpty())
        {
            const auto answer = QMessageBox::question(&dialog, QStringLiteral("Специалисты не назначены"),
                                                      QStringLiteral("У услуги не назначен ни один специалист. Продолжить?"),
                                                      QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (answer != QMessageBox::Yes)
                return;
        }
        dialog.accept();
    }));

    if (dialog.exec() != QDialog::Accepted)
        return nullptr;

    std::vector<int> specialistIds;
    specialistIds.reserve(static_cast<std::size_t>(form.specialistsListWidget->selectedItems().size()));
    for (const QListWidgetItem* item : form.specialistsListWidget->selectedItems())
        specialistIds.push_back(item->data(Qt::UserRole).toInt());

    const std::string name = toStdString(form.serviceNameEdit->text());
    const std::string description = form.serviceDescriptionEdit->toPlainText().toStdString();
    const int id = existingService ? existingService->getId() : -1;

    switch (form.serviceTypeComboBox->currentIndex())
    {
    case 0:
        if (editing)
            return DesignService::restore(id, name, description, specialistIds,
                                          form.designPricePerUnitSpinBox->value(), form.designQuantitySpinBox->value(),
                                          static_cast<DifLevels>(form.designComplexityComboBox->currentIndex()));
        return std::make_unique<DesignService>(name, description, specialistIds,
                                               form.designPricePerUnitSpinBox->value(), form.designQuantitySpinBox->value(),
                                               static_cast<DifLevels>(form.designComplexityComboBox->currentIndex()));
    case 1:
        if (editing)
            return CopywritingService::restore(id, name, description, specialistIds,
                                               form.pricePerThousandWordsSpinBox->value(), form.wordCountSpinBox->value());
        return std::make_unique<CopywritingService>(name, description, specialistIds,
                                                    form.pricePerThousandWordsSpinBox->value(), form.wordCountSpinBox->value());
    case 2:
        if (editing)
            return PromotionService::restore(id, name, description, specialistIds,
                                             form.pricePerChannelSpinBox->value(), form.channelCountSpinBox->value(),
                                             form.durationMonthsSpinBox->value());
        return std::make_unique<PromotionService>(name, description, specialistIds,
                                                  form.pricePerChannelSpinBox->value(), form.channelCountSpinBox->value(),
                                                  form.durationMonthsSpinBox->value());
    default:
        return nullptr;
    }
}

std::optional<Date> askForActualEndDate(QWidget* parent, const std::optional<Date>& currentDate, const Date& minimumDate)
{
    QDialog dialog(parent);
    dialog.setWindowTitle(QStringLiteral("Фактическое завершение проекта"));
    dialog.setMinimumWidth(360);
    dialog.setStyleSheet(QStringLiteral("QDialog { background-color: #363b74; color: white; font-family: 'Segoe UI'; } QLabel { color: white; } QDateEdit { background: #41467e; color: white; border: 1px solid #8050A0; border-radius: 7px; padding: 6px; } QPushButton { background: #673888; color: white; border: 1px solid #8050A0; border-radius: 6px; padding: 6px 12px; } QPushButton#confirmDateButton { background: #ef4f91; border: none; font-weight: bold; }"));

    auto* layout = new QVBoxLayout(&dialog);
    auto* label = new QLabel(QStringLiteral("Укажите фактическую дату завершения:"), &dialog);
    auto* dateEdit = new QDateEdit(&dialog);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat(QStringLiteral("dd.MM.yyyy"));
    const QDate today = QDate::currentDate();
    const QDate earliestDate = toQDate(minimumDate);
    if (earliestDate > today)
    {
        QMessageBox::warning(parent, QStringLiteral("Невозможно завершить проект"),
                             QStringLiteral("Фактическая дата завершения не может быть раньше даты начала и позже сегодняшнего дня. Дата начала проекта находится в будущем."));
        return std::nullopt;
    }

    dateEdit->setMinimumDate(earliestDate);
    dateEdit->setMaximumDate(today);
    QDate initialDate = currentDate ? toQDate(*currentDate) : today;
    if (initialDate < earliestDate)
        initialDate = earliestDate;
    if (initialDate > today)
        initialDate = today;
    dateEdit->setDate(initialDate);
    layout->addWidget(label);
    layout->addWidget(dateEdit);

    auto* buttons = new QHBoxLayout;
    buttons->addStretch();
    auto* ok = new QPushButton(QStringLiteral("Сохранить"), &dialog);
    ok->setObjectName(QStringLiteral("confirmDateButton"));
    auto* cancel = new QPushButton(QStringLiteral("Отмена"), &dialog);
    buttons->addWidget(ok);
    buttons->addWidget(cancel);
    layout->addLayout(buttons);

    QObject::connect(ok, &QPushButton::clicked, &dialog, &QDialog::accept);
    QObject::connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return std::nullopt;
    return toDate(dateEdit->date());
}

} // namespace ProjectDialogHelpers

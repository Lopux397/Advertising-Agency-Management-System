#include "../headers/projectDialogHelpers.h"
#include "../headers/agencySystem.h"
#include "../headers/designService.h"
#include "../headers/copywritingService.h"
#include "../headers/promotionService.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/logger.h"
#include "../exceptions/validationException.h"
#include "ui_addServiceDialog.h"
#include "ui_addProjectDialog.h"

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
#include <QTableWidget>
#include <QStringList>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <cstdio>
#include <exception>
#include <functional>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace MainWindowUtils;

namespace ProjectDialogHelpers
{
namespace
{
void reportDialogException(QDialog* dialog, const QString& context, const std::exception& error) noexcept
{
    Logger::logEmergency(LogLevel::Error, error.what());
    try
    {
        QMessageBox::critical(dialog, context,
                              QStringLiteral("Не удалось выполнить операцию:\n%1")
                                  .arg(QString::fromUtf8(error.what())));
    }
    catch (...) // Обработчик ошибки не должен выбрасывать исключения, даже если Qt не может показать диалог.
    {
        std::fputs("[ERROR] Could not display a project-dialog exception.\n", stderr);
        std::fflush(stderr);
    }
}

void reportUnknownDialogException(QDialog* dialog, const QString& context) noexcept
{
    Logger::logEmergency(LogLevel::Error, "Unknown non-standard exception in a project dialog");
    try
    {
        QMessageBox::critical(dialog, context,
                              QStringLiteral("Произошла неизвестная ошибка. Подробности записаны в logs/agency.log."));
    }
    catch (...) // Обработчик ошибки не должен выбрасывать исключения, даже если Qt не может показать диалог.
    {
        std::fputs("[ERROR] Could not display an unknown project-dialog exception.\n", stderr);
        std::fflush(stderr);
    }
}

template <typename Callback>
auto guardedDialogSlot(QDialog* dialog, QString context, Callback callback)
{
    return [dialog, context = std::move(context), callback = std::move(callback)]() mutable
    {
        try
        {
            std::invoke(callback);
        }
        catch (const std::exception& error) // Обработчик сигнала Qt должен регистрировать стандартные исключения и исключения предметной области.
        {
            reportDialogException(dialog, context, error);
        }
        catch (...) // Обработчик сигнала Qt должен также перехватывать исключения нестандартных типов.
        {
            reportUnknownDialogException(dialog, context);
        }
    };
}

template <typename Argument, typename Callback>
auto guardedDialogSlot(QDialog* dialog, QString context, Callback callback)
{
    return [dialog, context = std::move(context), callback = std::move(callback)](Argument argument) mutable
    {
        try
        {
            std::invoke(callback, argument);
        }
        catch (const std::exception& error) // Обработчик сигнала Qt должен регистрировать стандартные исключения и исключения предметной области.
        {
            reportDialogException(dialog, context, error);
        }
        catch (...) // Обработчик сигнала Qt должен также перехватывать исключения нестандартных типов.
        {
            reportUnknownDialogException(dialog, context);
        }
    };
}

int serviceTypeIndex(const Service& service)
{
    const std::string_view type = service.getType();
    if (type == "DesignService") return 0;
    if (type == "CopywritingService") return 1;
    if (type == "PromotionService") return 2;
    throw ValidationException("Unsupported service type");
}

void populateSpecialistList(Ui::AddServiceDialog& form,
                            const Collection<Specialist>& specialists,
                            const Service* existingService)
{
    for (const auto& specialist : specialists)
    {
        const QString label = QStringLiteral("%1 — %2")
                                  .arg(fromUtf8(specialist.getName()), specialistTypeText(specialist.getSpecialization()));
        auto item = std::make_unique<QListWidgetItem>(label);
        item->setData(Qt::UserRole, specialist.getId());
        if (existingService && std::ranges::find(existingService->getSpecialistIds(), specialist.getId()) !=
                                   existingService->getSpecialistIds().end())
        {
            item->setSelected(true);
        }
        form.specialistsListWidget->addItem(item.release());
    }
}

void populateExistingService(Ui::AddServiceDialog& form, const Service* existingService)
{
    if (!existingService)
        return;

    form.serviceTypeComboBox->setCurrentIndex(serviceTypeIndex(*existingService));
    form.serviceTypeComboBox->setEnabled(false);
    form.serviceNameEdit->setText(fromUtf8(existingService->getName()));
    form.serviceDescriptionEdit->setPlainText(fromUtf8(existingService->getDescription()));

    if (const auto* design = dynamic_cast<const DesignService*>(existingService))
    {
        form.designPricePerUnitSpinBox->setValue(design->getPricePerUnit());
        form.designQuantitySpinBox->setValue(design->getQuantity());
        form.designComplexityComboBox->setCurrentIndex(std::to_underlying(design->getComplexity()));
        return;
    }
    if (const auto* copywriting = dynamic_cast<const CopywritingService*>(existingService))
    {
        form.pricePerThousandWordsSpinBox->setValue(copywriting->getPricePerThousandWords());
        form.wordCountSpinBox->setValue(copywriting->getWordCount());
        return;
    }
    if (const auto* promotion = dynamic_cast<const PromotionService*>(existingService))
    {
        form.pricePerChannelSpinBox->setValue(promotion->getPricePerChannel());
        form.channelCountSpinBox->setValue(promotion->getChannelCount());
        form.durationMonthsSpinBox->setValue(promotion->getDurationMonths());
    }
}

void updateDisplayedServiceCost(Ui::AddServiceDialog& form)
{
    constexpr std::array<double, 3> designMultipliers{1.0, 1.5, 2.0};
    double value = 0.0;
    switch (form.serviceTypeComboBox->currentIndex())
    {
    case 0:
    {
        const int complexity = std::clamp(form.designComplexityComboBox->currentIndex(), 0, 2);
        value = form.designPricePerUnitSpinBox->value() * form.designQuantitySpinBox->value() *
                designMultipliers[static_cast<std::size_t>(complexity)];
        break;
    }
    case 1:
        value = form.pricePerThousandWordsSpinBox->value() * form.wordCountSpinBox->value() / 1000.0;
        break;
    case 2:
        value = form.pricePerChannelSpinBox->value() * form.channelCountSpinBox->value() *
                form.durationMonthsSpinBox->value();
        break;
    default:
        break;
    }
    form.serviceCostValueLabel->setText(money(value));
}

void connectServiceCostSignals(Ui::AddServiceDialog& form, QDialog& dialog)
{
    const auto context = QStringLiteral("Расчёт стоимости услуги");
    QObject::connect(form.designPricePerUnitSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<double>(&dialog, context, [&form](double) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.designQuantitySpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, context, [&form](int) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.designComplexityComboBox, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, context, [&form](int) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.pricePerThousandWordsSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<double>(&dialog, context, [&form](double) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.wordCountSpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, context, [&form](int) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.pricePerChannelSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<double>(&dialog, context, [&form](double) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.channelCountSpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, context, [&form](int) { updateDisplayedServiceCost(form); }));
    QObject::connect(form.durationMonthsSpinBox, qOverload<int>(&QSpinBox::valueChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, context, [&form](int) { updateDisplayedServiceCost(form); }));
}

std::vector<int> selectedSpecialistIds(const Ui::AddServiceDialog& form)
{
    std::vector<int> ids;
    const auto selectedItems = form.specialistsListWidget->selectedItems();
    ids.reserve(static_cast<std::size_t>(selectedItems.size()));
    for (const QListWidgetItem* item : selectedItems)
        ids.push_back(item->data(Qt::UserRole).toInt());
    return ids;
}

ServicePtr createServiceFromForm(const Ui::AddServiceDialog& form,
                                 const Service* existingService,
                                 const std::vector<int>& specialistIds)
{
    const std::string name = toStdString(form.serviceNameEdit->text());
    const std::string description = form.serviceDescriptionEdit->toPlainText().toStdString();
    const int id = existingService ? existingService->getId() : -1;
    const auto complexity = static_cast<DifLevels>(form.designComplexityComboBox->currentIndex());

    switch (form.serviceTypeComboBox->currentIndex())
    {
    case 0:
        if (existingService)
            return DesignService::restore(id, name, description, specialistIds,
                                          form.designPricePerUnitSpinBox->value(), form.designQuantitySpinBox->value(), complexity);
        return std::make_unique<DesignService>(name, description, specialistIds,
                                               form.designPricePerUnitSpinBox->value(), form.designQuantitySpinBox->value(), complexity);
    case 1:
        if (existingService)
            return CopywritingService::restore(id, name, description, specialistIds,
                                               form.pricePerThousandWordsSpinBox->value(), form.wordCountSpinBox->value());
        return std::make_unique<CopywritingService>(name, description, specialistIds,
                                                    form.pricePerThousandWordsSpinBox->value(), form.wordCountSpinBox->value());
    case 2:
        if (existingService)
            return PromotionService::restore(id, name, description, specialistIds,
                                             form.pricePerChannelSpinBox->value(), form.channelCountSpinBox->value(),
                                             form.durationMonthsSpinBox->value());
        return std::make_unique<PromotionService>(name, description, specialistIds,
                                                  form.pricePerChannelSpinBox->value(), form.channelCountSpinBox->value(),
                                                  form.durationMonthsSpinBox->value());
    default:
        throw ValidationException("A valid service type must be selected");
    }
}

void validateServiceForm(Ui::AddServiceDialog& form, QDialog& dialog)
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
}

void addServiceToProject(QDialog& dialog,
                         ServiceList& workingServices,
                         const Collection<Specialist>& specialists,
                         const std::function<void()>& refreshServiceTable)
{
    ServicePtr service = showServiceDialog(&dialog, specialists);
    if (!service)
        return;
    workingServices.push_back(std::move(service));
    refreshServiceTable();
}

void editServiceInProject(QDialog& dialog,
                          Ui::AddProjectDialog& form,
                          ServiceList& workingServices,
                          const Collection<Specialist>& specialists,
                          const std::function<void()>& refreshServiceTable)
{
    const int row = form.projectServicesTable->currentRow();
    if (row < 0 || row >= form.projectServicesTable->rowCount())
        return;

    const auto* idItem = form.projectServicesTable->item(row, 0);
    if (!idItem)
        throw ValidationException("The selected service row has no service identifier");

    const int serviceId = idItem->data(Qt::UserRole).toInt();
    const auto it = std::ranges::find_if(workingServices, [serviceId](const ServicePtr& service)
    {
        return service && service->getId() == serviceId;
    });
    if (it == workingServices.end())
        return;

    ServicePtr replacement = showServiceDialog(&dialog, specialists, it->get());
    if (!replacement)
        return;
    *it = std::move(replacement);
    refreshServiceTable();
}

void removeServiceFromProject(QDialog& dialog,
                              Ui::AddProjectDialog& form,
                              ServiceList& workingServices,
                              const std::function<void()>& refreshServiceTable)
{
    const int row = form.projectServicesTable->currentRow();
    if (row < 0 || row >= form.projectServicesTable->rowCount())
        return;

    const auto* idItem = form.projectServicesTable->item(row, 0);
    if (!idItem)
        throw ValidationException("The selected service row has no service identifier");

    const int serviceId = idItem->data(Qt::UserRole).toInt();
    const auto answer = QMessageBox::question(&dialog, QStringLiteral("Удаление услуги"),
                                              QStringLiteral("Удалить выбранную услугу из проекта?"),
                                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    std::erase_if(workingServices, [serviceId](const ServicePtr& service)
    {
        return service && service->getId() == serviceId;
    });
    refreshServiceTable();
}
} // анонимное пространство имён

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

    throw ValidationException("Unsupported service type");
}

ServicePtr showServiceDialog(QWidget* parent,
                             const Collection<Specialist>& specialists,
                             const Service* existingService)
{
    QDialog dialog(parent);
    Ui::AddServiceDialog form;
    form.setupUi(&dialog);

    const bool editing = existingService != nullptr;
    const QString title = editing ? QStringLiteral("Редактирование услуги") : QStringLiteral("Новая услуга");
    form.dialogTitleLabel->setText(title);
    dialog.setWindowTitle(title);
    form.addButton->setText(editing ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));
    form.specialistsListWidget->setSelectionMode(QAbstractItemView::MultiSelection);

    populateSpecialistList(form, specialists, existingService);
    populateExistingService(form, existingService);

    QObject::connect(form.serviceTypeComboBox, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
                     guardedDialogSlot<int>(&dialog, QStringLiteral("Выбор типа услуги"), [&form](int index)
    {
        form.serviceParametersStack->setCurrentIndex(std::clamp(index, 0, 2));
    }));

    connectServiceCostSignals(form, dialog);
    form.serviceParametersStack->setCurrentIndex(std::clamp(form.serviceTypeComboBox->currentIndex(), 0, 2));
    updateDisplayedServiceCost(form);

    QObject::connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(form.addButton, &QPushButton::clicked, &dialog,
                     guardedDialogSlot(&dialog, QStringLiteral("Проверка данных услуги"), [&form, &dialog]
    {
        validateServiceForm(form, dialog);
    }));

    if (dialog.exec() != QDialog::Accepted)
        return nullptr;

    const std::vector<int> specialistIds = selectedSpecialistIds(form);
    return createServiceFromForm(form, existingService, specialistIds);
}

std::optional<Date> askForActualEndDate(QWidget* parent, const std::optional<Date>& currentDate, const Date& minimumDate)
{
    const QDate today = QDate::currentDate();
    const QDate earliestDate = toQDate(minimumDate);
    if (earliestDate > today)
    {
        QMessageBox::warning(parent, QStringLiteral("Невозможно завершить проект"),
                             QStringLiteral("Фактическая дата завершения не может быть раньше даты начала и позже сегодняшнего дня. Дата начала проекта находится в будущем."));
        return std::nullopt;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle(QStringLiteral("Фактическое завершение проекта"));
    dialog.setMinimumWidth(360);
    dialog.setStyleSheet(QStringLiteral("QDialog { background-color: #363b74; color: white; font-family: 'Segoe UI'; } QLabel { color: white; } QDateEdit { background: #41467e; color: white; border: 1px solid #8050A0; border-radius: 7px; padding: 6px; } QPushButton { background: #673888; color: white; border: 1px solid #8050A0; border-radius: 6px; padding: 6px 12px; } QPushButton#confirmDateButton { background: #ef4f91; border: none; font-weight: bold; }"));

    QVBoxLayout layout(&dialog);
    QLabel label(QStringLiteral("Укажите фактическую дату завершения:"), &dialog);
    QDateEdit dateEdit(&dialog);
    dateEdit.setCalendarPopup(true);
    dateEdit.setDisplayFormat(QStringLiteral("dd.MM.yyyy"));
    dateEdit.setMinimumDate(earliestDate);
    dateEdit.setMaximumDate(today);

    QDate initialDate = currentDate ? toQDate(*currentDate) : today;
    if (initialDate < earliestDate)
        initialDate = earliestDate;
    if (initialDate > today)
        initialDate = today;
    dateEdit.setDate(initialDate);

    layout.addWidget(&label);
    layout.addWidget(&dateEdit);

    QHBoxLayout buttons;
    buttons.addStretch();
    QPushButton ok(QStringLiteral("Сохранить"), &dialog);
    ok.setObjectName(QStringLiteral("confirmDateButton"));
    QPushButton cancel(QStringLiteral("Отмена"), &dialog);
    buttons.addWidget(&ok);
    buttons.addWidget(&cancel);
    layout.addLayout(&buttons);

    QObject::connect(&ok, &QPushButton::clicked, &dialog, &QDialog::accept);
    QObject::connect(&cancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return std::nullopt;
    return toDate(dateEdit.date());
}

void refreshProjectServiceTable(QTableWidget* table,
                                QLabel* totalCostLabel,
                                const ServiceList& services,
                                const AgencySystem& agency)
{
    if (!table || !totalCostLabel)
        return;

    TableRefreshGuard tableUpdate(table);
    table->setRowCount(0);
    double total = 0.0;
    for (const auto& service : services)
    {
        if (!service)
            continue;

        const int row = table->rowCount();
        table->insertRow(row);
        QStringList assigned;
        for (const int specialistId : service->getSpecialistIds())
        {
            const auto* specialist = agency.getSpecialistManager().findSpecialistById(specialistId);
            if (specialist)
                assigned.push_back(fromUtf8(specialist->getName()));
        }

        setCell(table, row, 0, serviceTypeText(*service), service->getId());
        setCell(table, row, 1, fromUtf8(service->getName()));
        setCell(table, row, 2, assigned.isEmpty() ? QStringLiteral("Не назначены") : assigned.join(QStringLiteral(", ")));
        setCell(table, row, 3, money(service->calculateCost()));
        total += service->calculateCost();
    }

    totalCostLabel->setText(money(total));
}

void connectProjectServiceActions(QDialog* dialog,
                                  Ui::AddProjectDialog& form,
                                  ServiceList& workingServices,
                                  const Collection<Specialist>& specialists,
                                  std::function<void()> refreshServiceTable)
{
    if (!dialog)
        throw ValidationException("Project dialog is not available");

    QObject::connect(form.addServiceButton, &QPushButton::clicked, dialog,
                     guardedDialogSlot(dialog, QStringLiteral("Добавление услуги в проект"),
                                       [&dialogRef = *dialog, &form, &workingServices, &specialists, refreshServiceTable]
    {
        addServiceToProject(dialogRef, workingServices, specialists, refreshServiceTable);
    }));

    QObject::connect(form.editServiceButton, &QPushButton::clicked, dialog,
                     guardedDialogSlot(dialog, QStringLiteral("Редактирование услуги проекта"),
                                       [&dialogRef = *dialog, &form, &workingServices, &specialists, refreshServiceTable]
    {
        editServiceInProject(dialogRef, form, workingServices, specialists, refreshServiceTable);
    }));

    QObject::connect(form.removeServiceButton, &QPushButton::clicked, dialog,
                     guardedDialogSlot(dialog, QStringLiteral("Удаление услуги из проекта"),
                                       [&dialogRef = *dialog, &form, &workingServices, refreshServiceTable]
    {
        removeServiceFromProject(dialogRef, form, workingServices, refreshServiceTable);
    }));
}

} // пространство имён ProjectDialogHelpers

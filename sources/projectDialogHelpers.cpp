#include "../headers/projectDialogHelpers.h"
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
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <cstdio>
#include <exception>
#include <functional>
#include <memory>
#include <new>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace MainWindowUtils;

namespace ProjectDialogHelpers
{
namespace
{
// Преобразует исключение, возникшее в диалоговом окне, в понятное сообщение для пользователя.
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

// Вызывает обработчик диалогового окна с перехватом и обработкой возможных исключений.
template <typename Callback, typename... Arguments>
void invokeGuardedDialogCallback(QDialog* dialog,
                                 const QString& context,
                                 Callback& callback,
                                 Arguments&&... arguments)
{
    try
    {
        std::invoke(callback, std::forward<Arguments>(arguments)...);
    }
    catch (const ValidationException& error)
    {
        reportDialogException(dialog, context, error);
    }
    catch (const std::bad_alloc& error)
    {
        reportDialogException(dialog, context, error);
    }
    catch (const std::length_error& error)
    {
        reportDialogException(dialog, context, error);
    }
    catch (const std::bad_function_call& error)
    {
        reportDialogException(dialog, context, error);
    }
}

// Создаёт обработчик сигнала диалогового окна, который вызывает переданную функцию с перехватом исключений.
template <typename Callback>
auto guardedDialogSlot(QDialog* dialog, QString context, Callback callback)
{
    return [dialog, context = std::move(context), callback = std::move(callback)]() mutable
    {
        invokeGuardedDialogCallback(dialog, context, callback);
    };
}

// Создаёт обработчик сигнала диалогового окна, который вызывает переданную функцию с перехватом исключений.
template <typename Argument, typename Callback>
auto guardedDialogSlot(QDialog* dialog, QString context, Callback callback)
{
    return [dialog, context = std::move(context), callback = std::move(callback)](Argument argument) mutable
    {
        invokeGuardedDialogCallback(dialog, context, callback, argument);
    };
}

// Определяет индекс типа услуги для выбора соответствующего элемента интерфейса.
int serviceTypeIndex(const Service& service)
{
    const std::string_view type = service.getType();
    if (type == "DesignService") return 0;
    if (type == "CopywritingService") return 1;
    if (type == "PromotionService") return 2;
    throw ValidationException("Unsupported service type");
}

// Заполняет форму параметрами уже существующей услуги перед её редактированием.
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

// Пересчитывает и отображает стоимость выбранной услуги и общую стоимость проекта.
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

// Подключает сигналы полей услуги к обработчикам пересчёта стоимости.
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

// Создаёт объект услуги выбранного типа на основе значений формы.
ServicePtr createServiceFromForm(const Ui::AddServiceDialog& form,
                                 const Service* existingService)
{
    const std::string name = toStdString(form.serviceNameEdit->text());
    const std::string description = form.serviceDescriptionEdit->toPlainText().toStdString();
    const int id = existingService ? existingService->getId() : -1;
    // Назначение исполнителей теперь выполняется на уровне задач. Старые назначения
    // сохраняются при редактировании услуги для совместимости с прежними файлами.
    const std::vector<int> legacySpecialistIds = existingService
        ? existingService->getSpecialistIds() : std::vector<int>{};
    const auto complexity = static_cast<DifLevels>(form.designComplexityComboBox->currentIndex());

    switch (form.serviceTypeComboBox->currentIndex())
    {
    case 0:
        if (existingService)
            return DesignService::restore(id, name, description, legacySpecialistIds,
                                          form.designPricePerUnitSpinBox->value(), form.designQuantitySpinBox->value(), complexity);
        return std::make_unique<DesignService>(name, description, legacySpecialistIds,
                                               form.designPricePerUnitSpinBox->value(), form.designQuantitySpinBox->value(), complexity);
    case 1:
        if (existingService)
            return CopywritingService::restore(id, name, description, legacySpecialistIds,
                                               form.pricePerThousandWordsSpinBox->value(), form.wordCountSpinBox->value());
        return std::make_unique<CopywritingService>(name, description, legacySpecialistIds,
                                                    form.pricePerThousandWordsSpinBox->value(), form.wordCountSpinBox->value());
    case 2:
        if (existingService)
            return PromotionService::restore(id, name, description, legacySpecialistIds,
                                             form.pricePerChannelSpinBox->value(), form.channelCountSpinBox->value(),
                                             form.durationMonthsSpinBox->value());
        return std::make_unique<PromotionService>(name, description, legacySpecialistIds,
                                                  form.pricePerChannelSpinBox->value(), form.channelCountSpinBox->value(),
                                                  form.durationMonthsSpinBox->value());
    default:
        throw ValidationException("A valid service type must be selected");
    }
}

// Проверяет обязательные поля и допустимость параметров новой или редактируемой услуги.
void validateServiceForm(Ui::AddServiceDialog& form, QDialog& dialog)
{
    if (form.serviceNameEdit->text().trimmed().isEmpty())
    {
        QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"), QStringLiteral("Введите название услуги."));
        form.serviceNameEdit->setFocus();
        return;
    }

    dialog.accept();
}

// Добавляет созданную услугу в состав проекта и обновляет отображение его стоимости.
void addServiceToProject(QDialog& dialog,
                         ServiceList& workingServices,
                         const std::function<void()>& refreshServiceTable)
{
    ServicePtr service = showServiceDialog(&dialog);
    if (!service)
        return;
    workingServices.push_back(std::move(service));
    refreshServiceTable();
}

// Заменяет параметры существующей услуги данными из формы редактирования.
void editServiceInProject(QDialog& dialog,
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
    const auto it = std::ranges::find_if(workingServices, [serviceId](const ServicePtr& service)
    {
        return service && service->getId() == serviceId;
    });
    if (it == workingServices.end())
        return;

    ServicePtr replacement = showServiceDialog(&dialog, it->get());
    if (!replacement)
        return;
    *it = std::move(replacement);
    refreshServiceTable();
}

// Удаляет выбранную услугу из проекта и обновляет итоговую стоимость.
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

// Создаёт независимую копию услуги с сохранением её типа и параметров.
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

// Открывает диалог добавления или редактирования услуги и обрабатывает подтверждение пользователя.
ServicePtr showServiceDialog(QWidget* parent,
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
    // Исполнители назначаются на задачи, поэтому список специалистов в форме услуги
    // больше не используется. Скрытие устаревших элементов сохраняет совместимость UI-файла.
    form.labelSpecialists->hide();
    form.specialistsListWidget->hide();
    form.specialistsHintLabel->hide();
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

    return createServiceFromForm(form, existingService);
}

// Запрашивает у пользователя фактическую дату завершения проекта.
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

// Обновляет таблицу услуг проекта и отображает пересчитанную общую стоимость.
void refreshProjectServiceTable(QTableWidget* table,
                                QLabel* totalCostLabel,
                                const ServiceList& services)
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
        setCell(table, row, 0, serviceTypeText(*service), service->getId());
        setCell(table, row, 1, fromUtf8(service->getName()));
        setCell(table, row, 2, money(service->calculateCost()));
        total += service->calculateCost();
    }

    totalCostLabel->setText(money(total));
}

// Подключает кнопки и действия управления услугами проекта к соответствующим обработчикам.
void connectProjectServiceActions(QDialog* dialog,
                                  Ui::AddProjectDialog& form,
                                  ServiceList& workingServices,
                                  std::function<void()> refreshServiceTable)
{
    if (!dialog)
        throw ValidationException("Project dialog is not available");

    QObject::connect(form.addServiceButton, &QPushButton::clicked, dialog,
                     guardedDialogSlot(dialog, QStringLiteral("Добавление услуги в проект"),
                                       [&dialogRef = *dialog, &form, &workingServices, refreshServiceTable]
    {
        addServiceToProject(dialogRef, workingServices, refreshServiceTable);
    }));

    QObject::connect(form.editServiceButton, &QPushButton::clicked, dialog,
                     guardedDialogSlot(dialog, QStringLiteral("Редактирование услуги проекта"),
                                       [&dialogRef = *dialog, &form, &workingServices, refreshServiceTable]
    {
        editServiceInProject(dialogRef, form, workingServices, refreshServiceTable);
    }));

    QObject::connect(form.removeServiceButton, &QPushButton::clicked, dialog,
                     guardedDialogSlot(dialog, QStringLiteral("Удаление услуги из проекта"),
                                       [&dialogRef = *dialog, &form, &workingServices, refreshServiceTable]
    {
        removeServiceFromProject(dialogRef, form, workingServices, refreshServiceTable);
    }));
}

} // пространство имён ProjectDialogHelpers

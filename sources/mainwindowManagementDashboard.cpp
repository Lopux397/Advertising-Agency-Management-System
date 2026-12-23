#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementController.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"

#include "../headers/csvExport.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/validationException.h"

#include <QCheckBox>
#include <QCalendarWidget>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QMessageBox>
#include <QObject>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextEdit>
#include <QVBoxLayout>

#include <filesystem>
#include <cstddef>
#include <initializer_list>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace MainWindowUtils;
using namespace MainWindowManagementHelpers;

// Создаёт уведомления о приближающихся и просроченных сроках выполнения работ.
void MainWindowManagementController::createDeadlineNotifications()
{
    const QDate today = QDate::currentDate();
    const Date currentDate = fromQDate(today);
    bool hasNewNotifications = false;

    for (const auto& task : agency.getData().tasks)
    {
        if (!task.getAssignedSpecialistId().has_value())
            continue;
        if (task.getStatus() == TaskStatus::Completed || task.getStatus() == TaskStatus::Cancelled)
            continue;

        NotificationType type{};
        std::string message;
        if (const QDate dueDate = toQDateValue(task.getDueDate()); dueDate < today)
        {
            type = NotificationType::TaskOverdue;
            message = "Срок выполнения задачи истёк";
        }
        else if (today.daysTo(dueDate) == 2)
        {
            type = NotificationType::DeadlineApproaching;
            message = "До окончания срока выполнения задачи осталось два дня";
        }
        else
        {
            continue;
        }

        const DeadlineNotification notification{type, message, currentDate, task.getId(), today};
        notifyAssignedSpecialist(agency, *task.getAssignedSpecialistId(), notification, hasNewNotifications);
        notifyManagersAboutDeadline(agency, notification, hasNewNotifications);
    }

    if (hasNewNotifications)
        window.persistData();
}

// Перестраивает календарь по текущей дате и выбранным фильтрам.
void MainWindowManagementController::refreshCalendar()
{
    if (!calendar.tasksTable || !calendar.calendar)
        return;

    const QDate selectedDate = calendar.calendar->selectedDate();
    const bool specialistView = currentSession.getRole() == Role::Specialist;
    calendar.tasksTable->setSortingEnabled(false);
    calendar.tasksTable->setRowCount(0);

    appendTaskCalendarEvents(agency, calendar.tasksTable, selectedDate,
                             specialistView, currentSession.getSpecialistId());

    if (!specialistView)
    {
        appendProjectCalendarEvents(agency, calendar.tasksTable, selectedDate);
        appendCampaignCalendarEvents(agency, calendar.tasksTable, selectedDate);
    }

    calendar.tasksTable->setSortingEnabled(true);
}

// Обновляет финансовые показатели и сведения о расходах кампаний.
void MainWindowManagementController::refreshFinance()
{
    if (!finance.table || !finance.summaryLabel || !currentSession.isValid() ||
        !Authorization::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
        return;

    double allocatedTotal = 0.0;
    double spentTotal = 0.0;
    for (const auto& campaign : agency.getManagers().campaignManager.getCampaigns())
    {
        allocatedTotal += campaign.getBudget().getAllocatedAmount();
        spentTotal += campaign.getBudget().getSpentAmount();
    }
    finance.summaryLabel->setText(QStringLiteral(
        "Выделенный бюджет: %1 BYN    Фактические расходы: %2 BYN    Остаток: %3 BYN")
        .arg(allocatedTotal, 0, 'f', 2)
        .arg(spentTotal, 0, 'f', 2)
        .arg(allocatedTotal - spentTotal, 0, 'f', 2));

    finance.table->setSortingEnabled(false);
    finance.table->setRowCount(0);
    for (const auto& expense : agency.getManagers().campaignExpenseManager.getExpenses())
    {
        const AdvertisingCampaign* campaign = agency.getManagers().campaignManager.findCampaignById(expense.getCampaignId());
        const User* author = agency.getManagers().userManager.findUserById(expense.getCreatedByUserId());
        const int row = finance.table->rowCount();
        finance.table->insertRow(row);
        finance.table->setItem(row, 0, makeCell(QString::number(expense.getId()), expense.getId()));
        finance.table->setItem(row, 1, makeCell(toQDateValue(expense.getDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        finance.table->setItem(row, 2, makeCell(campaign ? QString::fromUtf8(campaign->getName().data(),
            static_cast<qsizetype>(campaign->getName().size())) : QStringLiteral("Неизвестная кампания")));
        finance.table->setItem(row, 3, makeCell(expenseCategoryText(expense.getCategory())));
        finance.table->setItem(row, 4, makeCell(QString::fromUtf8(expense.getDescription().data(),
            static_cast<qsizetype>(expense.getDescription().size()))));
        finance.table->setItem(row, 5, makeCell(QString::number(expense.getAmount(), 'f', 2)));
        finance.table->setItem(row, 6, makeCell(author ? QString::fromUtf8(author->getUsername().data(),
            static_cast<qsizetype>(author->getUsername().size())) : QStringLiteral("Неизвестный пользователь")));
    }
    finance.table->setSortingEnabled(true);
}

// Обновляет список уведомлений и их состояние прочтения.
void MainWindowManagementController::refreshNotifications()
{
    if (!notifications.table || !currentSession.isValid())
        return;

    createDeadlineNotifications();
    notifications.table->setSortingEnabled(false);
    notifications.table->setRowCount(0);
    int unreadCount = 0;
    for (const auto& notification : agency.getManagers().notificationManager.getNotifications())
    {
        if (notification.getRecipientUserId() != currentSession.getUserId())
            continue;
        if (!notification.isRead())
            ++unreadCount;

        const int row = notifications.table->rowCount();
        notifications.table->insertRow(row);
        notifications.table->setItem(row, 0, makeCell(QString::number(notification.getId()), notification.getId()));
        notifications.table->setItem(row, 1, makeCell(toQDateValue(notification.getCreatedDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        notifications.table->setItem(row, 2, makeCell(notificationTypeText(notification.getType())));
        notifications.table->setItem(row, 3, makeCell(QString::fromUtf8(notification.getMessage().data(),
            static_cast<qsizetype>(notification.getMessage().size()))));
        notifications.table->setItem(row, 4, makeCell(notification.isRead() ? QStringLiteral("Прочитано") : QStringLiteral("Новое")));
    }
    notifications.table->setSortingEnabled(true);
    notifications.navigationButton->setText(unreadCount > 0
        ? QStringLiteral("Уведомления (%1)").arg(unreadCount)
        : QStringLiteral("Уведомления"));
}

// Пересчитывает и отображает актуальные сводные показатели агентства.
void MainWindowManagementController::refreshReports()
{
    if (!currentSession.isValid() || !Authorization::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
        return;
    if (!reports.summaryLabel || !reports.workloadTable)
        return;

    const Date today = fromQDate(QDate::currentDate());
    const AgencyReport report = agency.getServices().reportService.buildAgencyReport(today);
    reports.summaryLabel->setText(
        QStringLiteral("Клиенты: %1    Специалисты: %2    Кампании: %3 (активных: %4)\n"
                       "Проекты: %5 (активных: %6)    Задачи: %7 (активных: %8, выполненных: %9, просроченных: %10)\n"
                       "Выделенный бюджет: %11 BYN    Расходы: %12 BYN    Остаток: %13 BYN")
            .arg(report.clientsCount).arg(report.specialistsCount)
            .arg(report.campaignsCount).arg(report.activeCampaignsCount)
            .arg(report.projectsCount).arg(report.activeProjectsCount)
            .arg(report.tasksCount).arg(report.activeTasksCount)
            .arg(report.completedTasksCount).arg(report.overdueTasksCount)
            .arg(report.allocatedBudget, 0, 'f', 2)
            .arg(report.spentBudget, 0, 'f', 2)
            .arg(report.remainingBudget, 0, 'f', 2));

    const QDate todayDate = QDate::currentDate();
    const QDate weekStart = todayDate.addDays(1 - todayDate.dayOfWeek());
    const QDate weekEnd = weekStart.addDays(6);
    reports.workloadTable->setSortingEnabled(false);
    reports.workloadTable->setRowCount(0);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive())
            continue;
        const SpecialistWorkload workload = agency.getServices().workloadService.calculateWorkload(
            specialist.getId(), fromQDate(weekStart), fromQDate(weekEnd), today);
        const int row = reports.workloadTable->rowCount();
        reports.workloadTable->insertRow(row);
        reports.workloadTable->setItem(row, 0, makeCell(QString::fromUtf8(specialist.getName().data(),
            static_cast<qsizetype>(specialist.getName().size()))));
        reports.workloadTable->setItem(row, 1, makeCell(QString::number(workload.activeTaskCount)));
        reports.workloadTable->setItem(row, 2, makeCell(QString::number(workload.completedTaskCount)));
        reports.workloadTable->setItem(row, 3, makeCell(QString::number(workload.overdueTaskCount)));
        reports.workloadTable->setItem(row, 4, makeCell(QString::number(workload.estimatedMinutes / 60.0, 'f', 1)));
        reports.workloadTable->setItem(row, 5, makeCell(QString::number(workload.recordedMinutes / 60.0, 'f', 1)));
        reports.workloadTable->setItem(row, 6, makeCell(QString::number(workload.utilizationPercent, 'f', 1)));
    }
    reports.workloadTable->setSortingEnabled(true);
}

// Отмечает выбранное уведомление как прочитанное.
void MainWindowManagementController::markSelectedNotificationRead()
{
    const int notificationId = window.selectedId(notifications.table);
    if (notificationId <= 0)
        return;
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().notificationManager.markAsRead(notificationId, *actor);
    agency.recordAudit(currentSession.getUserId(), "READ", "NOTIFICATION", notificationId,
                       "Notification marked as read");
    window.persistData();
    refreshNotifications();
}

// Экспортирует сформированный отчёт в файл CSV.
void MainWindowManagementController::exportReport()
{
    requireCurrentPermission(Permission::ViewAgencyReports);
    const QString fileName = QFileDialog::getSaveFileName(
        &window, QStringLiteral("Экспорт отчёта"), QStringLiteral("agency-report.csv"),
        QStringLiteral("CSV-файлы (*.csv)"));
    if (fileName.isEmpty())
        return;

    const Date today = fromQDate(QDate::currentDate());
    const AgencyReport report = agency.getServices().reportService.buildAgencyReport(today);
    std::vector<std::vector<std::string>> rows{
        {"Показатель", "Значение"},
        {"Клиенты", std::to_string(report.clientsCount)},
        {"Специалисты", std::to_string(report.specialistsCount)},
        {"Кампании", std::to_string(report.campaignsCount)},
        {"Активные кампании", std::to_string(report.activeCampaignsCount)},
        {"Проекты", std::to_string(report.projectsCount)},
        {"Активные проекты", std::to_string(report.activeProjectsCount)},
        {"Задачи", std::to_string(report.tasksCount)},
        {"Активные задачи", std::to_string(report.activeTasksCount)},
        {"Выполненные задачи", std::to_string(report.completedTasksCount)},
        {"Просроченные задачи", std::to_string(report.overdueTasksCount)},
        {"Выделенный бюджет", std::to_string(report.allocatedBudget)},
        {"Фактические расходы", std::to_string(report.spentBudget)},
        {"Остаток бюджета", std::to_string(report.remainingBudget)}
    };
    rows.emplace_back();
    rows.emplace_back(std::initializer_list<std::string>{
        "Специалист", "Активные задачи", "Выполненные", "Просроченные",
        "Планируемое время, мин.", "Фактическое время, мин.", "Загрузка, %"});
    const QDate todayDate = QDate::currentDate();
    const QDate weekStart = todayDate.addDays(1 - todayDate.dayOfWeek());
    const QDate weekEnd = weekStart.addDays(6);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive())
            continue;
        const auto workload = agency.getServices().workloadService.calculateWorkload(
            specialist.getId(), fromQDate(weekStart), fromQDate(weekEnd), today);
        rows.emplace_back(std::initializer_list<std::string>{
            std::string(specialist.getName()), std::to_string(workload.activeTaskCount),
            std::to_string(workload.completedTaskCount), std::to_string(workload.overdueTaskCount),
            std::to_string(workload.estimatedMinutes), std::to_string(workload.recordedMinutes),
            std::to_string(workload.utilizationPercent)});
    }

    CsvExport::write(pathFromQString(fileName), rows);
    agency.recordAudit(currentSession.getUserId(), "EXPORT", "REPORT", 0, "Agency report exported to CSV");
    QMessageBox::information(&window, QStringLiteral("Экспорт завершён"),
                             QStringLiteral("Отчёт сохранён в выбранный файл."));
}

// Открывает ввод новой записи об общении с клиентом и сохраняет её.
void MainWindowManagementController::addClientInteraction()
{
    requireCurrentPermission(Permission::ManageClients);
    const int clientId = window.selectedId(ui->clientsTable);
    const Client* client = agency.getManagers().clientManager.findClientById(clientId);
    if (client == nullptr)
    {
        QMessageBox::information(&window, QStringLiteral("История контактов"),
                                 QStringLiteral("Сначала выберите клиента в таблице."));
        return;
    }

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("История взаимодействия с клиентом"));
    dialog.setMinimumWidth(540);
    auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();
    auto* history = new QTextEdit(&dialog);
    history->setReadOnly(true);
    QString historyText;
    const auto interactions = agency.getManagers().clientInteractionManager.findByClient(clientId);
    for (const ClientInteraction* interaction : interactions)
    {
        const User* author = agency.getManagers().userManager.findUserById(interaction->getUserId());
        historyText += QStringLiteral("%1 — %2\n%3\nАвтор: %4\n\n")
            .arg(toQDateValue(interaction->getDate()).toString(QStringLiteral("dd.MM.yyyy")))
            .arg(interactionTypeText(interaction->getType()))
            .arg(QString::fromUtf8(interaction->getDescription().data(),
                                  static_cast<qsizetype>(interaction->getDescription().size())))
            .arg(author ? QString::fromUtf8(author->getUsername().data(),
                                           static_cast<qsizetype>(author->getUsername().size()))
                        : QStringLiteral("Неизвестный пользователь"));
    }
    history->setPlainText(historyText.isEmpty() ? QStringLiteral("Записей пока нет.") : historyText);
    layout->addWidget(history);

    auto* form = std::make_unique<QFormLayout>().release();
    auto* typeCombo = new QComboBox(&dialog);
    typeCombo->addItem(QStringLiteral("Звонок"), std::to_underlying(InteractionType::PhoneCall));
    typeCombo->addItem(QStringLiteral("Встреча"), std::to_underlying(InteractionType::Meeting));
    typeCombo->addItem(QStringLiteral("Электронное письмо"), std::to_underlying(InteractionType::Email));
    typeCombo->addItem(QStringLiteral("Переговоры"), std::to_underlying(InteractionType::Negotiation));
    typeCombo->addItem(QStringLiteral("Примечание"), std::to_underlying(InteractionType::Note));
    auto* description = new QTextEdit(&dialog);
    description->setMaximumHeight(70);
    auto* interactionDate = new QDateEdit(QDate::currentDate(), &dialog);
    interactionDate->setCalendarPopup(true);
    auto* hasNextContact = new QCheckBox(QStringLiteral("Назначить следующий контакт"), &dialog);
    auto* nextContactDate = new QDateEdit(QDate::currentDate().addDays(7), &dialog);
    nextContactDate->setCalendarPopup(true);
    nextContactDate->setEnabled(false);
    QObject::connect(hasNextContact, &QCheckBox::toggled, nextContactDate, &QDateEdit::setEnabled);
    form->addRow(QStringLiteral("Тип взаимодействия:"), typeCombo);
    form->addRow(QStringLiteral("Дата:"), interactionDate);
    form->addRow(QStringLiteral("Описание:"), description);
    form->addRow(hasNextContact);
    form->addRow(QStringLiteral("Следующий контакт:"), nextContactDate);
    layout->addLayout(form);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Close, &dialog);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const QString descriptionText = description->toPlainText().trimmed();
    if (descriptionText.isEmpty())
        throw ValidationException("Interaction description cannot be empty");
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (actor == nullptr)
        throw AuthorizationException("Current user account was not found");
    const std::optional<Date> nextDate = hasNextContact->isChecked()
        ? std::optional<Date>(fromQDate(nextContactDate->date())) : std::nullopt;
    const int interactionId = agency.getManagers().clientInteractionManager.addInteraction(
        clientId, *actor, static_cast<InteractionType>(typeCombo->currentData().toInt()),
        fromQDate(interactionDate->date()), descriptionText.toUtf8().toStdString(), nextDate);
    agency.recordAudit(currentSession.getUserId(), "CREATE", "CLIENT_INTERACTION", interactionId,
                       descriptionText.toUtf8().toStdString());
    window.persistData();
    QMessageBox::information(&window, QStringLiteral("История контактов"),
                             QStringLiteral("Запись о взаимодействии добавлена."));
}

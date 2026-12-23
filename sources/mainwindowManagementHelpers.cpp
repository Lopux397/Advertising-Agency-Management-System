#include "../headers/agencySystem.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"

#include <QAbstractItemView>
#include <QByteArray>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QObject>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextEdit>
#include <QWidget>

#include <algorithm>
#include <filesystem>
#include <memory>
#include <optional>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

using namespace MainWindowUtils;

namespace MainWindowManagementHelpers
{

// Преобразует из q дата.
Date fromQDate(const QDate& value)
{
    return Date(value.day(), value.month(), value.year());
}

// Выбирает цвет интерфейса в зависимости от уровня риска проекта.
QString projectRiskColor(ProjectIntelligence::RiskLevel level)
{
    using enum ProjectIntelligence::RiskLevel;
    switch (level)
    {
    case Low: return QStringLiteral("#4da879");
    case Moderate: return QStringLiteral("#b58a35");
    case High: return QStringLiteral("#d96b45");
    case Critical: return QStringLiteral("#d94464");
    }
    return QStringLiteral("#d94464");
}

// Преобразует статус задачи в текстовое обозначение для интерфейса.
QString taskStatusText(TaskStatus status)
{
    using enum TaskStatus;
    switch (status)
    {
    case New: return QStringLiteral("Новая");
    case Assigned: return QStringLiteral("Назначена");
    case InProgress: return QStringLiteral("В работе");
    case OnReview: return QStringLiteral("На проверке");
    case Completed: return QStringLiteral("Выполнена");
    case Blocked: return QStringLiteral("Заблокирована");
    case Cancelled: return QStringLiteral("Отменена");
    }
    return QStringLiteral("Неизвестно");
}

// Преобразует приоритет задачи в текстовое обозначение для интерфейса.
QString taskPriorityText(TaskPriority priority)
{
    using enum TaskPriority;
    switch (priority)
    {
    case Low: return QStringLiteral("Низкий");
    case Normal: return QStringLiteral("Обычный");
    case High: return QStringLiteral("Высокий");
    case Urgent: return QStringLiteral("Срочный");
    }
    return QStringLiteral("Неизвестно");
}

// Преобразует роль пользователя в читаемое название для интерфейса.
QString roleText(Role role)
{
    using enum Role;
    switch (role)
    {
    case Admin: return QStringLiteral("Администратор");
    case Manager: return QStringLiteral("Менеджер");
    case Specialist: return QStringLiteral("Специалист");
    }
    return QStringLiteral("Неизвестно");
}

// Преобразует тип взаимодействия с клиентом в текст для отображения.
QString interactionTypeText(InteractionType type)
{
    using enum InteractionType;
    switch (type)
    {
    case PhoneCall: return QStringLiteral("Звонок");
    case Meeting: return QStringLiteral("Встреча");
    case Email: return QStringLiteral("Электронное письмо");
    case Negotiation: return QStringLiteral("Переговоры");
    case Note: return QStringLiteral("Примечание");
    }
    return QStringLiteral("Неизвестно");
}

// Преобразует тип уведомления в текстовое обозначение.
QString notificationTypeText(NotificationType type)
{
    using enum NotificationType;
    switch (type)
    {
    case TaskAssigned: return QStringLiteral("Назначение задачи");
    case TaskReturned: return QStringLiteral("Возврат на доработку");
    case TaskSubmitted: return QStringLiteral("Проверка задачи");
    case DeadlineApproaching: return QStringLiteral("Приближение срока");
    case TaskOverdue: return QStringLiteral("Просрочка задачи");
    case TaskUpdated: return QStringLiteral("Изменение задачи");
    case General: return QStringLiteral("Общее");
    }
    return QStringLiteral("Неизвестно");
}

// Преобразует категорию расхода в читаемое текстовое значение.
QString expenseCategoryText(ExpenseCategory category)
{
    using enum ExpenseCategory;
    switch (category)
    {
    case AdvertisingPlacement: return QStringLiteral("Размещение рекламы");
    case Production: return QStringLiteral("Производство материалов");
    case Contractor: return QStringLiteral("Оплата подрядчиков");
    case Promotion: return QStringLiteral("Продвижение");
    case Other: return QStringLiteral("Прочие расходы");
    }
    return QStringLiteral("Неизвестно");
}

// Преобразует строку Qt в файловый путь std::filesystem::path.
std::filesystem::path pathFromQString(const QString& value)
{
#ifdef _WIN32
    return std::filesystem::path(value.toStdWString());
#else
    const QByteArray utf8 = value.toUtf8();
    return std::filesystem::path(utf8.constData());
#endif
}

// Преобразует дату предметной области в значение QDate для элементов интерфейса.
QDate toQDateValue(const Date& date)
{
    return QDate(date.getYear(), date.getMonth(), date.getDay());
}

// Проверяет, связана ли учётная запись специалиста с действующим активным пользователем.
bool hasActiveSpecialistAccount(const AgencySystem& agency, int specialistId)
{
    return std::ranges::any_of(agency.getData().users, [specialistId](const User& user)
    {
        return user.isActive() && user.getRole() == Role::Specialist &&
               user.getSpecialistId() == specialistId;
    });
}

// Настраивает таблицу дополнительного раздела интерфейса для отображения данных.
void prepareManagementTable(QTableWidget* table)
{
    applyAgencyTableStyle(table);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSortingEnabled(true);
}

// Создаёт элемент ячейки таблицы, записывая текст и идентификатор связанного объекта.
QTableWidgetItem* makeCell(const QString& text, int id)
{
    auto item = std::make_unique<QTableWidgetItem>(text);
    if (id >= 0)
        item->setData(Qt::UserRole, id);
    return item.release();
}

// Проверяет, существует ли уже уведомление, связанное с указанной задачей.
bool hasNotificationForTask(const AgencySystem& agency, int userId,
                            const DeadlineNotification& notification)
{
    return std::ranges::any_of(agency.getManagers().notificationManager.getNotifications(),
        [userId, &notification](const Notification& existing)
        {
            return existing.getRecipientUserId() == userId &&
                   existing.getType() == notification.type &&
                   existing.getRelatedTaskId() == notification.taskId &&
                   toQDateValue(existing.getCreatedDate()) == notification.comparisonDate;
        });
}

// Добавляет уведомление только в том случае, если аналогичное уведомление ещё не создано.
void addNotificationIfMissing(AgencySystem& agency, int userId,
                              const DeadlineNotification& notification, bool& hasNewNotifications)
{
    if (hasNotificationForTask(agency, userId, notification))
        return;

    agency.getManagers().notificationManager.addNotification(
        userId, notification.type, notification.message, notification.date, notification.taskId);
    hasNewNotifications = true;
}

// Создаёт уведомления менеджерам о приближающихся или нарушенных сроках.
void notifyManagersAboutDeadline(AgencySystem& agency,
                                 const DeadlineNotification& notification, bool& hasNewNotifications)
{
    for (const auto& user : agency.getData().users)
    {
        if (const bool isManager = user.getRole() == Role::Admin || user.getRole() == Role::Manager;
            !user.isActive() || !isManager)
            continue;

        addNotificationIfMissing(agency, user.getId(), notification, hasNewNotifications);
    }
}

// Отправляет уведомление специалисту, назначенному на задачу.
void notifyAssignedSpecialist(AgencySystem& agency, int specialistId,
                              const DeadlineNotification& notification, bool& hasNewNotifications)
{
    const auto user = std::ranges::find_if(agency.getData().users, [specialistId](const User& candidate)
    {
        return candidate.isActive() && candidate.getSpecialistId() == specialistId;
    });
    if (user == agency.getData().users.end())
        return;

    addNotificationIfMissing(agency, user->getId(), notification, hasNewNotifications);
}

// Уведомляет исполнителя о назначенной ему задаче.
void notifyAssignedTask(AgencySystem& agency, int specialistId, int taskId)
{
    const auto user = std::ranges::find_if(agency.getData().users, [specialistId](const User& candidate)
    {
        return candidate.isActive() && candidate.getSpecialistId() == specialistId;
    });
    if (user == agency.getData().users.end())
        return;

    agency.getManagers().notificationManager.addNotification(user->getId(), NotificationType::TaskAssigned,
        "Вам назначена новая задача", fromQDate(QDate::currentDate()), taskId);
}

// Уведомляет заинтересованных пользователей об изменении статуса задачи.
void notifyTaskStatusChanged(AgencySystem& agency, const Task& task,
                             TaskStatus status, TaskStatus previousStatus)
{
    if (!task.getAssignedSpecialistId().has_value())
        return;

    NotificationType notificationType = NotificationType::TaskUpdated;
    std::string notificationMessage = "Статус вашей задачи изменён";
    if (status == TaskStatus::Completed)
    {
        notificationMessage = "Результат задачи принят";
    }
    else if (status == TaskStatus::InProgress && previousStatus == TaskStatus::OnReview)
    {
        notificationType = NotificationType::TaskReturned;
        notificationMessage = "Задача возвращена на доработку";
    }

    const auto user = std::ranges::find_if(agency.getData().users, [&task](const User& candidate)
    {
        return candidate.isActive() &&
               candidate.getSpecialistId() == task.getAssignedSpecialistId();
    });
    if (user != agency.getData().users.end())
        agency.getManagers().notificationManager.addNotification(user->getId(), notificationType,
            notificationMessage, fromQDate(QDate::currentDate()), task.getId());
}

// Уведомляет менеджеров о передаче задачи на проверку.
void notifyManagersAboutReview(AgencySystem& agency, int taskId)
{
    const Date today = fromQDate(QDate::currentDate());
    for (const auto& user : agency.getData().users)
    {
        const bool isManager = user.getRole() == Role::Admin || user.getRole() == Role::Manager;
        if (user.isActive() && isManager)
            agency.getManagers().notificationManager.addNotification(user.getId(), NotificationType::TaskSubmitted,
                "Задача передана на проверку", today, taskId);
    }
}

// Добавляет calendar событие.
void addCalendarEvent(QTableWidget* table, const QString& type, const QString& event,
                      const QString& name, const QString& responsible, const QString& status)
{
    const int row = table->rowCount();
    table->insertRow(row);
    table->setItem(row, 0, makeCell(type));
    table->setItem(row, 1, makeCell(event));
    table->setItem(row, 2, makeCell(name));
    table->setItem(row, 3, makeCell(responsible));
    table->setItem(row, 4, makeCell(status));
}

// Добавляет в календарь события, связанные с задачами на выбранную дату.
void appendTaskCalendarEvents(const AgencySystem& agency, QTableWidget* table,
                              const QDate& selectedDate, bool specialistView,
                              const std::optional<int>& specialistId)
{
    for (const auto& task : agency.getData().tasks)
    {
        if (toQDateValue(task.getDueDate()) != selectedDate)
            continue;
        if (specialistView && task.getAssignedSpecialistId() != specialistId)
            continue;

        const Specialist* specialist = task.getAssignedSpecialistId().has_value()
            ? agency.getManagers().specialistManager.findSpecialistById(*task.getAssignedSpecialistId()) : nullptr;
        addCalendarEvent(table, QStringLiteral("Задача"), QStringLiteral("Срок выполнения"),
            QString::fromUtf8(task.getTitle().data(), static_cast<qsizetype>(task.getTitle().size())),
            specialist ? QString::fromUtf8(specialist->getName().data(),
                static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("Не назначен"),
            taskStatusText(task.getStatus()));
    }
}

// Добавляет в календарь события, связанные со сроками проектов.
void appendProjectCalendarEvents(const AgencySystem& agency, QTableWidget* table,
                                 const QDate& selectedDate)
{
    for (const auto& project : agency.getManagers().projectManager.getProjects())
    {
        const QString name = QString::fromUtf8(project.getName().data(),
            static_cast<qsizetype>(project.getName().size()));
        const QString status = projectStatusText(project.getStatus());
        if (toQDateValue(project.getStartDate()) == selectedDate)
            addCalendarEvent(table, QStringLiteral("Проект"), QStringLiteral("Начало проекта"),
                             name, QStringLiteral("—"), status);
        if (toQDateValue(project.getPlannedEndDate()) == selectedDate)
            addCalendarEvent(table, QStringLiteral("Проект"), QStringLiteral("Плановый срок завершения"),
                             name, QStringLiteral("—"), status);
        if (project.getActualEndDate().has_value() &&
            toQDateValue(*project.getActualEndDate()) == selectedDate)
            addCalendarEvent(table, QStringLiteral("Проект"), QStringLiteral("Фактическое завершение"),
                             name, QStringLiteral("—"), status);
    }
}

// Добавляет в календарь события, связанные с рекламными кампаниями.
void appendCampaignCalendarEvents(const AgencySystem& agency, QTableWidget* table,
                                  const QDate& selectedDate)
{
    for (const auto& campaign : agency.getManagers().campaignManager.getCampaigns())
    {
        const QString name = QString::fromUtf8(campaign.getName().data(),
            static_cast<qsizetype>(campaign.getName().size()));
        const QString status = campaignStatusText(campaign.getStatus());
        if (toQDateValue(campaign.getStartDate()) == selectedDate)
            addCalendarEvent(table, QStringLiteral("Кампания"), QStringLiteral("Начало кампании"),
                             name, QStringLiteral("—"), status);
        if (toQDateValue(campaign.getEndDate()) == selectedDate)
            addCalendarEvent(table, QStringLiteral("Кампания"), QStringLiteral("Завершение кампании"),
                             name, QStringLiteral("—"), status);
    }
}

// Заполняет список выбора услугами, с которыми может быть связана задача.
void populateTaskServiceCombo(const AgencySystem& agency, QComboBox* serviceCombo, int projectId)
{
    serviceCombo->clear();
    serviceCombo->addItem(QStringLiteral("Без привязки к услуге"), -1);
    const Project* project = agency.getManagers().projectManager.findProjectById(projectId);
    if (project == nullptr)
        return;

    for (const auto& service : project->getServices())
        serviceCombo->addItem(QString::fromUtf8(service->getName().data(),
            static_cast<qsizetype>(service->getName().size())), service->getId());
}

// Заполняет список исполнителей специалистами, подходящими для выбранной задачи.
void populateTaskAssigneeCombo(const AgencySystem& agency, QComboBox* assigneeCombo)
{
    assigneeCombo->clear();
    assigneeCombo->addItem(QStringLiteral("Не назначен"), -1);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive() || !hasActiveSpecialistAccount(agency, specialist.getId()))
            continue;
        assigneeCombo->addItem(QString::fromUtf8(specialist.getName().data(),
            static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    }
}

// Открывает диалог создания задачи и обрабатывает результат ввода пользователя.
std::optional<NewTaskDialogResult> showNewTaskDialog(
    QWidget* parent, AgencySystem& agency, int creatorUserId)
{
    const auto& projects = agency.getManagers().projectManager.getProjects();
    QDialog dialog(parent);
    dialog.setWindowTitle(QStringLiteral("Новая задача"));
    dialog.setMinimumWidth(470);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* projectCombo = new QComboBox(&dialog);
    for (const auto& project : projects)
        projectCombo->addItem(QString::fromUtf8(project.getName().data(),
            static_cast<qsizetype>(project.getName().size())), project.getId());

    auto* serviceCombo = new QComboBox(&dialog);
    populateTaskServiceCombo(agency, serviceCombo, projectCombo->currentData().toInt());
    QObject::connect(projectCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
        [&agency, serviceCombo, projectCombo](int)
        {
            populateTaskServiceCombo(agency, serviceCombo, projectCombo->currentData().toInt());
        });

    auto* titleEdit = new QLineEdit(&dialog);
    auto* descriptionEdit = new QTextEdit(&dialog);
    descriptionEdit->setMaximumHeight(90);
    auto* priorityCombo = new QComboBox(&dialog);
    priorityCombo->addItem(QStringLiteral("Низкий"), std::to_underlying(TaskPriority::Low));
    priorityCombo->addItem(QStringLiteral("Обычный"), std::to_underlying(TaskPriority::Normal));
    priorityCombo->addItem(QStringLiteral("Высокий"), std::to_underlying(TaskPriority::High));
    priorityCombo->addItem(QStringLiteral("Срочный"), std::to_underlying(TaskPriority::Urgent));

    auto* startDate = new QDateEdit(QDate::currentDate(), &dialog);
    auto* dueDate = new QDateEdit(QDate::currentDate().addDays(7), &dialog);
    startDate->setCalendarPopup(true);
    dueDate->setCalendarPopup(true);
    auto* estimate = new QSpinBox(&dialog);
    estimate->setRange(15, 100000);
    estimate->setSingleStep(30);
    estimate->setValue(480);
    auto* assigneeCombo = new QComboBox(&dialog);
    populateTaskAssigneeCombo(agency, assigneeCombo);

    form->addRow(QStringLiteral("Проект:"), projectCombo);
    form->addRow(QStringLiteral("Услуга:"), serviceCombo);
    form->addRow(QStringLiteral("Название:"), titleEdit);
    form->addRow(QStringLiteral("Описание:"), descriptionEdit);
    form->addRow(QStringLiteral("Приоритет:"), priorityCombo);
    form->addRow(QStringLiteral("Дата начала:"), startDate);
    form->addRow(QStringLiteral("Срок выполнения:"), dueDate);
    form->addRow(QStringLiteral("Планируемое время (мин.):"), estimate);
    form->addRow(QStringLiteral("Исполнитель:"), assigneeCombo);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return std::nullopt;

    const int serviceValue = serviceCombo->currentData().toInt();
    const std::optional<int> serviceId = serviceValue > 0
        ? std::optional<int>(serviceValue) : std::nullopt;
    const auto priority = static_cast<TaskPriority>(priorityCombo->currentData().toInt());

    return NewTaskDialogResult{
        Task::CreateData{
            projectCombo->currentData().toInt(), serviceId,
            titleEdit->text().trimmed().toUtf8().toStdString(),
            descriptionEdit->toPlainText().toUtf8().toStdString(),
            creatorUserId, priority, fromQDate(startDate->date()), fromQDate(dueDate->date()),
            estimate->value()
        },
        assigneeCombo->currentData().toInt()
    };
}
}

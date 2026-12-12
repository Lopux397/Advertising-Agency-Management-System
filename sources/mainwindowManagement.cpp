#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementController.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/passwordHasher.h"
#include "../headers/csvExporter.h"
#include "../headers/serviceEligibility.h"
#include "../headers/authorizationManager.h"
#include "../exceptions/authenticationException.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/validationException.h"
#include "ui_mainwindow.h"

#include <QByteArray>
#include <QCalendarWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QFileDialog>
#include <QGridLayout>
#include <QGroupBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QObject>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QSignalBlocker>
#include <QTabWidget>
#include <QTableWidget>
#include <QTextEdit>
#include <algorithm>
#include <format>
#include <memory>
#include <stdexcept>
#include <optional>
#include <ranges>
#include <string>
#include <utility>
#include <vector>
#include <filesystem>

using namespace MainWindowUtils;

namespace
{
Date fromQDate(const QDate& value)
{
    return Date(value.day(), value.month(), value.year());
}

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

std::filesystem::path pathFromQString(const QString& value)
{
#ifdef _WIN32
    return std::filesystem::path(value.toStdWString());
#else
    const QByteArray utf8 = value.toUtf8();
    return std::filesystem::path(utf8.constData());
#endif
}

QDate toQDateValue(const Date& date)
{
    return QDate(date.getYear(), date.getMonth(), date.getDay());
}

bool hasActiveSpecialistAccount(const AgencySystem& agency, int specialistId)
{
    return std::ranges::any_of(agency.getData().users, [specialistId](const User& user)
    {
        return user.isActive() && user.getRole() == Role::Specialist &&
               user.getSpecialistId() == specialistId;
    });
}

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

QTableWidgetItem* makeCell(const QString& text, int id = -1)
{
    auto item = std::make_unique<QTableWidgetItem>(text);
    if (id >= 0)
        item->setData(Qt::UserRole, id);
    return item.release();
}

struct DeadlineNotification
{
    NotificationType type{};
    std::string message;
    Date date;
    int taskId{};
    QDate comparisonDate;
};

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

void addNotificationIfMissing(AgencySystem& agency, int userId,
                              const DeadlineNotification& notification, bool& hasNewNotifications)
{
    if (hasNotificationForTask(agency, userId, notification))
        return;

    agency.getManagers().notificationManager.addNotification(
        userId, notification.type, notification.message, notification.date, notification.taskId);
    hasNewNotifications = true;
}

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

struct NewTaskDialogResult
{
    Task::CreateData taskData;
    int assigneeId{};
};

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

MainWindowManagementController::MainWindowManagementController(MainWindow& windowTemp)
    : window(windowTemp), agency(window.agency), ui(window.ui),
      currentSession(window.currentSession), dataLoaded(window.dataLoaded)
{
}


bool MainWindowManagementController::initializeUsersAndAuthenticate()
{
    while (agency.getData().users.empty())
    {
        QDialog dialog(&window);
        dialog.setWindowTitle(QStringLiteral("Первоначальная настройка"));
        dialog.setMinimumWidth(390);
        auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();
        auto* description = new QLabel(
            QStringLiteral("В системе пока нет учётных записей. Создайте первоначальную учётную запись администратора."),
            &dialog);
        description->setWordWrap(true);
        layout->addWidget(description);

        auto* form = std::make_unique<QFormLayout>().release();
        auto* usernameEdit = new QLineEdit(&dialog);
        auto* passwordEdit = new QLineEdit(&dialog);
        auto* confirmEdit = new QLineEdit(&dialog);
        passwordEdit->setEchoMode(QLineEdit::Password);
        confirmEdit->setEchoMode(QLineEdit::Password);
        form->addRow(QStringLiteral("Логин:"), usernameEdit);
        form->addRow(QStringLiteral("Пароль:"), passwordEdit);
        form->addRow(QStringLiteral("Повторите пароль:"), confirmEdit);
        layout->addLayout(form);

        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
        layout->addWidget(buttons);
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() != QDialog::Accepted)
            return false;
        if (passwordEdit->text() != confirmEdit->text())
        {
            QMessageBox::warning(&window, QStringLiteral("Проверка пароля"),
                                 QStringLiteral("Введённые пароли не совпадают. Повторите ввод."));
            continue;
        }

        const std::string username = usernameEdit->text().trimmed().toUtf8().toStdString();
        const std::string password = passwordEdit->text().toUtf8().toStdString();
        if (!window.runSafely(QStringLiteral("Создание первоначального администратора"), [this, &username, &password]
        {
            const int userId = agency.getManagers().userManager.createInitialAdmin(username, password);
            agency.recordAudit(userId, "CREATE", "USER", userId, "Initial administrator account created");
            window.persistData();
        }))
            continue;
    }

    while (true)
    {
        QDialog dialog(&window);
        dialog.setWindowTitle(QStringLiteral("Вход в систему"));
        dialog.setMinimumWidth(360);
        auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();
        auto* heading = new QLabel(QStringLiteral("Система управления рекламным агентством"), &dialog);
        QFont headingFont = heading->font();
        headingFont.setBold(true);
        heading->setFont(headingFont);
        layout->addWidget(heading);

        auto* form = std::make_unique<QFormLayout>().release();
        auto* usernameEdit = new QLineEdit(&dialog);
        auto* passwordEdit = new QLineEdit(&dialog);
        passwordEdit->setEchoMode(QLineEdit::Password);
        form->addRow(QStringLiteral("Логин:"), usernameEdit);
        form->addRow(QStringLiteral("Пароль:"), passwordEdit);
        layout->addLayout(form);

        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Войти"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Выход"));
        layout->addWidget(buttons);
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() != QDialog::Accepted)
            return false;

        try
        {
            const std::string username = usernameEdit->text().trimmed().toUtf8().toStdString();
            const std::string password = passwordEdit->text().toUtf8().toStdString();
            currentSession = agency.getAuthManager().authenticate(username, password);
            agency.recordAudit(currentSession.getUserId(), "LOGIN", "USER", currentSession.getUserId(), "Successful login");
            return true;
        }
        catch (const AuthenticationException& error)
        {
            agency.logWarning(std::string("Authentication failed: ") + error.what());
            QMessageBox::warning(&window, QStringLiteral("Ошибка авторизации"),
                                 QStringLiteral("Неверный логин или пароль, либо учётная запись заблокирована."));
        }
    }
}

void MainWindowManagementController::initializeManagementPages()
{
    int navigationIndex = std::max(0, ui->verticalLayout->count() - 1);
    auto addNavigationButton = [this, &navigationIndex](QPushButton*& button, const QString& caption,
                                                        const QString& objectName)
    {
        button = new QPushButton(caption, &window);
        button->setObjectName(objectName);
        ui->verticalLayout->insertWidget(navigationIndex++, button);
    };
    addNavigationButton(tasks.navigationButton, QStringLiteral("Задачи"), QStringLiteral("tasksButton"));
    addNavigationButton(finance.navigationButton, QStringLiteral("Финансы"), QStringLiteral("financeButton"));
    addNavigationButton(calendar.navigationButton, QStringLiteral("Календарь"), QStringLiteral("calendarButton"));
    addNavigationButton(reports.navigationButton, QStringLiteral("Отчёты"), QStringLiteral("reportsButton"));
    addNavigationButton(intelligence.navigationButton, QStringLiteral("Анализ проектов"), QStringLiteral("projectIntelligenceButton"));
    addNavigationButton(notifications.navigationButton, QStringLiteral("Уведомления"), QStringLiteral("notificationsButton"));
    addNavigationButton(users.navigationButton, QStringLiteral("Пользователи"), QStringLiteral("usersButton"));

    tasks.page = std::make_unique<QWidget>(ui->contentStack).release();
    tasks.page->setObjectName(QStringLiteral("tasksPage"));
    auto* tasksLayout = new QVBoxLayout(tasks.page);
    auto* title = new QLabel(QStringLiteral("Управление задачами"), tasks.page);
    QFont titleFont = title->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    title->setFont(titleFont);
    tasksLayout->addWidget(title);
    tasks.summaryLabel = new QLabel(tasks.page);
    tasks.summaryLabel->setWordWrap(true);
    tasksLayout->addWidget(tasks.summaryLabel);

    tasks.table = new QTableWidget(0, 7, tasks.page);
    tasks.table->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Задача"),
        QStringLiteral("Проект"), QStringLiteral("Исполнитель"), QStringLiteral("Срок"),
        QStringLiteral("Приоритет"), QStringLiteral("Статус")});
    prepareManagementTable(tasks.table);
    tasksLayout->addWidget(tasks.table);

    auto* actionsLayout = std::make_unique<QGridLayout>().release();
    tasks.addButton = new QPushButton(QStringLiteral("Создать задачу"), tasks.page);
    tasks.editButton = new QPushButton(QStringLiteral("Изменить задачу"), tasks.page);
    tasks.assignButton = new QPushButton(QStringLiteral("Назначить исполнителя"), tasks.page);
    tasks.startButton = new QPushButton(QStringLiteral("Начать работу"), tasks.page);
    tasks.submitButton = new QPushButton(QStringLiteral("Передать на проверку"), tasks.page);
    tasks.blockButton = new QPushButton(QStringLiteral("Заблокировать"), tasks.page);
    tasks.acceptButton = new QPushButton(QStringLiteral("Принять результат"), tasks.page);
    tasks.returnButton = new QPushButton(QStringLiteral("Вернуть на доработку"), tasks.page);
    tasks.cancelButton = new QPushButton(QStringLiteral("Отменить задачу"), tasks.page);
    tasks.commentButton = new QPushButton(QStringLiteral("Комментарий"), tasks.page);
    tasks.timeButton = new QPushButton(QStringLiteral("Учёт времени"), tasks.page);
    int actionIndex = 0;
    for (auto* button : {tasks.addButton, tasks.editButton, tasks.assignButton, tasks.startButton, tasks.submitButton,
                         tasks.blockButton, tasks.acceptButton, tasks.returnButton, tasks.cancelButton,
                         tasks.commentButton, tasks.timeButton})
    {
        const int row = actionIndex / 6;
        const int column = actionIndex % 6;
        actionsLayout->addWidget(button, row, column);
        ++actionIndex;
    }
    tasksLayout->addLayout(actionsLayout);
    ui->contentStack->addWidget(tasks.page);

    users.page = std::make_unique<QWidget>(ui->contentStack).release();
    users.page->setObjectName(QStringLiteral("usersPage"));
    auto* usersLayout = new QVBoxLayout(users.page);
    auto* usersTitle = new QLabel(QStringLiteral("Управление пользователями"), users.page);
    usersTitle->setFont(titleFont);
    usersLayout->addWidget(usersTitle);
    users.table = new QTableWidget(0, 5, users.page);
    users.table->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Логин"),
        QStringLiteral("Роль"), QStringLiteral("Специалист"), QStringLiteral("Состояние")});
    prepareManagementTable(users.table);
    usersLayout->addWidget(users.table);
    auto* userActions = std::make_unique<QGridLayout>().release();
    users.addButton = new QPushButton(QStringLiteral("Добавить пользователя"), users.page);
    users.changeRoleButton = new QPushButton(QStringLiteral("Изменить роль"), users.page);
    users.resetPasswordButton = new QPushButton(QStringLiteral("Сбросить пароль"), users.page);
    users.toggleButton = new QPushButton(QStringLiteral("Заблокировать / разблокировать"), users.page);
    users.removeButton = new QPushButton(QStringLiteral("Удалить учётную запись"), users.page);
    users.removeButton->setToolTip(QStringLiteral(
        "Удаление доступно только для заблокированной учётной записи без истории работы."));
    users.removeButton->setEnabled(false);
    account.viewAuditLogButton = new QPushButton(QStringLiteral("Журнал действий"), users.page);
    userActions->addWidget(users.addButton, 0, 0);
    userActions->addWidget(users.changeRoleButton, 0, 1);
    userActions->addWidget(users.resetPasswordButton, 0, 2);
    userActions->addWidget(users.toggleButton, 1, 0);
    userActions->addWidget(users.removeButton, 1, 1);
    userActions->addWidget(account.viewAuditLogButton, 1, 2);
    for (int column = 0; column < 3; ++column)
        userActions->setColumnStretch(column, 1);
    usersLayout->addLayout(userActions);
    ui->contentStack->addWidget(users.page);

    calendar.page = std::make_unique<QWidget>(ui->contentStack).release();
    calendar.page->setObjectName(QStringLiteral("calendarPage"));
    auto* calendarLayout = new QVBoxLayout(calendar.page);
    auto* calendarTitle = new QLabel(QStringLiteral("Календарь работ"), calendar.page);
    calendarTitle->setFont(titleFont);
    calendarLayout->addWidget(calendarTitle);
    calendar.calendar = new QCalendarWidget(calendar.page);
    calendar.calendar->setGridVisible(true);
    calendarLayout->addWidget(calendar.calendar);
    calendar.tasksTable = new QTableWidget(0, 5, calendar.page);
    calendar.tasksTable->setHorizontalHeaderLabels({QStringLiteral("Тип"), QStringLiteral("Событие"),
        QStringLiteral("Название"), QStringLiteral("Ответственный"), QStringLiteral("Состояние")});
    prepareManagementTable(calendar.tasksTable);
    calendarLayout->addWidget(calendar.tasksTable);
    ui->contentStack->addWidget(calendar.page);

    finance.page = std::make_unique<QWidget>(ui->contentStack).release();
    finance.page->setObjectName(QStringLiteral("financePage"));
    auto* financeLayout = new QVBoxLayout(finance.page);
    auto* financeTitle = new QLabel(QStringLiteral("Финансовый учёт кампаний"), finance.page);
    financeTitle->setFont(titleFont);
    financeLayout->addWidget(financeTitle);
    finance.summaryLabel = new QLabel(finance.page);
    finance.summaryLabel->setWordWrap(true);
    financeLayout->addWidget(finance.summaryLabel);
    finance.table = new QTableWidget(0, 7, finance.page);
    finance.table->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Дата"),
        QStringLiteral("Кампания"), QStringLiteral("Категория"), QStringLiteral("Описание"),
        QStringLiteral("Сумма, BYN"), QStringLiteral("Зарегистрировал")});
    prepareManagementTable(finance.table);
    financeLayout->addWidget(finance.table);
    auto* financeHint = new QLabel(
        QStringLiteral("Для регистрации нового расхода откройте раздел «Кампании» и выберите нужную кампанию."),
        finance.page);
    financeHint->setWordWrap(true);
    financeLayout->addWidget(financeHint);
    ui->contentStack->addWidget(finance.page);

    reports.page = std::make_unique<QWidget>(ui->contentStack).release();
    reports.page->setObjectName(QStringLiteral("reportsPage"));
    auto* reportsLayout = new QVBoxLayout(reports.page);
    auto* reportsTitle = new QLabel(QStringLiteral("Аналитика и отчёты"), reports.page);
    reportsTitle->setFont(titleFont);
    reportsLayout->addWidget(reportsTitle);
    reports.summaryLabel = new QLabel(reports.page);
    reports.summaryLabel->setWordWrap(true);
    reportsLayout->addWidget(reports.summaryLabel);
    reports.workloadTable = new QTableWidget(0, 7, reports.page);
    reports.workloadTable->setHorizontalHeaderLabels({QStringLiteral("Специалист"), QStringLiteral("Активные задачи"),
        QStringLiteral("Завершено"), QStringLiteral("Просрочено"), QStringLiteral("План, ч"),
        QStringLiteral("Факт, ч"), QStringLiteral("Загрузка, %")});
    prepareManagementTable(reports.workloadTable);
    reportsLayout->addWidget(reports.workloadTable);
    reports.exportButton = new QPushButton(QStringLiteral("Экспортировать отчёт CSV"), reports.page);
    reportsLayout->addWidget(reports.exportButton, 0, Qt::AlignRight);
    ui->contentStack->addWidget(reports.page);

    intelligence.page = std::make_unique<QWidget>(ui->contentStack).release();
    intelligence.page->setObjectName(QStringLiteral("projectIntelligencePage"));
    auto* intelligenceLayout = new QVBoxLayout(intelligence.page);
    auto* intelligenceTitle = new QLabel(QStringLiteral("Интеллектуальный анализ проектов"), intelligence.page);
    intelligenceTitle->setFont(titleFont);
    intelligenceLayout->addWidget(intelligenceTitle);

    auto* projectSelectionLayout = std::make_unique<QHBoxLayout>().release();
    projectSelectionLayout->addWidget(new QLabel(QStringLiteral("Проект:"), intelligence.page));
    intelligence.projectCombo = new QComboBox(intelligence.page);
    intelligence.projectCombo->setMinimumWidth(260);
    projectSelectionLayout->addWidget(intelligence.projectCombo, 1);
    intelligenceLayout->addLayout(projectSelectionLayout);

    intelligence.riskLabel = new QLabel(intelligence.page);
    intelligence.riskLabel->setObjectName(QStringLiteral("projectRiskLabel"));
    intelligence.riskLabel->setWordWrap(true);
    intelligence.riskLabel->setStyleSheet(QStringLiteral(
        "QLabel { background-color: #41467e; color: #FFFFFF; border: 1px solid #8050A0; "
        "border-radius: 8px; padding: 10px; font-size: 12pt; font-weight: bold; }"));
    intelligenceLayout->addWidget(intelligence.riskLabel);

    intelligence.overviewLabel = new QLabel(intelligence.page);
    intelligence.overviewLabel->setWordWrap(true);
    intelligenceLayout->addWidget(intelligence.overviewLabel);

    auto* intelligenceTabs = new QTabWidget(intelligence.page);
    intelligenceTabs->setObjectName(QStringLiteral("projectIntelligenceTabs"));
    auto* risksPage = new QWidget(intelligenceTabs);
    risksPage->setObjectName(QStringLiteral("projectIntelligenceRisksPage"));
    auto* risksLayout = new QVBoxLayout(risksPage);
    auto* risksHint = new QLabel(
        QStringLiteral("Система оценивает сроки, загруженность команды, бюджет и замечания проверки готовности. "
                       "Каждый риск сопровождается объяснением и рекомендацией."), risksPage);
    risksHint->setWordWrap(true);
    risksLayout->addWidget(risksHint);
    intelligence.risksTable = new QTableWidget(0, 5, risksPage);
    intelligence.risksTable->setHorizontalHeaderLabels({QStringLiteral("Категория"),
        QStringLiteral("Серьёзность"), QStringLiteral("Обнаруженная проблема"),
        QStringLiteral("Почему это риск"), QStringLiteral("Рекомендация")});
    prepareManagementTable(intelligence.risksTable);
    intelligence.risksTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    intelligence.risksTable->horizontalHeader()->setStretchLastSection(true);
    risksLayout->addWidget(intelligence.risksTable);
    intelligenceTabs->addTab(risksPage, QStringLiteral("Риски и рекомендации"));

    auto* assignmentsPage = new QWidget(intelligenceTabs);
    assignmentsPage->setObjectName(QStringLiteral("projectIntelligenceAssignmentsPage"));
    auto* assignmentsLayout = new QVBoxLayout(assignmentsPage);
    intelligence.assignmentsSummaryLabel = new QLabel(assignmentsPage);
    intelligence.assignmentsSummaryLabel->setWordWrap(true);
    assignmentsLayout->addWidget(intelligence.assignmentsSummaryLabel);
    intelligence.assignmentsTable = new QTableWidget(0, 5, assignmentsPage);
    intelligence.assignmentsTable->setHorizontalHeaderLabels({QStringLiteral("Задача"),
        QStringLiteral("Текущий исполнитель"), QStringLiteral("Предлагаемый исполнитель"),
        QStringLiteral("Загрузка после назначения"), QStringLiteral("Причина")});
    prepareManagementTable(intelligence.assignmentsTable);
    intelligence.assignmentsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    intelligence.assignmentsTable->horizontalHeader()->setStretchLastSection(true);
    assignmentsLayout->addWidget(intelligence.assignmentsTable);
    intelligence.applyAssignmentButton = new QPushButton(QStringLiteral("Применить выбранное назначение"), assignmentsPage);
    intelligence.applyAssignmentButton->setEnabled(false);
    assignmentsLayout->addWidget(intelligence.applyAssignmentButton, 0, Qt::AlignRight);
    intelligenceTabs->addTab(assignmentsPage, QStringLiteral("Распределение нагрузки"));

    auto* simulationPage = new QWidget(intelligenceTabs);
    simulationPage->setObjectName(QStringLiteral("projectIntelligenceSimulationPage"));
    auto* simulationLayout = new QVBoxLayout(simulationPage);
    auto* simulationDescription = new QLabel(
        QStringLiteral("Измените параметры и посмотрите, как они повлияют на оценку риска. "
                       "Симуляция не меняет реальные сроки, бюджеты и назначения."), simulationPage);
    simulationDescription->setWordWrap(true);
    simulationLayout->addWidget(simulationDescription);
    auto* scenarioGroup = new QGroupBox(QStringLiteral("Условия сценария"), simulationPage);
    scenarioGroup->setObjectName(QStringLiteral("projectIntelligenceScenarioGroup"));
    auto* scenarioForm = new QFormLayout(scenarioGroup);
    intelligence.deadlineChangeSpinBox = new QSpinBox(scenarioGroup);
    intelligence.deadlineChangeSpinBox->setRange(-30, 60);
    intelligence.deadlineChangeSpinBox->setSuffix(QStringLiteral(" дн."));
    intelligence.deadlineChangeSpinBox->setToolTip(
        QStringLiteral("Отрицательное значение сокращает срок, положительное — продлевает его."));
    scenarioForm->addRow(QStringLiteral("Изменение срока проекта:"), intelligence.deadlineChangeSpinBox);

    intelligence.budgetReductionSpinBox = new QSpinBox(scenarioGroup);
    intelligence.budgetReductionSpinBox->setRange(0, 100);
    intelligence.budgetReductionSpinBox->setSuffix(QStringLiteral(" %"));
    scenarioForm->addRow(QStringLiteral("Сокращение бюджета кампании:"), intelligence.budgetReductionSpinBox);

    intelligence.capacityReductionSpinBox = new QSpinBox(scenarioGroup);
    intelligence.capacityReductionSpinBox->setRange(0, 100);
    intelligence.capacityReductionSpinBox->setSuffix(QStringLiteral(" %"));
    scenarioForm->addRow(QStringLiteral("Снижение доступности команды:"), intelligence.capacityReductionSpinBox);

    intelligence.unavailableSpecialistCombo = new QComboBox(scenarioGroup);
    intelligence.unavailableSpecialistCombo->addItem(QStringLiteral("Никто не отсутствует"), 0);
    scenarioForm->addRow(QStringLiteral("Временно недоступный специалист:"), intelligence.unavailableSpecialistCombo);
    simulationLayout->addWidget(scenarioGroup);

    intelligence.simulateButton = new QPushButton(QStringLiteral("Рассчитать сценарий"), simulationPage);
    intelligence.simulateButton->setObjectName(QStringLiteral("simulateProjectScenarioButton"));
    simulationLayout->addWidget(intelligence.simulateButton, 0, Qt::AlignLeft);
    intelligence.simulationResultLabel = new QLabel(simulationPage);
    intelligence.simulationResultLabel->setWordWrap(true);
    intelligence.simulationResultLabel->setMinimumHeight(100);
    intelligence.simulationResultLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    intelligence.simulationResultLabel->setStyleSheet(QStringLiteral(
        "QLabel { background-color: #41467e; color: #FFFFFF; border: 1px solid #8050A0; "
        "border-radius: 8px; padding: 10px; }"));
    simulationLayout->addWidget(intelligence.simulationResultLabel);
    simulationLayout->addStretch(1);
    intelligenceTabs->addTab(simulationPage, QStringLiteral("Симулятор «Что, если?»"));

    intelligenceLayout->addWidget(intelligenceTabs, 1);
    ui->contentStack->addWidget(intelligence.page);

    notifications.page = std::make_unique<QWidget>(ui->contentStack).release();
    notifications.page->setObjectName(QStringLiteral("notificationsPage"));
    auto* notificationsLayout = new QVBoxLayout(notifications.page);
    auto* notificationsTitle = new QLabel(QStringLiteral("Уведомления"), notifications.page);
    notificationsTitle->setFont(titleFont);
    notificationsLayout->addWidget(notificationsTitle);
    notifications.table = new QTableWidget(0, 5, notifications.page);
    notifications.table->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Дата"),
        QStringLiteral("Тип"), QStringLiteral("Сообщение"), QStringLiteral("Состояние")});
    prepareManagementTable(notifications.table);
    notificationsLayout->addWidget(notifications.table);
    notifications.markReadButton = new QPushButton(QStringLiteral("Отметить как прочитанное"), notifications.page);
    notificationsLayout->addWidget(notifications.markReadButton, 0, Qt::AlignRight);
    ui->contentStack->addWidget(notifications.page);

    const auto managementPageStyle = QStringLiteral(R"(
        QWidget#tasks.page, QWidget#users.page, QWidget#calendar.page,
        QWidget#finance.page, QWidget#reports.page, QWidget#projectIntelligencePage,
        QWidget#notifications.page {
            background-color: #4d1b7b;
            border: 1px solid #673888;
            border-radius: 12px;
        }
        QLabel {
            color: #FFFFFF;
            background: transparent;
        }
        QWidget#projectIntelligenceRisksPage,
        QWidget#projectIntelligenceAssignmentsPage,
        QWidget#projectIntelligenceSimulationPage {
            background-color: #4d1b7b;
            border: none;
        }
        QTabWidget#projectIntelligenceTabs {
            background-color: transparent;
            border: none;
        }
        QTabWidget#projectIntelligenceTabs::pane {
            background-color: #4d1b7b;
            border: 1px solid #8050A0;
            border-radius: 8px;
            top: -1px;
        }
        QTabWidget#projectIntelligenceTabs QTabBar::tab {
            background-color: #673888;
            color: #FFFFFF;
            border: 1px solid #8050A0;
            border-bottom: none;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
            padding: 7px 12px;
            margin-right: 2px;
        }
        QTabWidget#projectIntelligenceTabs QTabBar::tab:hover {
            background-color: #8050A0;
            border-color: #C79DD7;
        }
        QTabWidget#projectIntelligenceTabs QTabBar::tab:selected {
            background-color: #8050A0;
            border-color: #C79DD7;
            color: #FFFFFF;
        }
        QGroupBox#projectIntelligenceScenarioGroup {
            background-color: #4d1b7b;
            color: #FFFFFF;
            border: 1px solid #8050A0;
            border-radius: 8px;
            margin-top: 10px;
            padding: 8px 8px 4px 8px;
        }
        QGroupBox#projectIntelligenceScenarioGroup::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            left: 10px;
            padding: 0 5px;
            color: #FFFFFF;
            background-color: #4d1b7b;
        }
        QPushButton {
            background-color: #673888;
            color: #FFFFFF;
            border: 1px solid #8050A0;
            border-radius: 6px;
            padding: 7px 12px;
            min-height: 28px;
            font-weight: 600;
        }
        QPushButton:hover {
            background-color: #8050A0;
            border-color: #C79DD7;
        }
        QPushButton:pressed {
            background-color: #ef4f91;
            border-color: #ef4f91;
        }
        QPushButton:disabled {
            background-color: #51436D;
            color: #B8AFC4;
            border-color: #66527D;
        }
        QLineEdit, QComboBox, QDateEdit, QSpinBox, QDoubleSpinBox, QTextEdit {
            background-color: #41467e;
            color: #FFFFFF;
            border: 1px solid #8050A0;
            border-radius: 6px;
            padding: 6px;
            selection-background-color: #ef4f91;
        }
        QCalendarWidget QWidget {
            background-color: #41467e;
            color: #FFFFFF;
        }
        QCalendarWidget QToolButton {
            background-color: #673888;
            color: #FFFFFF;
            border: 1px solid #8050A0;
            border-radius: 5px;
            padding: 5px;
        }
        QCalendarWidget QAbstractItemView {
            background-color: #41467e;
            color: #FFFFFF;
            selection-background-color: #ef4f91;
            selection-color: #FFFFFF;
            alternate-background-color: #4d1b7b;
        }
    )");
    for (QWidget* page : {tasks.page, users.page, calendar.page, finance.page, reports.page,
                          intelligence.page, notifications.page})
        page->setStyleSheet(managementPageStyle);

    account.statusLabel = new QLabel(&window);
    account.changePasswordButton = new QPushButton(QStringLiteral("Сменить пароль"), &window);
    account.logoutButton = new QPushButton(QStringLiteral("Выйти"), &window);
    ui->statusbar->addPermanentWidget(account.statusLabel);
    ui->statusbar->addPermanentWidget(account.changePasswordButton);
    ui->statusbar->addPermanentWidget(account.logoutButton);

    if (auto* clientsGrid = ui->clientsPage->findChild<QGridLayout*>(QStringLiteral("gridLayout_2")))
    {
        account.addClientInteractionButton = std::make_unique<QPushButton>(QStringLiteral("История контактов"), ui->clientsPage).release();
        account.addClientInteractionButton->setObjectName(QStringLiteral("clientInteractionsButton"));
        clientsGrid->addWidget(account.addClientInteractionButton, 0, 5);
    }

    refreshTasks();
    refreshUsers();
    refreshCalendar();
    refreshFinance();
    refreshNotifications();
    refreshReports();
    refreshProjectIntelligence();
}

void MainWindowManagementController::requireCurrentPermission(Permission permission) const
{
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (actor == nullptr || !currentSession.isValid())
        throw AuthorizationException("No authenticated user session is active");
    AuthorizationManager::requirePermission(*actor, permission);
}

void MainWindowManagementController::configureRoleAccess()
{
    const bool administrator = currentSession.getRole() == Role::Admin;
    const bool manager = administrator || currentSession.getRole() == Role::Manager;

    ui->clientsButton->setVisible(manager);
    ui->specialistsButton->setVisible(manager);
    ui->campaignsButton->setVisible(manager);
    ui->projectsButton->setVisible(manager);
    tasks.navigationButton->setVisible(true);
    finance.navigationButton->setVisible(manager);
    users.navigationButton->setVisible(administrator);
    calendar.navigationButton->setVisible(true);
    notifications.navigationButton->setVisible(true);
    reports.navigationButton->setVisible(manager);
    intelligence.navigationButton->setVisible(manager);
    if (account.addClientInteractionButton)
        account.addClientInteractionButton->setVisible(manager);

    ui->saveButton->setVisible(true);

    for (auto* button : {ui->addClientButton, ui->editClientButton, ui->removeClientButton,
                         ui->addSpecialistsButton, ui->editSpecialistButton, ui->removeSpecialistButton, ui->deleteSpecialistButton,
                         ui->addCampaignsButton, ui->editCampaignButton, ui->removeCampaignButton,
                         ui->addCampaignExpenseButton, ui->addProjectButton, ui->editProjectButton,
                         ui->removeProjectButton})
        button->setEnabled(manager);

    tasks.addButton->setVisible(manager);
    tasks.editButton->setVisible(manager);
    tasks.assignButton->setVisible(manager);
    tasks.startButton->setVisible(!manager);
    tasks.submitButton->setVisible(!manager);
    tasks.blockButton->setVisible(true);
    tasks.acceptButton->setVisible(manager);
    tasks.returnButton->setVisible(manager);
    tasks.cancelButton->setVisible(manager);
    tasks.commentButton->setVisible(true);
    tasks.timeButton->setVisible(currentSession.getRole() == Role::Specialist);

    users.addButton->setVisible(administrator);
    users.changeRoleButton->setVisible(administrator);
    users.resetPasswordButton->setVisible(administrator);
    users.toggleButton->setVisible(administrator);
    users.removeButton->setVisible(administrator);
    account.viewAuditLogButton->setVisible(administrator);
    account.statusLabel->setText(QStringLiteral("%1 — %2")
        .arg(QString::fromUtf8(currentSession.getUsername().data(),
                               static_cast<qsizetype>(currentSession.getUsername().size())))
        .arg(roleText(currentSession.getRole())));
    if (!manager)
    {
        ui->contentStack->setCurrentWidget(tasks.page);
        ui->pageTitleLabel->setText(QStringLiteral("Задачи"));
    }
}

void MainWindowManagementController::connectManagementActions()
{
    QObject::connect(tasks.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(tasks.page);
        ui->pageTitleLabel->setText(QStringLiteral("Задачи"));
        refreshTasks();
    });
    QObject::connect(users.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(users.page);
        ui->pageTitleLabel->setText(QStringLiteral("Пользователи"));
        refreshUsers();
    });
    QObject::connect(finance.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(finance.page);
        ui->pageTitleLabel->setText(QStringLiteral("Финансы"));
        refreshFinance();
    });
    QObject::connect(calendar.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(calendar.page);
        ui->pageTitleLabel->setText(QStringLiteral("Календарь"));
        refreshCalendar();
    });
    QObject::connect(reports.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(reports.page);
        ui->pageTitleLabel->setText(QStringLiteral("Отчёты"));
        refreshReports();
    });
    QObject::connect(intelligence.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(intelligence.page);
        ui->pageTitleLabel->setText(QStringLiteral("Анализ проектов"));
        refreshProjectIntelligence();
    });
    QObject::connect(intelligence.projectCombo, qOverload<int>(&QComboBox::currentIndexChanged), &window,
                     [this](int) { window.runSafely(QStringLiteral("Анализ проекта"), [this] { refreshProjectIntelligence(); }); });
    QObject::connect(intelligence.simulateButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Моделирование сценария проекта"), [this] { simulateProjectScenario(); });
    });
    QObject::connect(intelligence.applyAssignmentButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Применение рекомендации по назначению"), [this] { applySelectedAssignmentSuggestion(); });
    });
    QObject::connect(intelligence.assignmentsTable, &QTableWidget::itemSelectionChanged, &window, [this]
    {
        intelligence.applyAssignmentButton->setEnabled(intelligence.assignmentsTable->currentRow() >= 0);
    });
    QObject::connect(notifications.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(notifications.page);
        ui->pageTitleLabel->setText(QStringLiteral("Уведомления"));
        refreshNotifications();
    });
    if (calendar.calendar)
        QObject::connect(calendar.calendar, &QCalendarWidget::selectionChanged, &window, [this] { refreshCalendar(); });
    QObject::connect(notifications.markReadButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Изменение уведомления"), [this] { markSelectedNotificationRead(); });
    });
    QObject::connect(reports.exportButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Экспорт отчёта"), [this] { exportReport(); });
    });
    if (account.addClientInteractionButton)
        QObject::connect(account.addClientInteractionButton, &QPushButton::clicked, &window, [this]
        {
            window.runSafely(QStringLiteral("История взаимодействия с клиентом"), [this] { addClientInteraction(); });
        });
    QObject::connect(tasks.addButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Создание задачи"), [this] { addTask(); }); });
    QObject::connect(tasks.editButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение задачи"), [this] { editSelectedTask(); }); });
    QObject::connect(tasks.assignButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Назначение исполнителя"), [this] { assignSelectedTask(); }); });
    QObject::connect(tasks.startButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Начало выполнения задачи"), [this] { changeSelectedTaskStatus(TaskStatus::InProgress); }); });
    QObject::connect(tasks.submitButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Передача задачи на проверку"), [this] { changeSelectedTaskStatus(TaskStatus::OnReview); }); });
    QObject::connect(tasks.blockButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Блокировка задачи"), [this] { changeSelectedTaskStatus(TaskStatus::Blocked); }); });
    QObject::connect(tasks.acceptButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Приём результата задачи"), [this] { changeSelectedTaskStatus(TaskStatus::Completed); }); });
    QObject::connect(tasks.returnButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Возврат задачи на доработку"), [this] { changeSelectedTaskStatus(TaskStatus::InProgress); }); });
    QObject::connect(tasks.cancelButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Отмена задачи"), [this] { changeSelectedTaskStatus(TaskStatus::Cancelled); }); });
    QObject::connect(tasks.commentButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Добавление комментария"), [this] { addCommentToSelectedTask(); }); });
    QObject::connect(tasks.timeButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Учёт времени"), [this] { recordTimeForSelectedTask(); }); });
    QObject::connect(users.addButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Создание пользователя"), [this] { addUser(); }); });
    QObject::connect(users.toggleButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение состояния пользователя"), [this] { toggleSelectedUser(); }); });
    QObject::connect(users.changeRoleButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение роли пользователя"), [this] { changeSelectedUserRole(); }); });
    QObject::connect(users.resetPasswordButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Сброс пароля пользователя"), [this] { resetSelectedUserPassword(); }); });
    QObject::connect(users.removeButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Удаление учётной записи"), [this] { removeSelectedUser(); });
    });
    QObject::connect(users.table, &QTableWidget::itemSelectionChanged, &window, [this]
    {
        users.removeButton->setEnabled(users.table->currentRow() >= 0);
    });
    QObject::connect(account.viewAuditLogButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Просмотр журнала действий"), [this] { viewAuditLog(); }); });
    QObject::connect(account.changePasswordButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение собственного пароля"), [this] { changeOwnPassword(); }); });
    QObject::connect(account.logoutButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Выход из учётной записи"), [this] { logout(); }); });
    QObject::connect(tasks.table, &QTableWidget::itemDoubleClicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Просмотр задачи"), [this] { showSelectedTaskDetails(); });
    });
}

void MainWindowManagementController::refreshTasks()
{
    if (!tasks.table)
        return;

    if (tasks.summaryLabel)
    {
        if (currentSession.getRole() == Role::Specialist && currentSession.getSpecialistId().has_value())
        {
            const QDate today = QDate::currentDate();
            const QDate weekStart = today.addDays(1 - today.dayOfWeek());
            const QDate weekEnd = weekStart.addDays(6);
            const auto workload = agency.getServices().workloadService.calculateWorkload(
                *currentSession.getSpecialistId(), fromQDate(weekStart), fromQDate(weekEnd), fromQDate(today));
            tasks.summaryLabel->setText(QStringLiteral(
                "Моя загрузка за текущую неделю: активных задач — %1, выполнено — %2, просрочено — %3. "
                "Планируемое время — %4 ч., фактическое — %5 ч., расчётная загрузка — %6 %%. "
                "План учитывает часть оценки задач, приходящуюся на выбранную неделю.")
                .arg(workload.activeTaskCount)
                .arg(workload.completedTaskCount)
                .arg(workload.overdueTaskCount)
                .arg(static_cast<double>(workload.estimatedMinutes) / 60.0, 0, 'f', 1)
                .arg(static_cast<double>(workload.recordedMinutes) / 60.0, 0, 'f', 1)
                .arg(workload.utilizationPercent, 0, 'f', 1));
            tasks.summaryLabel->show();
        }
        else
        {
            tasks.summaryLabel->clear();
            tasks.summaryLabel->hide();
        }
    }

    tasks.table->setSortingEnabled(false);
    tasks.table->setRowCount(0);
    for (const auto& task : agency.getData().tasks)
    {
        if (currentSession.getRole() == Role::Specialist &&
            task.getAssignedSpecialistId() != currentSession.getSpecialistId())
            continue;

        const Project* project = agency.getManagers().projectManager.findProjectById(task.getProjectId());
        const Specialist* specialist = task.getAssignedSpecialistId().has_value()
            ? agency.getManagers().specialistManager.findSpecialistById(*task.getAssignedSpecialistId()) : nullptr;
        const int row = tasks.table->rowCount();
        tasks.table->insertRow(row);
        tasks.table->setItem(row, 0, makeCell(QString::number(task.getId()), task.getId()));
        tasks.table->setItem(row, 1, makeCell(QString::fromUtf8(task.getTitle().data(), static_cast<qsizetype>(task.getTitle().size()))));
        tasks.table->setItem(row, 2, makeCell(project ? QString::fromUtf8(project->getName().data(), static_cast<qsizetype>(project->getName().size())) : QStringLiteral("—")));
        tasks.table->setItem(row, 3, makeCell(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("Не назначен")));
        tasks.table->setItem(row, 4, makeCell(toQDateValue(task.getDueDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        tasks.table->setItem(row, 5, makeCell(taskPriorityText(task.getPriority())));
        tasks.table->setItem(row, 6, makeCell(taskStatusText(task.getStatus())));
    }
    tasks.table->setSortingEnabled(true);
    refreshCalendar();
}

void MainWindowManagementController::refreshUsers()
{
    if (!currentSession.isValid() || currentSession.getRole() != Role::Admin)
        return;
    if (!users.table)
        return;
    users.table->setSortingEnabled(false);
    users.table->setRowCount(0);
    for (const auto& user : agency.getData().users)
    {
        const Specialist* specialist = user.getSpecialistId().has_value()
            ? agency.getManagers().specialistManager.findSpecialistById(*user.getSpecialistId()) : nullptr;
        const int row = users.table->rowCount();
        users.table->insertRow(row);
        users.table->setItem(row, 0, makeCell(QString::number(user.getId()), user.getId()));
        users.table->setItem(row, 1, makeCell(QString::fromUtf8(user.getUsername().data(), static_cast<qsizetype>(user.getUsername().size()))));
        users.table->setItem(row, 2, makeCell(roleText(user.getRole())));
        users.table->setItem(row, 3, makeCell(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("—")));
        QString accountState = user.isActive() ? QStringLiteral("Активна") : QStringLiteral("Заблокирована");
        if (user.isActive() && user.getRole() == Role::Specialist && (!specialist || !specialist->isActive()))
            accountState = QStringLiteral("Профиль специалиста неактивен");
        users.table->setItem(row, 4, makeCell(accountState));
    }
    users.table->setSortingEnabled(true);
    users.removeButton->setEnabled(false);
}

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

void MainWindowManagementController::refreshFinance()
{
    if (!finance.table || !finance.summaryLabel || !currentSession.isValid() ||
        !AuthorizationManager::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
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

void MainWindowManagementController::refreshReports()
{
    if (!currentSession.isValid() || !AuthorizationManager::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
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

void MainWindowManagementController::refreshProjectIntelligence()
{
    if (!intelligence.projectCombo || !intelligence.riskLabel || !intelligence.risksTable ||
        !currentSession.isValid() ||
        !AuthorizationManager::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
        return;

    const int selectedProjectId = intelligence.projectCombo->currentData().toInt();
    {
        const QSignalBlocker blocker(intelligence.projectCombo);
        intelligence.projectCombo->clear();
        for (const Project& project : agency.getManagers().projectManager.getProjects())
        {
            intelligence.projectCombo->addItem(fromUtf8(project.getName()), project.getId());
        }
        const int selectedIndex = intelligence.projectCombo->findData(selectedProjectId);
        intelligence.projectCombo->setCurrentIndex(selectedIndex >= 0 ? selectedIndex : 0);
    }

    const int projectId = intelligence.projectCombo->currentData().toInt();
    const bool hasProject = projectId > 0;
    for (QWidget* widget : {static_cast<QWidget*>(intelligence.projectCombo),
                            static_cast<QWidget*>(intelligence.simulateButton),
                            static_cast<QWidget*>(intelligence.deadlineChangeSpinBox),
                            static_cast<QWidget*>(intelligence.budgetReductionSpinBox),
                            static_cast<QWidget*>(intelligence.capacityReductionSpinBox),
                            static_cast<QWidget*>(intelligence.unavailableSpecialistCombo)})
    {
        if (widget)
            widget->setEnabled(hasProject);
    }

    const QSignalBlocker specialistBlocker(intelligence.unavailableSpecialistCombo);
    const int unavailableSpecialistId = intelligence.unavailableSpecialistCombo->currentData().toInt();
    intelligence.unavailableSpecialistCombo->clear();
    intelligence.unavailableSpecialistCombo->addItem(QStringLiteral("Никто не отсутствует"), 0);
    for (const Specialist& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive() || !hasActiveSpecialistAccount(agency, specialist.getId()))
            continue;
        intelligence.unavailableSpecialistCombo->addItem(fromUtf8(specialist.getName()), specialist.getId());
    }
    const int unavailableIndex = intelligence.unavailableSpecialistCombo->findData(unavailableSpecialistId);
    intelligence.unavailableSpecialistCombo->setCurrentIndex(unavailableIndex >= 0 ? unavailableIndex : 0);

    const TableRefreshGuard risksTableGuard(intelligence.risksTable);
    const TableRefreshGuard assignmentsTableGuard(intelligence.assignmentsTable);
    intelligence.risksTable->clearSpans();
    intelligence.risksTable->setRowCount(0);
    intelligence.assignmentsTable->setRowCount(0);
    intelligence.applyAssignmentButton->setEnabled(false);
    intelligence.simulationResultLabel->clear();

    if (!hasProject)
    {
        intelligence.riskLabel->setText(QStringLiteral("Нет проектов для анализа."));
        intelligence.overviewLabel->clear();
        intelligence.assignmentsSummaryLabel->setText(QStringLiteral("Для анализа необходим хотя бы один проект."));
        return;
    }

    const Date today = fromQDate(QDate::currentDate());
    const auto analysis = agency.getServices().projectIntelligenceService.analyzeProject(projectId, today);
    const QString riskColor = projectRiskColor(analysis.riskLevel);
    intelligence.riskLabel->setText(QStringLiteral("Индекс риска: %1/100 — %2")
        .arg(analysis.riskScore)
        .arg(QString::fromUtf8(ProjectIntelligence::riskLevelName(analysis.riskLevel))));
    intelligence.riskLabel->setStyleSheet(QStringLiteral(
        "QLabel { background-color: %1; color: #FFFFFF; border: 1px solid #8050A0; "
        "border-radius: 8px; padding: 10px; font-size: 12pt; font-weight: bold; }").arg(riskColor));

    const QString remainingHours = QString::number(analysis.remainingEstimatedMinutes / 60.0, 'f', 1);
    intelligence.overviewLabel->setText(
        QStringLiteral("Готовность по задачам: %1%    Активные: %2    Выполненные: %3    "
                       "Просроченные: %4    Заблокированные: %5    Без исполнителя: %6\n"
                       "До планового завершения: %7 дн.    Осталось работ: %8 ч.    "
                       "Бюджет: %9%    Перегруженные специалисты: %10    Превышение оценок: %11")
            .arg(analysis.completionPercent).arg(analysis.activeTaskCount)
            .arg(analysis.completedTaskCount).arg(analysis.overdueTaskCount)
            .arg(analysis.blockedTaskCount).arg(analysis.unassignedTaskCount)
            .arg(analysis.daysUntilDeadline).arg(remainingHours)
            .arg(QString::number(analysis.budgetPressurePercent, 'f', 1))
            .arg(analysis.overloadedSpecialistCount).arg(analysis.timeOverrunTaskCount));

    for (const auto& factor : analysis.riskFactors)
    {
        const int row = intelligence.risksTable->rowCount();
        intelligence.risksTable->insertRow(row);
        intelligence.risksTable->setItem(row, 0, makeCell(QString::fromUtf8(
            ProjectIntelligence::riskCategoryName(factor.category))));
        intelligence.risksTable->setItem(row, 1, makeCell(QStringLiteral("%1/100").arg(factor.severity)));
        intelligence.risksTable->setItem(row, 2, makeCell(fromUtf8(factor.title)));
        intelligence.risksTable->setItem(row, 3, makeCell(fromUtf8(factor.details)));
        intelligence.risksTable->setItem(row, 4, makeCell(fromUtf8(factor.recommendation)));
    }
    if (analysis.riskFactors.empty())
    {
        intelligence.risksTable->setRowCount(1);
        intelligence.risksTable->setItem(0, 0, makeCell(QStringLiteral("—")));
        intelligence.risksTable->setItem(0, 1, makeCell(QStringLiteral("0/100")));
        intelligence.risksTable->setItem(0, 2, makeCell(QStringLiteral("Существенные риски не обнаружены")));
        intelligence.risksTable->setItem(0, 3, makeCell(QStringLiteral(
            "Текущие показатели не превышают пороговые значения системы.")));
        intelligence.risksTable->setItem(0, 4, makeCell(QStringLiteral(
            "Продолжайте контролировать сроки, бюджет и загрузку команды.")));
    }

    for (const auto& suggestion : analysis.assignmentSuggestions)
    {
        const int row = intelligence.assignmentsTable->rowCount();
        intelligence.assignmentsTable->insertRow(row);
        auto* taskItem = makeCell(fromUtf8(suggestion.taskTitle), suggestion.taskId);
        taskItem->setData(Qt::UserRole, suggestion.taskId);
        intelligence.assignmentsTable->setItem(row, 0, taskItem);
        intelligence.assignmentsTable->setItem(row, 1, makeCell(fromUtf8(suggestion.currentSpecialistName)));
        auto* specialistItem = makeCell(fromUtf8(suggestion.recommendedSpecialistName),
                                        suggestion.recommendedSpecialistId);
        specialistItem->setData(Qt::UserRole, suggestion.recommendedSpecialistId);
        intelligence.assignmentsTable->setItem(row, 2, specialistItem);
        intelligence.assignmentsTable->setItem(row, 3, makeCell(
            QStringLiteral("%1%").arg(QString::number(suggestion.projectedUtilizationPercent, 'f', 1))));
        intelligence.assignmentsTable->setItem(row, 4, makeCell(fromUtf8(suggestion.reason)));
    }
    intelligence.assignmentsSummaryLabel->setText(analysis.assignmentSuggestions.empty()
        ? QStringLiteral("Автоматическое распределение не нашло назначений, которые заметно улучшили бы загрузку. "
                         "Проверьте специализации и доступность исполнителей.")
        : QStringLiteral("Найдено предложений по перераспределению: %1. Предложения не применяются автоматически.")
            .arg(static_cast<qulonglong>(analysis.assignmentSuggestions.size())));
}

void MainWindowManagementController::simulateProjectScenario()
{
    requireCurrentPermission(Permission::ViewAgencyReports);
    const int projectId = intelligence.projectCombo->currentData().toInt();
    if (projectId <= 0)
        return;

    ProjectIntelligence::Scenario scenario;
    scenario.deadlineChangeDays = intelligence.deadlineChangeSpinBox->value();
    scenario.budgetReductionPercent = intelligence.budgetReductionSpinBox->value();
    scenario.capacityReductionPercent = intelligence.capacityReductionSpinBox->value();
    if (const int unavailableSpecialistId = intelligence.unavailableSpecialistCombo->currentData().toInt();
        unavailableSpecialistId > 0)
        scenario.unavailableSpecialistId = unavailableSpecialistId;

    const auto result = agency.getServices().projectIntelligenceService.simulateProject(
        projectId, fromQDate(QDate::currentDate()), scenario);
    const QString changeText = result.riskChange > 0
        ? QStringLiteral("+%1").arg(result.riskChange)
        : QString::number(result.riskChange);
    QString text = QStringLiteral(
        "Базовый риск: %1/100 (%2).\nРиск в выбранном сценарии: %3/100 (%4).\n"
        "Изменение: %5 пунктов.\n\n")
        .arg(result.baselineRiskScore)
        .arg(QString::fromUtf8(ProjectIntelligence::riskLevelName(result.baselineRiskLevel)))
        .arg(result.simulatedRiskScore)
        .arg(QString::fromUtf8(ProjectIntelligence::riskLevelName(result.simulatedRiskLevel)))
        .arg(changeText);

    if (result.simulatedAnalysis.riskFactors.empty())
        text += QStringLiteral("Сценарий не выявил существенных рисков.");
    else
    {
        text += QStringLiteral("Наиболее значимые факторы:\n");
        const std::size_t visibleFactors = std::min<std::size_t>(3, result.simulatedAnalysis.riskFactors.size());
        for (std::size_t index = 0; index < visibleFactors; ++index)
        {
            const auto& factor = result.simulatedAnalysis.riskFactors[index];
            text += QStringLiteral("• %1 — %2\n")
                .arg(fromUtf8(factor.title), fromUtf8(factor.recommendation));
        }
    }

    const QString resultColor = projectRiskColor(result.simulatedRiskLevel);
    intelligence.simulationResultLabel->setText(text);
    intelligence.simulationResultLabel->setStyleSheet(QStringLiteral(
        "QLabel { background-color: #41467e; color: #FFFFFF; border: 2px solid %1; "
        "border-radius: 8px; padding: 10px; }").arg(resultColor));
}

void MainWindowManagementController::applySelectedAssignmentSuggestion()
{
    requireCurrentPermission(Permission::ManageTasks);
    const int row = intelligence.assignmentsTable->currentRow();
    if (row < 0)
        return;

    const QTableWidgetItem* taskItem = intelligence.assignmentsTable->item(row, 0);
    const QTableWidgetItem* specialistItem = intelligence.assignmentsTable->item(row, 2);
    if (taskItem == nullptr || specialistItem == nullptr)
        throw ValidationException("The selected assignment recommendation is incomplete");

    const int taskId = taskItem->data(Qt::UserRole).toInt();
    const int specialistId = specialistItem->data(Qt::UserRole).toInt();
    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    const Specialist* specialist = agency.getManagers().specialistManager.findSpecialistById(specialistId);
    if (task == nullptr || specialist == nullptr)
        throw EntityNotFoundException("The task or recommended specialist no longer exists");

    const int projectId = intelligence.projectCombo->currentData().toInt();
    if (task->getProjectId() != projectId)
        throw ValidationException("The selected task no longer belongs to the analyzed project");

    const auto currentAnalysis = agency.getServices().projectIntelligenceService.analyzeProject(
        projectId, fromQDate(QDate::currentDate()));
    if (const auto currentSuggestion = std::ranges::find_if(currentAnalysis.assignmentSuggestions,
        [taskId, specialistId](const ProjectIntelligence::AssignmentSuggestion& suggestion)
        {
            return suggestion.taskId == taskId && suggestion.recommendedSpecialistId == specialistId;
        });
        currentSuggestion == currentAnalysis.assignmentSuggestions.end() ||
        task->getAssignedSpecialistId() != currentSuggestion->currentSpecialistId)
        throw ValidationException("The recommendation is no longer current. Refresh the project analysis and try again");

    if (const QString confirmation = QStringLiteral(
        "Назначить задачу «%1» специалисту «%2»?\n\n"
        "При переназначении статус задачи будет установлен в «Назначена» согласно правилам Task::assignSpecialist.")
        .arg(fromUtf8(task->getTitle()), fromUtf8(specialist->getName()));
        QMessageBox::question(&window, QStringLiteral("Подтверждение назначения"), confirmation,
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (actor == nullptr)
        throw AuthorizationException("Current user account was not found");

    const int previousSpecialistId = task->getAssignedSpecialistId().value_or(0);
    agency.getManagers().taskManager.assignSpecialist(taskId, specialistId, *actor);
    notifyAssignedTask(agency, specialistId, taskId);
    agency.recordAudit(currentSession.getUserId(), "REASSIGN", "TASK", taskId,
        std::format("Task reassigned from specialist ID {} to specialist ID {} by project intelligence recommendation",
                    previousSpecialistId, specialistId));
    window.persistData();
    refreshTasks();
    refreshCalendar();
    refreshNotifications();
    refreshReports();
    refreshProjectIntelligence();
    QMessageBox::information(&window, QStringLiteral("Назначение обновлено"),
                             QStringLiteral("Исполнитель задачи успешно изменён."));
}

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

    CsvExporter::write(pathFromQString(fileName), rows);
    agency.recordAudit(currentSession.getUserId(), "EXPORT", "REPORT", 0, "Agency report exported to CSV");
    QMessageBox::information(&window, QStringLiteral("Экспорт завершён"),
                             QStringLiteral("Отчёт сохранён в выбранный файл."));
}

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

void MainWindowManagementController::addTask()
{
    requireCurrentPermission(Permission::ManageTasks);
    if (agency.getManagers().projectManager.getProjects().empty())
    {
        QMessageBox::information(&window, QStringLiteral("Создание задачи"),
                                 QStringLiteral("Сначала необходимо создать проект."));
        return;
    }

    auto request = showNewTaskDialog(&window, agency, currentSession.getUserId());
    if (!request.has_value())
        return;

    int taskId = 0;
    if (const Task::CreateData taskData = request->taskData;
        !window.runSafely(QStringLiteral("Сохранение задачи"), [this, &taskId, &taskData]
        {
            const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
            if (actor == nullptr)
                throw AuthorizationException("Current user account was not found");
            taskId = agency.getManagers().taskManager.addTask(taskData, *actor);
            agency.recordAudit(currentSession.getUserId(), "CREATE", "TASK", taskId, taskData.title);
        }))
        return;

    if (const int assigneeId = request->assigneeId;
        assigneeId > 0 && !window.runSafely(QStringLiteral("Назначение исполнителя"), [this, taskId, assigneeId]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (actor == nullptr)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskManager.assignSpecialist(taskId, assigneeId, *actor);
        agency.recordAudit(currentSession.getUserId(), "ASSIGN", "TASK", taskId,
                           std::format("specialistId={}", assigneeId));
        notifyAssignedTask(agency, assigneeId, taskId);
    }))
        agency.logWarning("The task was created but its assignee could not be set");

    window.persistData();
    refreshTasks();
}

void MainWindowManagementController::editSelectedTask()
{
    requireCurrentPermission(Permission::ManageTasks);
    const int taskId = window.selectedId(tasks.table);
    const Task* existing = agency.getManagers().taskManager.findTaskById(taskId);
    if (!existing)
        return;
    if (existing->getStatus() == TaskStatus::Completed || existing->getStatus() == TaskStatus::Cancelled)
    {
        QMessageBox::information(&window, QStringLiteral("Изменение задачи"),
                                 QStringLiteral("Завершённую или отменённую задачу нельзя редактировать."));
        return;
    }

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Изменение задачи"));
    dialog.setMinimumWidth(470);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* titleEdit = new QLineEdit(QString::fromUtf8(existing->getTitle().data(),
        static_cast<qsizetype>(existing->getTitle().size())), &dialog);
    auto* descriptionEdit = new QTextEdit(&dialog);
    descriptionEdit->setPlainText(QString::fromUtf8(existing->getDescription().data(),
        static_cast<qsizetype>(existing->getDescription().size())));
    descriptionEdit->setMaximumHeight(90);
    auto* priorityCombo = new QComboBox(&dialog);
    priorityCombo->addItem(QStringLiteral("Низкий"), std::to_underlying(TaskPriority::Low));
    priorityCombo->addItem(QStringLiteral("Обычный"), std::to_underlying(TaskPriority::Normal));
    priorityCombo->addItem(QStringLiteral("Высокий"), std::to_underlying(TaskPriority::High));
    priorityCombo->addItem(QStringLiteral("Срочный"), std::to_underlying(TaskPriority::Urgent));
    priorityCombo->setCurrentIndex(priorityCombo->findData(std::to_underlying(existing->getPriority())));
    auto* startDate = new QDateEdit(toQDateValue(existing->getStartDate()), &dialog);
    auto* dueDate = new QDateEdit(toQDateValue(existing->getDueDate()), &dialog);
    startDate->setCalendarPopup(true);
    dueDate->setCalendarPopup(true);
    auto* estimate = new QSpinBox(&dialog);
    estimate->setRange(15, 100000);
    estimate->setSingleStep(30);
    estimate->setValue(existing->getEstimatedMinutes());

    form->addRow(QStringLiteral("Название:"), titleEdit);
    form->addRow(QStringLiteral("Описание:"), descriptionEdit);
    form->addRow(QStringLiteral("Приоритет:"), priorityCombo);
    form->addRow(QStringLiteral("Дата начала:"), startDate);
    form->addRow(QStringLiteral("Срок выполнения:"), dueDate);
    form->addRow(QStringLiteral("Планируемое время (мин.):"), estimate);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const std::string title = titleEdit->text().trimmed().toUtf8().toStdString();
    const std::string description = descriptionEdit->toPlainText().toUtf8().toStdString();
    const auto priority = static_cast<TaskPriority>(priorityCombo->currentData().toInt());
    const Date start = fromQDate(startDate->date());
    const Date due = fromQDate(dueDate->date());
    if (const int estimatedMinutes = estimate->value();
        !window.runSafely(QStringLiteral("Сохранение изменений задачи"), [this, taskId, &title, &description,
            priority, start, due, estimatedMinutes]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskManager.updateTask(
            taskId, Task::UpdateData{title, description, priority, start, due, estimatedMinutes}, *actor);
        agency.recordAudit(currentSession.getUserId(), "UPDATE", "TASK", taskId, title);
        window.persistData();
    }))
        return;

    refreshTasks();
    refreshCalendar();
    refreshReports();
}

void MainWindowManagementController::showSelectedTaskDetails()
{
    const int taskId = window.selectedId(tasks.table);
    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    if (!task)
        return;

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Информация о задаче №%1").arg(taskId));
    dialog.resize(620, 520);
    auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();

    const Project* project = agency.getManagers().projectManager.findProjectById(task->getProjectId());
    const Specialist* specialist = task->getAssignedSpecialistId().has_value()
        ? agency.getManagers().specialistManager.findSpecialistById(*task->getAssignedSpecialistId()) : nullptr;

    auto* details = new QLabel(&dialog);
    details->setWordWrap(true);
    details->setTextFormat(Qt::PlainText);
    details->setText(QStringLiteral(
        "Задача: %1\nПроект: %2\nИсполнитель: %3\n"
        "Статус: %4\nПриоритет: %5\nНачало: %6\n"
        "Срок: %7\nПланируемое время: %8 ч.\nФактическое время: %9 ч.\n\nОписание:\n%10")
        .arg(QString::fromUtf8(task->getTitle().data(), static_cast<qsizetype>(task->getTitle().size())))
        .arg(project ? QString::fromUtf8(project->getName().data(), static_cast<qsizetype>(project->getName().size())) : QStringLiteral("—"))
        .arg(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("Не назначен"))
        .arg(taskStatusText(task->getStatus()))
        .arg(taskPriorityText(task->getPriority()))
        .arg(toQDateValue(task->getStartDate()).toString(QStringLiteral("dd.MM.yyyy")))
        .arg(toQDateValue(task->getDueDate()).toString(QStringLiteral("dd.MM.yyyy")))
        .arg(static_cast<double>(task->getEstimatedMinutes()) / 60.0, 0, 'f', 1)
        .arg(static_cast<double>(agency.getManagers().timeEntryManager.getTaskRecordedMinutes(taskId)) / 60.0, 0, 'f', 1)
        .arg(QString::fromUtf8(task->getDescription().data(), static_cast<qsizetype>(task->getDescription().size()))));
    layout->addWidget(details);

    auto* history = new QTextEdit(&dialog);
    history->setReadOnly(true);
    QString historyText;
    for (const auto& comment : agency.getManagers().taskCommentManager.getComments())
    {
        if (comment.getTaskId() != taskId)
            continue;
        const User* author = agency.getManagers().userManager.findUserById(comment.getAuthorUserId());
        historyText += QStringLiteral("[%1] %2: %3\n")
            .arg(toQDateValue(comment.getCreatedDate()).toString(QStringLiteral("dd.MM.yyyy")))
            .arg(author ? QString::fromUtf8(author->getUsername().data(), static_cast<qsizetype>(author->getUsername().size()))
                        : QStringLiteral("Неизвестный пользователь"))
            .arg(QString::fromUtf8(comment.getText().data(), static_cast<qsizetype>(comment.getText().size())));
    }
    for (const auto& entry : agency.getManagers().timeEntryManager.getEntries())
    {
        if (entry.getTaskId() != taskId)
            continue;
        const Specialist* author = agency.getManagers().specialistManager.findSpecialistById(entry.getSpecialistId());
        historyText += QStringLiteral("[%1] Учёт времени: %2 ч. — %3 (%4)\n")
            .arg(toQDateValue(entry.getWorkDate()).toString(QStringLiteral("dd.MM.yyyy")))
            .arg(static_cast<double>(entry.getDurationMinutes()) / 60.0, 0, 'f', 1)
            .arg(QString::fromUtf8(entry.getDescription().data(), static_cast<qsizetype>(entry.getDescription().size())))
            .arg(author ? QString::fromUtf8(author->getName().data(), static_cast<qsizetype>(author->getName().size()))
                        : QStringLiteral("Неизвестный специалист"));
    }
    history->setPlainText(historyText.isEmpty() ? QStringLiteral("Комментарии и записи рабочего времени отсутствуют.") : historyText);
    layout->addWidget(history);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    dialog.exec();
}

void MainWindowManagementController::assignSelectedTask()
{
    requireCurrentPermission(Permission::ManageTasks);
    const int taskId = window.selectedId(tasks.table);
    if (taskId <= 0)
        return;
    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    if (task == nullptr)
        return;
    const Project* project = agency.getManagers().projectManager.findProjectById(task->getProjectId());
    if (project == nullptr)
        return;
    const Service* service = task->getServiceId().has_value()
        ? project->findServiceById(*task->getServiceId()) : nullptr;

    QStringList specialistNames;
    std::vector<int> specialistIds;
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive() || !hasActiveSpecialistAccount(agency, specialist.getId()))
            continue;
        if (service != nullptr && !isSpecialistEligibleForService(specialist, *service))
            continue;
        specialistNames.append(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())));
        specialistIds.push_back(specialist.getId());
    }
    if (specialistNames.isEmpty())
    {
        QMessageBox::information(&window, QStringLiteral("Назначение задачи"),
            QStringLiteral("Нет активных специалистов с действующими учётными записями. Сначала создайте учётную запись специалиста."));
        return;
    }
    bool accepted = false;
    const QString selected = QInputDialog::getItem(&window, QStringLiteral("Исполнитель"),
        QStringLiteral("Выберите специалиста:"), specialistNames, 0, false, &accepted);
    if (!accepted) return;
    const int index = specialistNames.indexOf(selected);
    if (index < 0) return;

    if (!window.runSafely(QStringLiteral("Назначение задачи"), [this, taskId, specialistId = specialistIds[static_cast<std::size_t>(index)]]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskManager.assignSpecialist(taskId, specialistId, *actor);
        agency.recordAudit(currentSession.getUserId(), "ASSIGN", "TASK", taskId,
                           std::format("specialistId={}", specialistId));
        notifyAssignedTask(agency, specialistId, taskId);
        window.persistData();
    }))
        return;
    refreshTasks();
}

void MainWindowManagementController::changeSelectedTaskStatus(TaskStatus status)
{
    const int taskId = window.selectedId(tasks.table);
    if (taskId <= 0)
        return;

    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    if (task == nullptr)
        return;

    if (const TaskStatus previousStatus = task->getStatus();
        !window.runSafely(QStringLiteral("Изменение состояния задачи"),
        [this, taskId, status, previousStatus]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");

        agency.getManagers().taskManager.changeStatus(taskId, status, *actor);
        agency.recordAudit(currentSession.getUserId(), "STATUS", "TASK", taskId,
                           std::format("status={}", std::to_underlying(status)));

        const Task* updated = agency.getManagers().taskManager.findTaskById(taskId);
        if (updated == nullptr)
            return;

        notifyTaskStatusChanged(agency, *updated, status, previousStatus);
        if (status == TaskStatus::OnReview)
            notifyManagersAboutReview(agency, taskId);
        window.persistData();
    }))
        return;

    refreshTasks();
}

void MainWindowManagementController::addCommentToSelectedTask()
{
    const int taskId = window.selectedId(tasks.table);
    if (taskId <= 0) return;
    bool accepted = false;
    const QString text = QInputDialog::getMultiLineText(&window, QStringLiteral("Комментарий"),
        QStringLiteral("Введите комментарий к задаче:"), {}, &accepted);
    if (!accepted || text.trimmed().isEmpty()) return;
    if (!window.runSafely(QStringLiteral("Добавление комментария"), [this, taskId, text]
    {
        const User* author = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!author)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskCommentManager.addComment(taskId, *author, fromQDate(QDate::currentDate()),
                                                  text.toUtf8().toStdString());
        agency.recordAudit(currentSession.getUserId(), "COMMENT", "TASK", taskId, "Task comment added");
        window.persistData();
    }))
        return;
}

void MainWindowManagementController::recordTimeForSelectedTask()
{
    const int taskId = window.selectedId(tasks.table);
    if (taskId <= 0) return;
    bool accepted = false;
    const int minutes = QInputDialog::getInt(&window, QStringLiteral("Учёт времени"),
        QStringLiteral("Сколько минут было затрачено?"), 60, 1, 1440, 15, &accepted);
    if (!accepted) return;
    const QString description = QInputDialog::getText(&window, QStringLiteral("Учёт времени"),
        QStringLiteral("Кратко опишите выполненную работу:"), QLineEdit::Normal, {}, &accepted);
    if (!accepted) return;
    if (!window.runSafely(QStringLiteral("Запись рабочего времени"), [this, taskId, minutes, description]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().timeEntryManager.addEntry(taskId, *actor, fromQDate(QDate::currentDate()),
                                              minutes, description.toUtf8().toStdString());
        agency.recordAudit(currentSession.getUserId(), "TIME", "TASK", taskId,
                           std::format("minutes={}", minutes));
        window.persistData();
    }))
        return;
}

void MainWindowManagementController::addUser()
{
    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Новая учётная запись"));
    dialog.setMinimumWidth(420);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* usernameEdit = new QLineEdit(&dialog);
    auto* passwordEdit = new QLineEdit(&dialog);
    passwordEdit->setEchoMode(QLineEdit::Password);
    auto* roleCombo = new QComboBox(&dialog);
    roleCombo->addItem(QStringLiteral("Администратор"), std::to_underlying(Role::Admin));
    roleCombo->addItem(QStringLiteral("Менеджер"), std::to_underlying(Role::Manager));
    roleCombo->addItem(QStringLiteral("Специалист"), std::to_underlying(Role::Specialist));
    auto* specialistCombo = new QComboBox(&dialog);
    specialistCombo->addItem(QStringLiteral("Выберите специалиста"), -1);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
        if (specialist.isActive())
            specialistCombo->addItem(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    specialistCombo->setEnabled(false);
    QObject::connect(roleCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog, [roleCombo, specialistCombo](int)
    {
        specialistCombo->setEnabled(roleCombo->currentData().toInt() == std::to_underlying(Role::Specialist));
    });
    form->addRow(QStringLiteral("Логин:"), usernameEdit);
    form->addRow(QStringLiteral("Пароль:"), passwordEdit);
    form->addRow(QStringLiteral("Роль:"), roleCombo);
    form->addRow(QStringLiteral("Профиль специалиста:"), specialistCombo);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) return;

    const auto role = static_cast<Role>(roleCombo->currentData().toInt());
    const int specialistValue = specialistCombo->currentData().toInt();
    const std::optional<int> specialistId = role == Role::Specialist && specialistValue > 0
        ? std::optional<int>(specialistValue) : std::nullopt;
    const std::string username = usernameEdit->text().trimmed().toUtf8().toStdString();
    const std::string password = passwordEdit->text().toUtf8().toStdString();
    if (int userId = 0;
        !window.runSafely(QStringLiteral("Создание пользователя"), [this, &userId, &username, &password, role, specialistId]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        userId = agency.getManagers().userManager.createUser(username, password, role, *actor, specialistId);
        agency.recordAudit(currentSession.getUserId(), "CREATE", "USER", userId,
                           std::format("role={}", roleToString(role)));
        window.persistData();
    }))
        return;
    refreshUsers();
}

void MainWindowManagementController::toggleSelectedUser()
{
    const int userId = window.selectedId(users.table);
    if (userId <= 0) return;
    const User* user = agency.getManagers().userManager.findUserById(userId);
    if (!user) return;
    if (const bool newActive = !user->isActive();
        !window.runSafely(QStringLiteral("Изменение состояния пользователя"), [this, userId, newActive]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().userManager.setActive(userId, newActive, *actor);
        agency.recordAudit(currentSession.getUserId(), newActive ? "UNBLOCK" : "BLOCK", "USER", userId, {});
        window.persistData();
    }))
        return;
    refreshUsers();
}

void MainWindowManagementController::removeSelectedUser()
{
    const int userId = window.selectedId(users.table);
    if (userId <= 0)
        return;

    const User* selectedUser = agency.getManagers().userManager.findUserById(userId);
    if (selectedUser == nullptr)
        return;

    if (userId == currentSession.getUserId())
    {
        QMessageBox::warning(&window, QStringLiteral("Удаление учётной записи"),
            QStringLiteral("Нельзя удалить учётную запись, под которой выполнен текущий вход."));
        return;
    }

    if (selectedUser->isActive())
    {
        QMessageBox::information(&window, QStringLiteral("Удаление учётной записи"),
            QStringLiteral("Сначала заблокируйте учётную запись. После этого система проверит, можно ли удалить её без потери истории."));
        return;
    }

    const QString username = QString::fromUtf8(selectedUser->getUsername().data(),
        static_cast<qsizetype>(selectedUser->getUsername().size()));
    if (const auto answer = QMessageBox::warning(&window, QStringLiteral("Удаление учётной записи"),
            QStringLiteral("Вы собираетесь безвозвратно удалить учётную запись «%1».\n\n"
                           "Удаление разрешается только для заблокированной учётной записи, которая не имеет истории работы. "
                           "Если пользователь создавал задачи, был назначен на услуги или задачи, выполнял работы, "
                           "оставлял комментарии, учитывал время, регистрировал расходы или взаимодействовал с клиентами, "
                           "система запретит удаление. "
                           "Персональные уведомления будут удалены вместе с учётной записью, связанный профиль специалиста "
                           "будет деактивирован, а журнал аудита сохранится.\n\nПродолжить?").arg(username),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        answer != QMessageBox::Yes)
        return;

    if (!window.runSafely(QStringLiteral("Удаление учётной записи"), [this, userId]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (actor == nullptr)
            throw AuthorizationException("Current user account was not found");

        agency.getManagers().userManager.removeUser(userId, *actor);
        window.persistData();
    }))
        return;

    window.refreshAll();
    QMessageBox::information(&window, QStringLiteral("Удаление учётной записи"),
        QStringLiteral("Учётная запись «%1» удалена.").arg(username));
}

void MainWindowManagementController::changeSelectedUserRole()
{
    const int userId = window.selectedId(users.table);
    const User* existing = agency.getManagers().userManager.findUserById(userId);
    if (!existing)
        return;
    if (userId == currentSession.getUserId())
    {
        QMessageBox::information(&window, QStringLiteral("Изменение роли"),
                                 QStringLiteral("Нельзя изменить роль текущей учётной записи."));
        return;
    }

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Изменение роли пользователя"));
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* roleCombo = new QComboBox(&dialog);
    roleCombo->addItem(QStringLiteral("Администратор"), std::to_underlying(Role::Admin));
    roleCombo->addItem(QStringLiteral("Менеджер"), std::to_underlying(Role::Manager));
    roleCombo->addItem(QStringLiteral("Специалист"), std::to_underlying(Role::Specialist));
    roleCombo->setCurrentIndex(roleCombo->findData(std::to_underlying(existing->getRole())));
    auto* specialistCombo = new QComboBox(&dialog);
    specialistCombo->addItem(QStringLiteral("Выберите специалиста"), -1);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (specialist.isActive())
            specialistCombo->addItem(QString::fromUtf8(specialist.getName().data(),
                static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    }
    if (existing->getSpecialistId().has_value())
        specialistCombo->setCurrentIndex(specialistCombo->findData(*existing->getSpecialistId()));
    specialistCombo->setEnabled(existing->getRole() == Role::Specialist);
    QObject::connect(roleCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
            [roleCombo, specialistCombo](int)
    {
        specialistCombo->setEnabled(roleCombo->currentData().toInt() == std::to_underlying(Role::Specialist));
    });
    form->addRow(QStringLiteral("Новая роль:"), roleCombo);
    form->addRow(QStringLiteral("Профиль специалиста:"), specialistCombo);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const auto role = static_cast<Role>(roleCombo->currentData().toInt());
    const int specialistValue = specialistCombo->currentData().toInt();
    const std::optional<int> specialistId = role == Role::Specialist && specialistValue > 0
        ? std::optional<int>(specialistValue) : std::nullopt;
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().userManager.setRole(userId, role, *actor, specialistId);
    agency.recordAudit(currentSession.getUserId(), "ROLE", "USER", userId, roleToString(role));
    window.persistData();
    window.refreshAll();
}

void MainWindowManagementController::viewAuditLog()
{
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    AuthorizationManager::requirePermission(*actor, Permission::ViewAuditLog);

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Журнал действий пользователей"));
    dialog.resize(760, 520);
    auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();
    auto* entries = new QTextEdit(&dialog);
    entries->setReadOnly(true);
    const auto lines = agency.getAuditManager().readRecentEntries(200);
    QString text;
    for (const auto& line : lines)
        text += QString::fromUtf8(line.data(), static_cast<qsizetype>(line.size())) + QLatin1Char('\n');
    entries->setPlainText(text.isEmpty() ? QStringLiteral("Записей в журнале пока нет.") : text);
    layout->addWidget(entries);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    dialog.exec();
}

void MainWindowManagementController::changeOwnPassword()
{
    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Смена пароля"));
    dialog.setMinimumWidth(390);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* oldPassword = new QLineEdit(&dialog);
    auto* newPassword = new QLineEdit(&dialog);
    auto* confirmPassword = new QLineEdit(&dialog);
    oldPassword->setEchoMode(QLineEdit::Password);
    newPassword->setEchoMode(QLineEdit::Password);
    confirmPassword->setEchoMode(QLineEdit::Password);
    form->addRow(QStringLiteral("Текущий пароль:"), oldPassword);
    form->addRow(QStringLiteral("Новый пароль:"), newPassword);
    form->addRow(QStringLiteral("Повторите пароль:"), confirmPassword);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (newPassword->text() != confirmPassword->text())
        throw ValidationException("The new passwords do not match");

    const std::string currentPassword = oldPassword->text().toUtf8().toStdString();
    if (const UserSession verifiedSession = agency.getAuthManager().authenticate(currentSession.getUsername(), currentPassword);
        !verifiedSession.isValid() || verifiedSession.getUserId() != currentSession.getUserId())
        throw AuthenticationException("The current password is incorrect");

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().userManager.changePassword(currentSession.getUserId(),
        newPassword->text().toUtf8().toStdString(), *actor);
    agency.recordAudit(currentSession.getUserId(), "PASSWORD", "USER", currentSession.getUserId(),
                       "User changed their own password");
    window.persistData();
    QMessageBox::information(&window, QStringLiteral("Смена пароля"),
                             QStringLiteral("Пароль успешно изменён."));
}

void MainWindowManagementController::logout()
{
    if (const auto answer = QMessageBox::question(&window, QStringLiteral("Выход из системы"),
            QStringLiteral("Завершить текущий сеанс?"), QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        answer != QMessageBox::Yes)
        return;

    if (!window.saveData())
        return;
    agency.recordAudit(currentSession.getUserId(), "LOGOUT", "USER", currentSession.getUserId(),
                       "User session ended");
    if (!window.runSafely(QStringLiteral("Сохранение журнала выхода"), [this] { window.persistData(); }))
        return;
    currentSession.clear();
    if (!initializeUsersAndAuthenticate())
    {
        window.close();
        return;
    }

    window.setDataActionsEnabled(dataLoaded);
    configureRoleAccess();
    window.refreshAll();
}

void MainWindowManagementController::resetSelectedUserPassword()
{
    const int userId = window.selectedId(users.table);
    if (userId <= 0 || !agency.getManagers().userManager.findUserById(userId))
        return;

    bool accepted = false;
    const QString password = QInputDialog::getText(&window, QStringLiteral("Сброс пароля"),
        QStringLiteral("Введите новый пароль (не менее 8 символов):"), QLineEdit::Password, {}, &accepted);
    if (!accepted)
        return;

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().userManager.changePassword(userId, password.toUtf8().toStdString(), *actor);
    agency.recordAudit(currentSession.getUserId(), "PASSWORD", "USER", userId, "Administrator reset the password");
    window.persistData();
    QMessageBox::information(&window, QStringLiteral("Сброс пароля"),
                             QStringLiteral("Пароль пользователя успешно изменён."));
}

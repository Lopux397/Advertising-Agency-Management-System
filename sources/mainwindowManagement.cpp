#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/passwordHasher.h"
#include "../headers/csvExporter.h"
#include "../headers/authorizationManager.h"
#include "ui_mainwindow.h"

#include <QByteArray>
#include <QCalendarWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QFileDialog>
#include <QGridLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTextEdit>
#include <algorithm>
#include <format>
#include <stdexcept>
#include <optional>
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

QString taskStatusText(TaskStatus status)
{
    switch (status)
    {
    case TaskStatus::New: return QStringLiteral("Новая");
    case TaskStatus::Assigned: return QStringLiteral("Назначена");
    case TaskStatus::InProgress: return QStringLiteral("В работе");
    case TaskStatus::OnReview: return QStringLiteral("На проверке");
    case TaskStatus::Completed: return QStringLiteral("Выполнена");
    case TaskStatus::Blocked: return QStringLiteral("Заблокирована");
    case TaskStatus::Cancelled: return QStringLiteral("Отменена");
    }
    return QStringLiteral("Неизвестно");
}

QString taskPriorityText(TaskPriority priority)
{
    switch (priority)
    {
    case TaskPriority::Low: return QStringLiteral("Низкий");
    case TaskPriority::Normal: return QStringLiteral("Обычный");
    case TaskPriority::High: return QStringLiteral("Высокий");
    case TaskPriority::Urgent: return QStringLiteral("Срочный");
    }
    return QStringLiteral("Неизвестно");
}

QString roleText(Role role)
{
    switch (role)
    {
    case Role::Admin: return QStringLiteral("Администратор");
    case Role::Manager: return QStringLiteral("Менеджер");
    case Role::Specialist: return QStringLiteral("Специалист");
    }
    return QStringLiteral("Неизвестно");
}

QString interactionTypeText(InteractionType type)
{
    switch (type)
    {
    case InteractionType::PhoneCall: return QStringLiteral("Звонок");
    case InteractionType::Meeting: return QStringLiteral("Встреча");
    case InteractionType::Email: return QStringLiteral("Электронное письмо");
    case InteractionType::Negotiation: return QStringLiteral("Переговоры");
    case InteractionType::Note: return QStringLiteral("Примечание");
    }
    return QStringLiteral("Неизвестно");
}

QString notificationTypeText(NotificationType type)
{
    switch (type)
    {
    case NotificationType::TaskAssigned: return QStringLiteral("Назначение задачи");
    case NotificationType::TaskReturned: return QStringLiteral("Возврат на доработку");
    case NotificationType::TaskSubmitted: return QStringLiteral("Проверка задачи");
    case NotificationType::DeadlineApproaching: return QStringLiteral("Приближение срока");
    case NotificationType::TaskOverdue: return QStringLiteral("Просрочка задачи");
    case NotificationType::TaskUpdated: return QStringLiteral("Изменение задачи");
    case NotificationType::General: return QStringLiteral("Общее");
    }
    return QStringLiteral("Неизвестно");
}

QString expenseCategoryText(ExpenseCategory category)
{
    switch (category)
    {
    case ExpenseCategory::AdvertisingPlacement: return QStringLiteral("Размещение рекламы");
    case ExpenseCategory::Production: return QStringLiteral("Производство материалов");
    case ExpenseCategory::Contractor: return QStringLiteral("Оплата подрядчиков");
    case ExpenseCategory::Promotion: return QStringLiteral("Продвижение");
    case ExpenseCategory::Other: return QStringLiteral("Прочие расходы");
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
    for (const auto& user : agency.getUsers())
    {
        if (user.isActive() && user.getRole() == Role::Specialist &&
            user.getSpecialistId() == specialistId)
            return true;
    }
    return false;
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
    auto* item = new QTableWidgetItem(text);
    if (id >= 0)
        item->setData(Qt::UserRole, id);
    return item;
}
}

bool MainWindow::initializeUsersAndAuthenticate()
{
    while (agency.getUsers().empty())
    {
        QDialog dialog(this);
        dialog.setWindowTitle(QStringLiteral("Первоначальная настройка"));
        dialog.setMinimumWidth(390);
        auto* layout = new QVBoxLayout(&dialog);
        auto* description = new QLabel(
            QStringLiteral("В системе пока нет учётных записей. Создайте первоначальную учётную запись администратора."),
            &dialog);
        description->setWordWrap(true);
        layout->addWidget(description);

        auto* form = new QFormLayout;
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
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() != QDialog::Accepted)
            return false;
        if (passwordEdit->text() != confirmEdit->text())
        {
            QMessageBox::warning(this, QStringLiteral("Проверка пароля"),
                                 QStringLiteral("Введённые пароли не совпадают. Повторите ввод."));
            continue;
        }

        const std::string username = usernameEdit->text().trimmed().toUtf8().toStdString();
        const std::string password = passwordEdit->text().toUtf8().toStdString();
        if (!runSafely(QStringLiteral("Создание первоначального администратора"), [this, &username, &password]
        {
            const int userId = agency.getUserManager().createInitialAdmin(username, password);
            agency.recordAudit(userId, "CREATE", "USER", userId, "Initial administrator account created");
            persistData();
        }))
            continue;
    }

    while (true)
    {
        QDialog dialog(this);
        dialog.setWindowTitle(QStringLiteral("Вход в систему"));
        dialog.setMinimumWidth(360);
        auto* layout = new QVBoxLayout(&dialog);
        auto* heading = new QLabel(QStringLiteral("Система управления рекламным агентством"), &dialog);
        QFont headingFont = heading->font();
        headingFont.setBold(true);
        heading->setFont(headingFont);
        layout->addWidget(heading);

        auto* form = new QFormLayout;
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
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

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
        catch (const std::exception& error)
        {
            agency.logWarning(std::string("Authentication failed: ") + error.what());
            QMessageBox::warning(this, QStringLiteral("Ошибка авторизации"),
                                 QStringLiteral("Неверный логин или пароль, либо учётная запись заблокирована."));
        }
    }
}

void MainWindow::initializeManagementPages()
{
    int navigationIndex = std::max(0, ui->verticalLayout->count() - 1);
    auto addNavigationButton = [this, &navigationIndex](QPushButton*& button, const QString& caption,
                                                        const QString& objectName)
    {
        button = new QPushButton(caption, this);
        button->setObjectName(objectName);
        ui->verticalLayout->insertWidget(navigationIndex++, button);
    };
    addNavigationButton(tasksButton, QStringLiteral("Задачи"), QStringLiteral("tasksButton"));
    addNavigationButton(financeButton, QStringLiteral("Финансы"), QStringLiteral("financeButton"));
    addNavigationButton(calendarButton, QStringLiteral("Календарь"), QStringLiteral("calendarButton"));
    addNavigationButton(reportsButton, QStringLiteral("Отчёты"), QStringLiteral("reportsButton"));
    addNavigationButton(notificationsButton, QStringLiteral("Уведомления"), QStringLiteral("notificationsButton"));
    addNavigationButton(usersButton, QStringLiteral("Пользователи"), QStringLiteral("usersButton"));

    tasksPage = new QWidget(ui->contentStack);
    tasksPage->setObjectName(QStringLiteral("tasksPage"));
    auto* tasksLayout = new QVBoxLayout(tasksPage);
    auto* title = new QLabel(QStringLiteral("Управление задачами"), tasksPage);
    QFont titleFont = title->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    title->setFont(titleFont);
    tasksLayout->addWidget(title);
    tasksSummaryLabel = new QLabel(tasksPage);
    tasksSummaryLabel->setWordWrap(true);
    tasksLayout->addWidget(tasksSummaryLabel);

    tasksTable = new QTableWidget(0, 7, tasksPage);
    tasksTable->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Задача"),
        QStringLiteral("Проект"), QStringLiteral("Исполнитель"), QStringLiteral("Срок"),
        QStringLiteral("Приоритет"), QStringLiteral("Статус")});
    prepareManagementTable(tasksTable);
    tasksLayout->addWidget(tasksTable);

    auto* actionsLayout = new QGridLayout;
    addTaskButton = new QPushButton(QStringLiteral("Создать задачу"), tasksPage);
    editTaskButton = new QPushButton(QStringLiteral("Изменить задачу"), tasksPage);
    assignTaskButton = new QPushButton(QStringLiteral("Назначить исполнителя"), tasksPage);
    startTaskButton = new QPushButton(QStringLiteral("Начать работу"), tasksPage);
    submitTaskButton = new QPushButton(QStringLiteral("Передать на проверку"), tasksPage);
    blockTaskButton = new QPushButton(QStringLiteral("Заблокировать"), tasksPage);
    acceptTaskButton = new QPushButton(QStringLiteral("Принять результат"), tasksPage);
    returnTaskButton = new QPushButton(QStringLiteral("Вернуть на доработку"), tasksPage);
    cancelTaskButton = new QPushButton(QStringLiteral("Отменить задачу"), tasksPage);
    commentTaskButton = new QPushButton(QStringLiteral("Комментарий"), tasksPage);
    timeTaskButton = new QPushButton(QStringLiteral("Учёт времени"), tasksPage);
    int actionIndex = 0;
    for (auto* button : {addTaskButton, editTaskButton, assignTaskButton, startTaskButton, submitTaskButton,
                         blockTaskButton, acceptTaskButton, returnTaskButton, cancelTaskButton,
                         commentTaskButton, timeTaskButton})
    {
        const int row = actionIndex / 6;
        const int column = actionIndex % 6;
        actionsLayout->addWidget(button, row, column);
        ++actionIndex;
    }
    tasksLayout->addLayout(actionsLayout);
    ui->contentStack->addWidget(tasksPage);

    usersPage = new QWidget(ui->contentStack);
    usersPage->setObjectName(QStringLiteral("usersPage"));
    auto* usersLayout = new QVBoxLayout(usersPage);
    auto* usersTitle = new QLabel(QStringLiteral("Управление пользователями"), usersPage);
    usersTitle->setFont(titleFont);
    usersLayout->addWidget(usersTitle);
    usersTable = new QTableWidget(0, 5, usersPage);
    usersTable->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Логин"),
        QStringLiteral("Роль"), QStringLiteral("Специалист"), QStringLiteral("Состояние")});
    prepareManagementTable(usersTable);
    usersLayout->addWidget(usersTable);
    auto* userActions = new QHBoxLayout;
    addUserButton = new QPushButton(QStringLiteral("Добавить пользователя"), usersPage);
    changeUserRoleButton = new QPushButton(QStringLiteral("Изменить роль"), usersPage);
    resetUserPasswordButton = new QPushButton(QStringLiteral("Сбросить пароль"), usersPage);
    toggleUserButton = new QPushButton(QStringLiteral("Заблокировать / разблокировать"), usersPage);
    viewAuditLogButton = new QPushButton(QStringLiteral("Журнал действий"), usersPage);
    userActions->addWidget(addUserButton);
    userActions->addWidget(changeUserRoleButton);
    userActions->addWidget(resetUserPasswordButton);
    userActions->addWidget(toggleUserButton);
    userActions->addWidget(viewAuditLogButton);
    usersLayout->addLayout(userActions);
    ui->contentStack->addWidget(usersPage);

    calendarPage = new QWidget(ui->contentStack);
    calendarPage->setObjectName(QStringLiteral("calendarPage"));
    auto* calendarLayout = new QVBoxLayout(calendarPage);
    auto* calendarTitle = new QLabel(QStringLiteral("Календарь работ"), calendarPage);
    calendarTitle->setFont(titleFont);
    calendarLayout->addWidget(calendarTitle);
    calendarWidget = new QCalendarWidget(calendarPage);
    calendarWidget->setGridVisible(true);
    calendarLayout->addWidget(calendarWidget);
    calendarTasksTable = new QTableWidget(0, 5, calendarPage);
    calendarTasksTable->setHorizontalHeaderLabels({QStringLiteral("Тип"), QStringLiteral("Событие"),
        QStringLiteral("Название"), QStringLiteral("Ответственный"), QStringLiteral("Состояние")});
    prepareManagementTable(calendarTasksTable);
    calendarLayout->addWidget(calendarTasksTable);
    ui->contentStack->addWidget(calendarPage);

    financePage = new QWidget(ui->contentStack);
    financePage->setObjectName(QStringLiteral("financePage"));
    auto* financeLayout = new QVBoxLayout(financePage);
    auto* financeTitle = new QLabel(QStringLiteral("Финансовый учёт кампаний"), financePage);
    financeTitle->setFont(titleFont);
    financeLayout->addWidget(financeTitle);
    financeSummaryLabel = new QLabel(financePage);
    financeSummaryLabel->setWordWrap(true);
    financeLayout->addWidget(financeSummaryLabel);
    financeTable = new QTableWidget(0, 7, financePage);
    financeTable->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Дата"),
        QStringLiteral("Кампания"), QStringLiteral("Категория"), QStringLiteral("Описание"),
        QStringLiteral("Сумма, BYN"), QStringLiteral("Зарегистрировал")});
    prepareManagementTable(financeTable);
    financeLayout->addWidget(financeTable);
    auto* financeHint = new QLabel(
        QStringLiteral("Для регистрации нового расхода откройте раздел «Кампании» и выберите нужную кампанию."),
        financePage);
    financeHint->setWordWrap(true);
    financeLayout->addWidget(financeHint);
    ui->contentStack->addWidget(financePage);

    reportsPage = new QWidget(ui->contentStack);
    reportsPage->setObjectName(QStringLiteral("reportsPage"));
    auto* reportsLayout = new QVBoxLayout(reportsPage);
    auto* reportsTitle = new QLabel(QStringLiteral("Аналитика и отчёты"), reportsPage);
    reportsTitle->setFont(titleFont);
    reportsLayout->addWidget(reportsTitle);
    reportSummaryLabel = new QLabel(reportsPage);
    reportSummaryLabel->setWordWrap(true);
    reportsLayout->addWidget(reportSummaryLabel);
    workloadTable = new QTableWidget(0, 7, reportsPage);
    workloadTable->setHorizontalHeaderLabels({QStringLiteral("Специалист"), QStringLiteral("Активные задачи"),
        QStringLiteral("Завершено"), QStringLiteral("Просрочено"), QStringLiteral("План, ч"),
        QStringLiteral("Факт, ч"), QStringLiteral("Загрузка, %")});
    prepareManagementTable(workloadTable);
    reportsLayout->addWidget(workloadTable);
    exportReportButton = new QPushButton(QStringLiteral("Экспортировать отчёт CSV"), reportsPage);
    reportsLayout->addWidget(exportReportButton, 0, Qt::AlignRight);
    ui->contentStack->addWidget(reportsPage);

    notificationsPage = new QWidget(ui->contentStack);
    notificationsPage->setObjectName(QStringLiteral("notificationsPage"));
    auto* notificationsLayout = new QVBoxLayout(notificationsPage);
    auto* notificationsTitle = new QLabel(QStringLiteral("Уведомления"), notificationsPage);
    notificationsTitle->setFont(titleFont);
    notificationsLayout->addWidget(notificationsTitle);
    notificationsTable = new QTableWidget(0, 5, notificationsPage);
    notificationsTable->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Дата"),
        QStringLiteral("Тип"), QStringLiteral("Сообщение"), QStringLiteral("Состояние")});
    prepareManagementTable(notificationsTable);
    notificationsLayout->addWidget(notificationsTable);
    markNotificationReadButton = new QPushButton(QStringLiteral("Отметить как прочитанное"), notificationsPage);
    notificationsLayout->addWidget(markNotificationReadButton, 0, Qt::AlignRight);
    ui->contentStack->addWidget(notificationsPage);

    const QString managementPageStyle = QStringLiteral(R"(
        QWidget#tasksPage, QWidget#usersPage, QWidget#calendarPage,
        QWidget#financePage, QWidget#reportsPage, QWidget#notificationsPage {
            background-color: #4d1b7b;
            border: 1px solid #673888;
            border-radius: 12px;
        }
        QLabel {
            color: #FFFFFF;
            background: transparent;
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
    for (QWidget* page : {tasksPage, usersPage, calendarPage, financePage, reportsPage, notificationsPage})
        page->setStyleSheet(managementPageStyle);

    accountStatusLabel = new QLabel(this);
    changePasswordButton = new QPushButton(QStringLiteral("Сменить пароль"), this);
    logoutButton = new QPushButton(QStringLiteral("Выйти"), this);
    ui->statusbar->addPermanentWidget(accountStatusLabel);
    ui->statusbar->addPermanentWidget(changePasswordButton);
    ui->statusbar->addPermanentWidget(logoutButton);

    if (auto* clientsGrid = ui->clientsPage->findChild<QGridLayout*>(QStringLiteral("gridLayout_2")))
    {
        addClientInteractionButton = new QPushButton(QStringLiteral("История контактов"), ui->clientsPage);
        addClientInteractionButton->setObjectName(QStringLiteral("clientInteractionsButton"));
        clientsGrid->addWidget(addClientInteractionButton, 0, 5);
    }

    refreshTasks();
    refreshUsers();
    refreshCalendar();
    refreshFinance();
    refreshNotifications();
    refreshReports();
}

void MainWindow::requireCurrentPermission(Permission permission) const
{
    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (actor == nullptr || !currentSession.isValid())
        throw std::runtime_error("No authenticated user session is active");
    AuthorizationManager::requirePermission(*actor, permission);
}

void MainWindow::configureRoleAccess()
{
    const bool administrator = currentSession.getRole() == Role::Admin;
    const bool manager = administrator || currentSession.getRole() == Role::Manager;

    ui->clientsButton->setVisible(manager);
    ui->specialistsButton->setVisible(manager);
    ui->campaignsButton->setVisible(manager);
    ui->projectsButton->setVisible(manager);
    tasksButton->setVisible(true);
    financeButton->setVisible(manager);
    usersButton->setVisible(administrator);
    calendarButton->setVisible(true);
    notificationsButton->setVisible(true);
    reportsButton->setVisible(manager);
    if (addClientInteractionButton)
        addClientInteractionButton->setVisible(manager);

    ui->saveButton->setVisible(true);

    for (auto* button : {ui->addClientButton, ui->editClientButton, ui->removeClientButton,
                         ui->addSpecialistsButton, ui->editSpecialistButton, ui->removeSpecialistButton,
                         ui->addCampaignsButton, ui->editCampaignButton, ui->removeCampaignButton,
                         ui->addCampaignExpenseButton, ui->addProjectButton, ui->editProjectButton,
                         ui->removeProjectButton})
        button->setEnabled(manager);

    addTaskButton->setVisible(manager);
    editTaskButton->setVisible(manager);
    assignTaskButton->setVisible(manager);
    startTaskButton->setVisible(!manager);
    submitTaskButton->setVisible(!manager);
    blockTaskButton->setVisible(true);
    acceptTaskButton->setVisible(manager);
    returnTaskButton->setVisible(manager);
    cancelTaskButton->setVisible(manager);
    commentTaskButton->setVisible(true);
    timeTaskButton->setVisible(currentSession.getRole() == Role::Specialist);

    addUserButton->setVisible(administrator);
    changeUserRoleButton->setVisible(administrator);
    resetUserPasswordButton->setVisible(administrator);
    toggleUserButton->setVisible(administrator);
    viewAuditLogButton->setVisible(administrator);
    accountStatusLabel->setText(QStringLiteral("%1 — %2")
        .arg(QString::fromUtf8(currentSession.getUsername().data(),
                               static_cast<qsizetype>(currentSession.getUsername().size())))
        .arg(roleText(currentSession.getRole())));
    if (!manager)
    {
        ui->contentStack->setCurrentWidget(tasksPage);
        ui->pageTitleLabel->setText(QStringLiteral("Задачи"));
    }
}

void MainWindow::connectManagementActions()
{
    connect(tasksButton, &QPushButton::clicked, this, [this]
    {
        ui->contentStack->setCurrentWidget(tasksPage);
        ui->pageTitleLabel->setText(QStringLiteral("Задачи"));
        refreshTasks();
    });
    connect(usersButton, &QPushButton::clicked, this, [this]
    {
        ui->contentStack->setCurrentWidget(usersPage);
        ui->pageTitleLabel->setText(QStringLiteral("Пользователи"));
        refreshUsers();
    });
    connect(financeButton, &QPushButton::clicked, this, [this]
    {
        ui->contentStack->setCurrentWidget(financePage);
        ui->pageTitleLabel->setText(QStringLiteral("Финансы"));
        refreshFinance();
    });
    connect(calendarButton, &QPushButton::clicked, this, [this]
    {
        ui->contentStack->setCurrentWidget(calendarPage);
        ui->pageTitleLabel->setText(QStringLiteral("Календарь"));
        refreshCalendar();
    });
    connect(reportsButton, &QPushButton::clicked, this, [this]
    {
        ui->contentStack->setCurrentWidget(reportsPage);
        ui->pageTitleLabel->setText(QStringLiteral("Отчёты"));
        refreshReports();
    });
    connect(notificationsButton, &QPushButton::clicked, this, [this]
    {
        ui->contentStack->setCurrentWidget(notificationsPage);
        ui->pageTitleLabel->setText(QStringLiteral("Уведомления"));
        refreshNotifications();
    });
    if (calendarWidget)
        connect(calendarWidget, &QCalendarWidget::selectionChanged, this, [this] { refreshCalendar(); });
    connect(markNotificationReadButton, &QPushButton::clicked, this, [this]
    {
        runSafely(QStringLiteral("Изменение уведомления"), [this] { markSelectedNotificationRead(); });
    });
    connect(exportReportButton, &QPushButton::clicked, this, [this]
    {
        runSafely(QStringLiteral("Экспорт отчёта"), [this] { exportReport(); });
    });
    if (addClientInteractionButton)
        connect(addClientInteractionButton, &QPushButton::clicked, this, [this]
        {
            runSafely(QStringLiteral("История взаимодействия с клиентом"), [this] { addClientInteraction(); });
        });
    connect(addTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Создание задачи"), [this] { addTask(); }); });
    connect(editTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Изменение задачи"), [this] { editSelectedTask(); }); });
    connect(assignTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Назначение исполнителя"), [this] { assignSelectedTask(); }); });
    connect(startTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Начало выполнения задачи"), [this] { changeSelectedTaskStatus(TaskStatus::InProgress); }); });
    connect(submitTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Передача задачи на проверку"), [this] { changeSelectedTaskStatus(TaskStatus::OnReview); }); });
    connect(blockTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Блокировка задачи"), [this] { changeSelectedTaskStatus(TaskStatus::Blocked); }); });
    connect(acceptTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Приём результата задачи"), [this] { changeSelectedTaskStatus(TaskStatus::Completed); }); });
    connect(returnTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Возврат задачи на доработку"), [this] { changeSelectedTaskStatus(TaskStatus::InProgress); }); });
    connect(cancelTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Отмена задачи"), [this] { changeSelectedTaskStatus(TaskStatus::Cancelled); }); });
    connect(commentTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Добавление комментария"), [this] { addCommentToSelectedTask(); }); });
    connect(timeTaskButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Учёт времени"), [this] { recordTimeForSelectedTask(); }); });
    connect(addUserButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Создание пользователя"), [this] { addUser(); }); });
    connect(toggleUserButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Изменение состояния пользователя"), [this] { toggleSelectedUser(); }); });
    connect(changeUserRoleButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Изменение роли пользователя"), [this] { changeSelectedUserRole(); }); });
    connect(resetUserPasswordButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Сброс пароля пользователя"), [this] { resetSelectedUserPassword(); }); });
    connect(viewAuditLogButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Просмотр журнала действий"), [this] { viewAuditLog(); }); });
    connect(changePasswordButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Изменение собственного пароля"), [this] { changeOwnPassword(); }); });
    connect(logoutButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Выход из учётной записи"), [this] { logout(); }); });
    connect(tasksTable, &QTableWidget::itemDoubleClicked, this, [this]
    {
        runSafely(QStringLiteral("Просмотр задачи"), [this] { showSelectedTaskDetails(); });
    });
}

void MainWindow::refreshTasks()
{
    if (!tasksTable)
        return;

    if (tasksSummaryLabel)
    {
        if (currentSession.getRole() == Role::Specialist && currentSession.getSpecialistId())
        {
            const QDate today = QDate::currentDate();
            const QDate weekStart = today.addDays(1 - today.dayOfWeek());
            const QDate weekEnd = weekStart.addDays(6);
            const auto workload = agency.getWorkloadService().calculateWorkload(
                *currentSession.getSpecialistId(), fromQDate(weekStart), fromQDate(weekEnd), fromQDate(today));
            tasksSummaryLabel->setText(QStringLiteral(
                "Моя загрузка за текущую неделю: активных задач — %1, выполнено — %2, просрочено — %3. "
                "Планируемое время — %4 ч., фактическое — %5 ч., расчётная загрузка — %6 %%. "
                "План учитывает полную оценку задач, сроки которых пересекаются с выбранной неделей.")
                .arg(workload.activeTaskCount)
                .arg(workload.completedTaskCount)
                .arg(workload.overdueTaskCount)
                .arg(static_cast<double>(workload.estimatedMinutes) / 60.0, 0, 'f', 1)
                .arg(static_cast<double>(workload.recordedMinutes) / 60.0, 0, 'f', 1)
                .arg(workload.utilizationPercent, 0, 'f', 1));
            tasksSummaryLabel->show();
        }
        else
        {
            tasksSummaryLabel->clear();
            tasksSummaryLabel->hide();
        }
    }

    tasksTable->setSortingEnabled(false);
    tasksTable->setRowCount(0);
    for (const auto& task : agency.getTaskManager().getTasks())
    {
        if (currentSession.getRole() == Role::Specialist &&
            task.getAssignedSpecialistId() != currentSession.getSpecialistId())
            continue;

        const Project* project = agency.getProjectManager().findProjectById(task.getProjectId());
        const Specialist* specialist = task.getAssignedSpecialistId()
            ? agency.getSpecialistManager().findSpecialistById(*task.getAssignedSpecialistId()) : nullptr;
        const int row = tasksTable->rowCount();
        tasksTable->insertRow(row);
        tasksTable->setItem(row, 0, makeCell(QString::number(task.getId()), task.getId()));
        tasksTable->setItem(row, 1, makeCell(QString::fromUtf8(task.getTitle().data(), static_cast<qsizetype>(task.getTitle().size()))));
        tasksTable->setItem(row, 2, makeCell(project ? QString::fromUtf8(project->getName().data(), static_cast<qsizetype>(project->getName().size())) : QStringLiteral("—")));
        tasksTable->setItem(row, 3, makeCell(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("Не назначен")));
        tasksTable->setItem(row, 4, makeCell(toQDateValue(task.getDueDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        tasksTable->setItem(row, 5, makeCell(taskPriorityText(task.getPriority())));
        tasksTable->setItem(row, 6, makeCell(taskStatusText(task.getStatus())));
    }
    tasksTable->setSortingEnabled(true);
    refreshCalendar();
}

void MainWindow::refreshUsers()
{
    if (!currentSession.isValid() || currentSession.getRole() != Role::Admin)
        return;
    if (!usersTable)
        return;
    usersTable->setSortingEnabled(false);
    usersTable->setRowCount(0);
    for (const auto& user : agency.getUsers())
    {
        const Specialist* specialist = user.getSpecialistId()
            ? agency.getSpecialistManager().findSpecialistById(*user.getSpecialistId()) : nullptr;
        const int row = usersTable->rowCount();
        usersTable->insertRow(row);
        usersTable->setItem(row, 0, makeCell(QString::number(user.getId()), user.getId()));
        usersTable->setItem(row, 1, makeCell(QString::fromUtf8(user.getUsername().data(), static_cast<qsizetype>(user.getUsername().size()))));
        usersTable->setItem(row, 2, makeCell(roleText(user.getRole())));
        usersTable->setItem(row, 3, makeCell(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("—")));
        QString accountState = user.isActive() ? QStringLiteral("Активна") : QStringLiteral("Заблокирована");
        if (user.isActive() && user.getRole() == Role::Specialist && (!specialist || !specialist->isActive()))
            accountState = QStringLiteral("Профиль специалиста неактивен");
        usersTable->setItem(row, 4, makeCell(accountState));
    }
    usersTable->setSortingEnabled(true);
}

void MainWindow::createDeadlineNotifications()
{
    const QDate today = QDate::currentDate();
    const Date currentDate = fromQDate(today);
    bool hasNewNotifications = false;

    auto hasNotification = [this, &today](int userId, NotificationType type, int taskId)
    {
        for (const auto& notification : agency.getNotificationManager().getNotifications())
        {
            if (notification.getRecipientUserId() == userId &&
                notification.getType() == type && notification.getRelatedTaskId() == taskId &&
                toQDateValue(notification.getCreatedDate()) == today)
                return true;
        }
        return false;
    };

    auto addForManagers = [this, &hasNotification, &hasNewNotifications, &currentDate](NotificationType type,
                                                                                       const std::string& message,
                                                                                       int taskId)
    {
        for (const auto& user : agency.getUsers())
        {
            if (!user.isActive() || (user.getRole() != Role::Admin && user.getRole() != Role::Manager))
                continue;
            if (hasNotification(user.getId(), type, taskId))
                continue;
            agency.getNotificationManager().addNotification(user.getId(), type, message, currentDate, taskId);
            hasNewNotifications = true;
        }
    };

    for (const auto& task : agency.getTaskManager().getTasks())
    {
        if (!task.getAssignedSpecialistId() || task.getStatus() == TaskStatus::Completed ||
            task.getStatus() == TaskStatus::Cancelled)
            continue;

        NotificationType type{};
        std::string message;
        const QDate dueDate = toQDateValue(task.getDueDate());
        if (dueDate < today)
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
            continue;

        for (const auto& user : agency.getUsers())
        {
            if (user.isActive() && user.getSpecialistId() == task.getAssignedSpecialistId() &&
                !hasNotification(user.getId(), type, task.getId()))
            {
                agency.getNotificationManager().addNotification(user.getId(), type, message,
                                                                 currentDate, task.getId());
                hasNewNotifications = true;
            }
        }
        addForManagers(type, message, task.getId());
    }

    if (hasNewNotifications)
        persistData();
}

void MainWindow::refreshCalendar()
{
    if (!calendarTasksTable || !calendarWidget)
        return;

    const QDate selectedDate = calendarWidget->selectedDate();
    const bool specialistView = currentSession.getRole() == Role::Specialist;
    calendarTasksTable->setSortingEnabled(false);
    calendarTasksTable->setRowCount(0);

    auto addEvent = [this](const QString& type, const QString& event, const QString& name,
                           const QString& responsible, const QString& status)
    {
        const int row = calendarTasksTable->rowCount();
        calendarTasksTable->insertRow(row);
        calendarTasksTable->setItem(row, 0, makeCell(type));
        calendarTasksTable->setItem(row, 1, makeCell(event));
        calendarTasksTable->setItem(row, 2, makeCell(name));
        calendarTasksTable->setItem(row, 3, makeCell(responsible));
        calendarTasksTable->setItem(row, 4, makeCell(status));
    };

    for (const auto& task : agency.getTaskManager().getTasks())
    {
        if (toQDateValue(task.getDueDate()) != selectedDate)
            continue;
        if (specialistView && task.getAssignedSpecialistId() != currentSession.getSpecialistId())
            continue;

        const Project* project = agency.getProjectManager().findProjectById(task.getProjectId());
        const Specialist* specialist = task.getAssignedSpecialistId()
            ? agency.getSpecialistManager().findSpecialistById(*task.getAssignedSpecialistId()) : nullptr;
        addEvent(QStringLiteral("Задача"), QStringLiteral("Срок выполнения"),
            QString::fromUtf8(task.getTitle().data(), static_cast<qsizetype>(task.getTitle().size())),
            specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size()))
                       : QStringLiteral("Не назначен"), taskStatusText(task.getStatus()));
    }

    if (!specialistView)
    {
        for (const auto& project : agency.getProjectManager().getProjects())
        {
            const QString name = QString::fromUtf8(project.getName().data(), static_cast<qsizetype>(project.getName().size()));
            if (toQDateValue(project.getStartDate()) == selectedDate)
                addEvent(QStringLiteral("Проект"), QStringLiteral("Начало проекта"), name,
                         QStringLiteral("—"), projectStatusText(project.getStatus()));
            if (toQDateValue(project.getPlannedEndDate()) == selectedDate)
                addEvent(QStringLiteral("Проект"), QStringLiteral("Плановый срок завершения"), name,
                         QStringLiteral("—"), projectStatusText(project.getStatus()));
            if (project.getActualEndDate() && toQDateValue(*project.getActualEndDate()) == selectedDate)
                addEvent(QStringLiteral("Проект"), QStringLiteral("Фактическое завершение"), name,
                         QStringLiteral("—"), projectStatusText(project.getStatus()));
        }

        for (const auto& campaign : agency.getCampaignManager().getCampaigns())
        {
            const QString name = QString::fromUtf8(campaign.getName().data(), static_cast<qsizetype>(campaign.getName().size()));
            if (toQDateValue(campaign.getStartDate()) == selectedDate)
                addEvent(QStringLiteral("Кампания"), QStringLiteral("Начало кампании"), name,
                         QStringLiteral("—"), campaignStatusText(campaign.getStatus()));
            if (toQDateValue(campaign.getEndDate()) == selectedDate)
                addEvent(QStringLiteral("Кампания"), QStringLiteral("Завершение кампании"), name,
                         QStringLiteral("—"), campaignStatusText(campaign.getStatus()));
        }
    }

    calendarTasksTable->setSortingEnabled(true);
}

void MainWindow::refreshFinance()
{
    if (!financeTable || !financeSummaryLabel || !currentSession.isValid() ||
        !AuthorizationManager::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
        return;

    double allocatedTotal = 0.0;
    double spentTotal = 0.0;
    for (const auto& campaign : agency.getCampaignManager().getCampaigns())
    {
        allocatedTotal += campaign.getBudget().getAllocatedAmount();
        spentTotal += campaign.getBudget().getSpentAmount();
    }
    financeSummaryLabel->setText(QStringLiteral(
        "Выделенный бюджет: %1 BYN    Фактические расходы: %2 BYN    Остаток: %3 BYN")
        .arg(allocatedTotal, 0, 'f', 2)
        .arg(spentTotal, 0, 'f', 2)
        .arg(allocatedTotal - spentTotal, 0, 'f', 2));

    financeTable->setSortingEnabled(false);
    financeTable->setRowCount(0);
    for (const auto& expense : agency.getCampaignExpenseManager().getExpenses())
    {
        const AdvertisingCampaign* campaign = agency.getCampaignManager().findCampaignById(expense.getCampaignId());
        const User* author = agency.getUserManager().findUserById(expense.getCreatedByUserId());
        const int row = financeTable->rowCount();
        financeTable->insertRow(row);
        financeTable->setItem(row, 0, makeCell(QString::number(expense.getId()), expense.getId()));
        financeTable->setItem(row, 1, makeCell(toQDateValue(expense.getDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        financeTable->setItem(row, 2, makeCell(campaign ? QString::fromUtf8(campaign->getName().data(),
            static_cast<qsizetype>(campaign->getName().size())) : QStringLiteral("Неизвестная кампания")));
        financeTable->setItem(row, 3, makeCell(expenseCategoryText(expense.getCategory())));
        financeTable->setItem(row, 4, makeCell(QString::fromUtf8(expense.getDescription().data(),
            static_cast<qsizetype>(expense.getDescription().size()))));
        financeTable->setItem(row, 5, makeCell(QString::number(expense.getAmount(), 'f', 2)));
        financeTable->setItem(row, 6, makeCell(author ? QString::fromUtf8(author->getUsername().data(),
            static_cast<qsizetype>(author->getUsername().size())) : QStringLiteral("Неизвестный пользователь")));
    }
    financeTable->setSortingEnabled(true);
}

void MainWindow::refreshNotifications()
{
    if (!notificationsTable || !currentSession.isValid())
        return;

    createDeadlineNotifications();
    notificationsTable->setSortingEnabled(false);
    notificationsTable->setRowCount(0);
    int unreadCount = 0;
    for (const auto& notification : agency.getNotificationManager().getNotifications())
    {
        if (notification.getRecipientUserId() != currentSession.getUserId())
            continue;
        if (!notification.isRead())
            ++unreadCount;

        const int row = notificationsTable->rowCount();
        notificationsTable->insertRow(row);
        notificationsTable->setItem(row, 0, makeCell(QString::number(notification.getId()), notification.getId()));
        notificationsTable->setItem(row, 1, makeCell(toQDateValue(notification.getCreatedDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        notificationsTable->setItem(row, 2, makeCell(notificationTypeText(notification.getType())));
        notificationsTable->setItem(row, 3, makeCell(QString::fromUtf8(notification.getMessage().data(),
            static_cast<qsizetype>(notification.getMessage().size()))));
        notificationsTable->setItem(row, 4, makeCell(notification.isRead() ? QStringLiteral("Прочитано") : QStringLiteral("Новое")));
    }
    notificationsTable->setSortingEnabled(true);
    notificationsButton->setText(unreadCount > 0
        ? QStringLiteral("Уведомления (%1)").arg(unreadCount)
        : QStringLiteral("Уведомления"));
}

void MainWindow::refreshReports()
{
    if (!currentSession.isValid() || !AuthorizationManager::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
        return;
    if (!reportSummaryLabel || !workloadTable)
        return;

    const Date today = fromQDate(QDate::currentDate());
    const AgencyReport report = agency.getReportService().buildAgencyReport(today);
    reportSummaryLabel->setText(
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
    workloadTable->setSortingEnabled(false);
    workloadTable->setRowCount(0);
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
    {
        if (!specialist.isActive())
            continue;
        const SpecialistWorkload workload = agency.getWorkloadService().calculateWorkload(
            specialist.getId(), fromQDate(weekStart), fromQDate(weekEnd), today);
        const int row = workloadTable->rowCount();
        workloadTable->insertRow(row);
        workloadTable->setItem(row, 0, makeCell(QString::fromUtf8(specialist.getName().data(),
            static_cast<qsizetype>(specialist.getName().size()))));
        workloadTable->setItem(row, 1, makeCell(QString::number(workload.activeTaskCount)));
        workloadTable->setItem(row, 2, makeCell(QString::number(workload.completedTaskCount)));
        workloadTable->setItem(row, 3, makeCell(QString::number(workload.overdueTaskCount)));
        workloadTable->setItem(row, 4, makeCell(QString::number(workload.estimatedMinutes / 60.0, 'f', 1)));
        workloadTable->setItem(row, 5, makeCell(QString::number(workload.recordedMinutes / 60.0, 'f', 1)));
        workloadTable->setItem(row, 6, makeCell(QString::number(workload.utilizationPercent, 'f', 1)));
    }
    workloadTable->setSortingEnabled(true);
}

void MainWindow::markSelectedNotificationRead()
{
    const int notificationId = selectedId(notificationsTable);
    if (notificationId <= 0)
        return;
    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (!actor)
        throw std::runtime_error("Current user account was not found");
    agency.getNotificationManager().markAsRead(notificationId, *actor);
    agency.recordAudit(currentSession.getUserId(), "READ", "NOTIFICATION", notificationId,
                       "Notification marked as read");
    persistData();
    refreshNotifications();
}

void MainWindow::exportReport()
{
    requireCurrentPermission(Permission::ViewAgencyReports);
    const QString fileName = QFileDialog::getSaveFileName(
        this, QStringLiteral("Экспорт отчёта"), QStringLiteral("agency-report.csv"),
        QStringLiteral("CSV-файлы (*.csv)"));
    if (fileName.isEmpty())
        return;

    const Date today = fromQDate(QDate::currentDate());
    const AgencyReport report = agency.getReportService().buildAgencyReport(today);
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
    rows.push_back({});
    rows.push_back({"Специалист", "Активные задачи", "Выполненные", "Просроченные", "Планируемое время, мин.", "Фактическое время, мин.", "Загрузка, %"});
    const QDate todayDate = QDate::currentDate();
    const QDate weekStart = todayDate.addDays(1 - todayDate.dayOfWeek());
    const QDate weekEnd = weekStart.addDays(6);
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
    {
        if (!specialist.isActive())
            continue;
        const auto workload = agency.getWorkloadService().calculateWorkload(
            specialist.getId(), fromQDate(weekStart), fromQDate(weekEnd), today);
        rows.push_back({std::string(specialist.getName()), std::to_string(workload.activeTaskCount),
            std::to_string(workload.completedTaskCount), std::to_string(workload.overdueTaskCount),
            std::to_string(workload.estimatedMinutes), std::to_string(workload.recordedMinutes),
            std::to_string(workload.utilizationPercent)});
    }

    CsvExporter::write(pathFromQString(fileName), rows);
    agency.recordAudit(currentSession.getUserId(), "EXPORT", "REPORT", 0, "Agency report exported to CSV");
    QMessageBox::information(this, QStringLiteral("Экспорт завершён"),
                             QStringLiteral("Отчёт сохранён в выбранный файл."));
}

void MainWindow::addClientInteraction()
{
    requireCurrentPermission(Permission::ManageClients);
    const int clientId = selectedId(ui->clientsTable);
    const Client* client = agency.getClientManager().findClientById(clientId);
    if (!client)
    {
        QMessageBox::information(this, QStringLiteral("История контактов"),
                                 QStringLiteral("Сначала выберите клиента в таблице."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("История взаимодействия с клиентом"));
    dialog.setMinimumWidth(540);
    auto* layout = new QVBoxLayout(&dialog);
    auto* history = new QTextEdit(&dialog);
    history->setReadOnly(true);
    QString historyText;
    const auto interactions = agency.getClientInteractionManager().findByClient(clientId);
    for (const ClientInteraction* interaction : interactions)
    {
        const User* author = agency.getUserManager().findUserById(interaction->getUserId());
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

    auto* form = new QFormLayout;
    auto* typeCombo = new QComboBox(&dialog);
    typeCombo->addItem(QStringLiteral("Звонок"), static_cast<int>(InteractionType::PhoneCall));
    typeCombo->addItem(QStringLiteral("Встреча"), static_cast<int>(InteractionType::Meeting));
    typeCombo->addItem(QStringLiteral("Электронное письмо"), static_cast<int>(InteractionType::Email));
    typeCombo->addItem(QStringLiteral("Переговоры"), static_cast<int>(InteractionType::Negotiation));
    typeCombo->addItem(QStringLiteral("Примечание"), static_cast<int>(InteractionType::Note));
    auto* description = new QTextEdit(&dialog);
    description->setMaximumHeight(70);
    auto* interactionDate = new QDateEdit(QDate::currentDate(), &dialog);
    interactionDate->setCalendarPopup(true);
    auto* hasNextContact = new QCheckBox(QStringLiteral("Назначить следующий контакт"), &dialog);
    auto* nextContactDate = new QDateEdit(QDate::currentDate().addDays(7), &dialog);
    nextContactDate->setCalendarPopup(true);
    nextContactDate->setEnabled(false);
    connect(hasNextContact, &QCheckBox::toggled, nextContactDate, &QDateEdit::setEnabled);
    form->addRow(QStringLiteral("Тип взаимодействия:"), typeCombo);
    form->addRow(QStringLiteral("Дата:"), interactionDate);
    form->addRow(QStringLiteral("Описание:"), description);
    form->addRow(hasNextContact);
    form->addRow(QStringLiteral("Следующий контакт:"), nextContactDate);
    layout->addLayout(form);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Close, &dialog);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const QString descriptionText = description->toPlainText().trimmed();
    if (descriptionText.isEmpty())
        throw std::runtime_error("Interaction description cannot be empty");
    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (!actor)
        throw std::runtime_error("Current user account was not found");
    const std::optional<Date> nextDate = hasNextContact->isChecked()
        ? std::optional<Date>(fromQDate(nextContactDate->date())) : std::nullopt;
    const int interactionId = agency.getClientInteractionManager().addInteraction(
        clientId, *actor, static_cast<InteractionType>(typeCombo->currentData().toInt()),
        fromQDate(interactionDate->date()), descriptionText.toUtf8().toStdString(), nextDate);
    agency.recordAudit(currentSession.getUserId(), "CREATE", "CLIENT_INTERACTION", interactionId,
                       descriptionText.toUtf8().toStdString());
    persistData();
    QMessageBox::information(this, QStringLiteral("История контактов"),
                             QStringLiteral("Запись о взаимодействии добавлена."));
}

void MainWindow::addTask()
{
    requireCurrentPermission(Permission::ManageTasks);
    const auto& projects = agency.getProjectManager().getProjects();
    if (projects.empty())
    {
        QMessageBox::information(this, QStringLiteral("Создание задачи"),
                                 QStringLiteral("Сначала необходимо создать проект."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Новая задача"));
    dialog.setMinimumWidth(470);
    auto* form = new QFormLayout(&dialog);
    auto* projectCombo = new QComboBox(&dialog);
    for (const auto& project : projects)
        projectCombo->addItem(QString::fromUtf8(project.getName().data(), static_cast<qsizetype>(project.getName().size())), project.getId());
    auto* serviceCombo = new QComboBox(&dialog);
    serviceCombo->addItem(QStringLiteral("Без привязки к услуге"), -1);
    auto fillServices = [this, serviceCombo, projectCombo]
    {
        serviceCombo->clear();
        serviceCombo->addItem(QStringLiteral("Без привязки к услуге"), -1);
        const Project* project = agency.getProjectManager().findProjectById(projectCombo->currentData().toInt());
        if (!project) return;
        for (const auto& service : project->getServices())
            serviceCombo->addItem(QString::fromUtf8(service->getName().data(), static_cast<qsizetype>(service->getName().size())), service->getId());
    };
    connect(projectCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog, [fillServices](int) { fillServices(); });
    fillServices();

    auto* titleEdit = new QLineEdit(&dialog);
    auto* descriptionEdit = new QTextEdit(&dialog);
    descriptionEdit->setMaximumHeight(90);
    auto* priorityCombo = new QComboBox(&dialog);
    priorityCombo->addItem(QStringLiteral("Низкий"), static_cast<int>(TaskPriority::Low));
    priorityCombo->addItem(QStringLiteral("Обычный"), static_cast<int>(TaskPriority::Normal));
    priorityCombo->addItem(QStringLiteral("Высокий"), static_cast<int>(TaskPriority::High));
    priorityCombo->addItem(QStringLiteral("Срочный"), static_cast<int>(TaskPriority::Urgent));
    auto* startDate = new QDateEdit(QDate::currentDate(), &dialog);
    auto* dueDate = new QDateEdit(QDate::currentDate().addDays(7), &dialog);
    startDate->setCalendarPopup(true);
    dueDate->setCalendarPopup(true);
    auto* estimate = new QSpinBox(&dialog);
    estimate->setRange(15, 100000);
    estimate->setSingleStep(30);
    estimate->setValue(480);
    auto* assigneeCombo = new QComboBox(&dialog);
    assigneeCombo->addItem(QStringLiteral("Не назначен"), -1);
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
    {
        if (specialist.isActive() && hasActiveSpecialistAccount(agency, specialist.getId()))
            assigneeCombo->addItem(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    }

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
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const int projectId = projectCombo->currentData().toInt();
    const int serviceValue = serviceCombo->currentData().toInt();
    const std::optional<int> serviceId = serviceValue > 0 ? std::optional<int>(serviceValue) : std::nullopt;
    const std::string titleValue = titleEdit->text().trimmed().toUtf8().toStdString();
    const std::string descriptionValue = descriptionEdit->toPlainText().toUtf8().toStdString();
    const auto priority = static_cast<TaskPriority>(priorityCombo->currentData().toInt());
    const Date start = fromQDate(startDate->date());
    const Date due = fromQDate(dueDate->date());
    const int estimatedMinutes = estimate->value();
    const int assigneeId = assigneeCombo->currentData().toInt();
    int taskId = 0;
    if (!runSafely(QStringLiteral("Сохранение задачи"), [this, &taskId, projectId, serviceId, &titleValue,
          &descriptionValue, priority, start, due, estimatedMinutes]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        taskId = agency.getTaskManager().addTask(projectId, serviceId, titleValue, descriptionValue,
                                                 *actor, priority, start, due, estimatedMinutes);
        agency.recordAudit(currentSession.getUserId(), "CREATE", "TASK", taskId, titleValue);
    }))
        return;

    if (assigneeId > 0)
    {
        if (runSafely(QStringLiteral("Назначение исполнителя"), [this, taskId, assigneeId]
        {
            const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
            if (!actor)
                throw std::runtime_error("Current user account was not found");
            agency.getTaskManager().assignSpecialist(taskId, assigneeId, *actor);
            agency.recordAudit(currentSession.getUserId(), "ASSIGN", "TASK", taskId,
                               std::format("specialistId={}", assigneeId));
            for (const auto& user : agency.getUsers())
            {
                if (user.isActive() && user.getSpecialistId() == assigneeId)
                {
                    agency.getNotificationManager().addNotification(user.getId(), NotificationType::TaskAssigned,
                        "Вам назначена новая задача", fromQDate(QDate::currentDate()), taskId);
                    break;
                }
            }
        }))
            agency.logWarning("The task was created but its assignee could not be set");
    }
    persistData();
    refreshTasks();
}

void MainWindow::editSelectedTask()
{
    requireCurrentPermission(Permission::ManageTasks);
    const int taskId = selectedId(tasksTable);
    const Task* existing = agency.getTaskManager().findTaskById(taskId);
    if (!existing)
        return;
    if (existing->getStatus() == TaskStatus::Completed || existing->getStatus() == TaskStatus::Cancelled)
    {
        QMessageBox::information(this, QStringLiteral("Изменение задачи"),
                                 QStringLiteral("Завершённую или отменённую задачу нельзя редактировать."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Изменение задачи"));
    dialog.setMinimumWidth(470);
    auto* form = new QFormLayout(&dialog);
    auto* titleEdit = new QLineEdit(QString::fromUtf8(existing->getTitle().data(),
        static_cast<qsizetype>(existing->getTitle().size())), &dialog);
    auto* descriptionEdit = new QTextEdit(&dialog);
    descriptionEdit->setPlainText(QString::fromUtf8(existing->getDescription().data(),
        static_cast<qsizetype>(existing->getDescription().size())));
    descriptionEdit->setMaximumHeight(90);
    auto* priorityCombo = new QComboBox(&dialog);
    priorityCombo->addItem(QStringLiteral("Низкий"), static_cast<int>(TaskPriority::Low));
    priorityCombo->addItem(QStringLiteral("Обычный"), static_cast<int>(TaskPriority::Normal));
    priorityCombo->addItem(QStringLiteral("Высокий"), static_cast<int>(TaskPriority::High));
    priorityCombo->addItem(QStringLiteral("Срочный"), static_cast<int>(TaskPriority::Urgent));
    priorityCombo->setCurrentIndex(priorityCombo->findData(static_cast<int>(existing->getPriority())));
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
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const std::string title = titleEdit->text().trimmed().toUtf8().toStdString();
    const std::string description = descriptionEdit->toPlainText().toUtf8().toStdString();
    const TaskPriority priority = static_cast<TaskPriority>(priorityCombo->currentData().toInt());
    const Date start = fromQDate(startDate->date());
    const Date due = fromQDate(dueDate->date());
    const int estimatedMinutes = estimate->value();

    if (!runSafely(QStringLiteral("Сохранение изменений задачи"), [this, taskId, &title, &description,
        priority, start, due, estimatedMinutes]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        agency.getTaskManager().updateTask(taskId, title, description, priority, start, due,
                                           estimatedMinutes, *actor);
        agency.recordAudit(currentSession.getUserId(), "UPDATE", "TASK", taskId, title);
        persistData();
    }))
        return;

    refreshTasks();
    refreshCalendar();
    refreshReports();
}

void MainWindow::showSelectedTaskDetails()
{
    const int taskId = selectedId(tasksTable);
    const Task* task = agency.getTaskManager().findTaskById(taskId);
    if (!task)
        return;

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Информация о задаче №%1").arg(taskId));
    dialog.resize(620, 520);
    auto* layout = new QVBoxLayout(&dialog);

    const Project* project = agency.getProjectManager().findProjectById(task->getProjectId());
    const Specialist* specialist = task->getAssignedSpecialistId()
        ? agency.getSpecialistManager().findSpecialistById(*task->getAssignedSpecialistId()) : nullptr;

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
        .arg(static_cast<double>(agency.getTimeEntryManager().getTaskRecordedMinutes(taskId)) / 60.0, 0, 'f', 1)
        .arg(QString::fromUtf8(task->getDescription().data(), static_cast<qsizetype>(task->getDescription().size()))));
    layout->addWidget(details);

    auto* history = new QTextEdit(&dialog);
    history->setReadOnly(true);
    QString historyText;
    for (const auto& comment : agency.getTaskCommentManager().getComments())
    {
        if (comment.getTaskId() != taskId)
            continue;
        const User* author = agency.getUserManager().findUserById(comment.getAuthorUserId());
        historyText += QStringLiteral("[%1] %2: %3\n")
            .arg(toQDateValue(comment.getCreatedDate()).toString(QStringLiteral("dd.MM.yyyy")))
            .arg(author ? QString::fromUtf8(author->getUsername().data(), static_cast<qsizetype>(author->getUsername().size()))
                        : QStringLiteral("Неизвестный пользователь"))
            .arg(QString::fromUtf8(comment.getText().data(), static_cast<qsizetype>(comment.getText().size())));
    }
    for (const auto& entry : agency.getTimeEntryManager().getEntries())
    {
        if (entry.getTaskId() != taskId)
            continue;
        const Specialist* author = agency.getSpecialistManager().findSpecialistById(entry.getSpecialistId());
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
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    dialog.exec();
}

void MainWindow::assignSelectedTask()
{
    requireCurrentPermission(Permission::ManageTasks);
    const int taskId = selectedId(tasksTable);
    if (taskId <= 0)
        return;
    QStringList specialistNames;
    std::vector<int> specialistIds;
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
    {
        if (!specialist.isActive() || !hasActiveSpecialistAccount(agency, specialist.getId())) continue;
        specialistNames.append(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())));
        specialistIds.push_back(specialist.getId());
    }
    if (specialistNames.isEmpty())
    {
        QMessageBox::information(this, QStringLiteral("Назначение задачи"),
            QStringLiteral("Нет активных специалистов с действующими учётными записями. Сначала создайте учётную запись специалиста."));
        return;
    }
    bool accepted = false;
    const QString selected = QInputDialog::getItem(this, QStringLiteral("Исполнитель"),
        QStringLiteral("Выберите специалиста:"), specialistNames, 0, false, &accepted);
    if (!accepted) return;
    const int index = specialistNames.indexOf(selected);
    if (index < 0) return;

    if (!runSafely(QStringLiteral("Назначение задачи"), [this, taskId, specialistId = specialistIds[static_cast<std::size_t>(index)]]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        agency.getTaskManager().assignSpecialist(taskId, specialistId, *actor);
        agency.recordAudit(currentSession.getUserId(), "ASSIGN", "TASK", taskId,
                           std::format("specialistId={}", specialistId));
        for (const auto& user : agency.getUsers())
        {
            if (user.isActive() && user.getSpecialistId() == specialistId)
            {
                agency.getNotificationManager().addNotification(user.getId(), NotificationType::TaskAssigned,
                    "Вам назначена новая задача", fromQDate(QDate::currentDate()), taskId);
                break;
            }
        }
        persistData();
    }))
        return;
    refreshTasks();
}

void MainWindow::changeSelectedTaskStatus(TaskStatus status)
{
    const int taskId = selectedId(tasksTable);
    if (taskId <= 0)
        return;
    const Task* task = agency.getTaskManager().findTaskById(taskId);
    if (!task) return;
    const TaskStatus previousStatus = task->getStatus();
    if (!runSafely(QStringLiteral("Изменение состояния задачи"), [this, taskId, status, previousStatus]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        agency.getTaskManager().changeStatus(taskId, status, *actor);
        agency.recordAudit(currentSession.getUserId(), "STATUS", "TASK", taskId,
                           std::format("status={}", static_cast<int>(status)));
        const Task* updated = agency.getTaskManager().findTaskById(taskId);
        if (!updated) return;
        if (updated->getAssignedSpecialistId())
        {
            for (const auto& user : agency.getUsers())
            {
                if (user.getSpecialistId() == updated->getAssignedSpecialistId() && user.isActive())
                {
                    const NotificationType notificationType =
                        status == TaskStatus::InProgress && previousStatus == TaskStatus::OnReview
                            ? NotificationType::TaskReturned : NotificationType::TaskUpdated;
                    const std::string notificationMessage =
                        status == TaskStatus::Completed ? "Результат задачи принят" :
                        status == TaskStatus::InProgress && previousStatus == TaskStatus::OnReview
                            ? "Задача возвращена на доработку" : "Статус вашей задачи изменён";
                    agency.getNotificationManager().addNotification(user.getId(), notificationType,
                        notificationMessage, fromQDate(QDate::currentDate()), taskId);
                    break;
                }
            }
        }
        if (status == TaskStatus::OnReview)
        {
            for (const auto& user : agency.getUsers())
            {
                if (user.isActive() && (user.getRole() == Role::Admin || user.getRole() == Role::Manager))
                    agency.getNotificationManager().addNotification(user.getId(), NotificationType::TaskSubmitted,
                        "Задача передана на проверку", fromQDate(QDate::currentDate()), taskId);
            }
        }
        persistData();
    }))
        return;
    refreshTasks();
}

void MainWindow::addCommentToSelectedTask()
{
    const int taskId = selectedId(tasksTable);
    if (taskId <= 0) return;
    bool accepted = false;
    const QString text = QInputDialog::getMultiLineText(this, QStringLiteral("Комментарий"),
        QStringLiteral("Введите комментарий к задаче:"), {}, &accepted);
    if (!accepted || text.trimmed().isEmpty()) return;
    if (!runSafely(QStringLiteral("Добавление комментария"), [this, taskId, text]
    {
        const User* author = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!author)
            throw std::runtime_error("Current user account was not found");
        agency.getTaskCommentManager().addComment(taskId, *author, fromQDate(QDate::currentDate()),
                                                  text.toUtf8().toStdString());
        agency.recordAudit(currentSession.getUserId(), "COMMENT", "TASK", taskId, "Task comment added");
        persistData();
    }))
        return;
}

void MainWindow::recordTimeForSelectedTask()
{
    const int taskId = selectedId(tasksTable);
    if (taskId <= 0) return;
    bool accepted = false;
    const int minutes = QInputDialog::getInt(this, QStringLiteral("Учёт времени"),
        QStringLiteral("Сколько минут было затрачено?"), 60, 1, 1440, 15, &accepted);
    if (!accepted) return;
    const QString description = QInputDialog::getText(this, QStringLiteral("Учёт времени"),
        QStringLiteral("Кратко опишите выполненную работу:"), QLineEdit::Normal, {}, &accepted);
    if (!accepted) return;
    if (!runSafely(QStringLiteral("Запись рабочего времени"), [this, taskId, minutes, description]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        agency.getTimeEntryManager().addEntry(taskId, *actor, fromQDate(QDate::currentDate()),
                                              minutes, description.toUtf8().toStdString());
        agency.recordAudit(currentSession.getUserId(), "TIME", "TASK", taskId,
                           std::format("minutes={}", minutes));
        persistData();
    }))
        return;
}

void MainWindow::addUser()
{
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Новая учётная запись"));
    dialog.setMinimumWidth(420);
    auto* form = new QFormLayout(&dialog);
    auto* usernameEdit = new QLineEdit(&dialog);
    auto* passwordEdit = new QLineEdit(&dialog);
    passwordEdit->setEchoMode(QLineEdit::Password);
    auto* roleCombo = new QComboBox(&dialog);
    roleCombo->addItem(QStringLiteral("Администратор"), static_cast<int>(Role::Admin));
    roleCombo->addItem(QStringLiteral("Менеджер"), static_cast<int>(Role::Manager));
    roleCombo->addItem(QStringLiteral("Специалист"), static_cast<int>(Role::Specialist));
    auto* specialistCombo = new QComboBox(&dialog);
    specialistCombo->addItem(QStringLiteral("Выберите специалиста"), -1);
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
        if (specialist.isActive())
            specialistCombo->addItem(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    specialistCombo->setEnabled(false);
    connect(roleCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog, [roleCombo, specialistCombo](int)
    {
        specialistCombo->setEnabled(roleCombo->currentData().toInt() == static_cast<int>(Role::Specialist));
    });
    form->addRow(QStringLiteral("Логин:"), usernameEdit);
    form->addRow(QStringLiteral("Пароль:"), passwordEdit);
    form->addRow(QStringLiteral("Роль:"), roleCombo);
    form->addRow(QStringLiteral("Профиль специалиста:"), specialistCombo);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) return;

    const auto role = static_cast<Role>(roleCombo->currentData().toInt());
    const int specialistValue = specialistCombo->currentData().toInt();
    const std::optional<int> specialistId = role == Role::Specialist && specialistValue > 0
        ? std::optional<int>(specialistValue) : std::nullopt;
    const std::string username = usernameEdit->text().trimmed().toUtf8().toStdString();
    const std::string password = passwordEdit->text().toUtf8().toStdString();
    int userId = 0;
    if (!runSafely(QStringLiteral("Создание пользователя"), [this, &userId, &username, &password, role, specialistId]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        userId = agency.getUserManager().createUser(username, password, role, *actor, specialistId);
        agency.recordAudit(currentSession.getUserId(), "CREATE", "USER", userId,
                           std::format("role={}", roleToString(role)));
        persistData();
    }))
        return;
    refreshUsers();
}

void MainWindow::toggleSelectedUser()
{
    const int userId = selectedId(usersTable);
    if (userId <= 0) return;
    const User* user = agency.getUserManager().findUserById(userId);
    if (!user) return;
    const bool newActive = !user->isActive();
    if (!runSafely(QStringLiteral("Изменение состояния пользователя"), [this, userId, newActive]
    {
        const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
        if (!actor)
            throw std::runtime_error("Current user account was not found");
        agency.getUserManager().setActive(userId, newActive, *actor);
        agency.recordAudit(currentSession.getUserId(), newActive ? "UNBLOCK" : "BLOCK", "USER", userId, {});
        persistData();
    }))
        return;
    refreshUsers();
}

void MainWindow::changeSelectedUserRole()
{
    const int userId = selectedId(usersTable);
    const User* existing = agency.getUserManager().findUserById(userId);
    if (!existing)
        return;
    if (userId == currentSession.getUserId())
    {
        QMessageBox::information(this, QStringLiteral("Изменение роли"),
                                 QStringLiteral("Нельзя изменить роль текущей учётной записи."));
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Изменение роли пользователя"));
    auto* form = new QFormLayout(&dialog);
    auto* roleCombo = new QComboBox(&dialog);
    roleCombo->addItem(QStringLiteral("Администратор"), static_cast<int>(Role::Admin));
    roleCombo->addItem(QStringLiteral("Менеджер"), static_cast<int>(Role::Manager));
    roleCombo->addItem(QStringLiteral("Специалист"), static_cast<int>(Role::Specialist));
    roleCombo->setCurrentIndex(roleCombo->findData(static_cast<int>(existing->getRole())));
    auto* specialistCombo = new QComboBox(&dialog);
    specialistCombo->addItem(QStringLiteral("Выберите специалиста"), -1);
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
    {
        if (specialist.isActive())
            specialistCombo->addItem(QString::fromUtf8(specialist.getName().data(),
                static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    }
    if (existing->getSpecialistId())
        specialistCombo->setCurrentIndex(specialistCombo->findData(*existing->getSpecialistId()));
    specialistCombo->setEnabled(existing->getRole() == Role::Specialist);
    connect(roleCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
            [roleCombo, specialistCombo](int)
    {
        specialistCombo->setEnabled(roleCombo->currentData().toInt() == static_cast<int>(Role::Specialist));
    });
    form->addRow(QStringLiteral("Новая роль:"), roleCombo);
    form->addRow(QStringLiteral("Профиль специалиста:"), specialistCombo);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const Role role = static_cast<Role>(roleCombo->currentData().toInt());
    const int specialistValue = specialistCombo->currentData().toInt();
    const std::optional<int> specialistId = role == Role::Specialist && specialistValue > 0
        ? std::optional<int>(specialistValue) : std::nullopt;
    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (!actor)
        throw std::runtime_error("Current user account was not found");
    agency.getUserManager().setRole(userId, role, *actor, specialistId);
    agency.recordAudit(currentSession.getUserId(), "ROLE", "USER", userId, roleToString(role));
    persistData();
    refreshUsers();
}

void MainWindow::viewAuditLog()
{
    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (!actor)
        throw std::runtime_error("Current user account was not found");
    AuthorizationManager::requirePermission(*actor, Permission::ViewAuditLog);

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Журнал действий пользователей"));
    dialog.resize(760, 520);
    auto* layout = new QVBoxLayout(&dialog);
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
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    dialog.exec();
}

void MainWindow::changeOwnPassword()
{
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Смена пароля"));
    dialog.setMinimumWidth(390);
    auto* form = new QFormLayout(&dialog);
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
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (newPassword->text() != confirmPassword->text())
        throw std::runtime_error("The new passwords do not match");

    const std::string currentPassword = oldPassword->text().toUtf8().toStdString();
    const UserSession verifiedSession = agency.getAuthManager().authenticate(currentSession.getUsername(), currentPassword);
    if (!verifiedSession.isValid() || verifiedSession.getUserId() != currentSession.getUserId())
        throw std::runtime_error("The current password is incorrect");

    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (!actor)
        throw std::runtime_error("Current user account was not found");
    agency.getUserManager().changePassword(currentSession.getUserId(),
        newPassword->text().toUtf8().toStdString(), *actor);
    agency.recordAudit(currentSession.getUserId(), "PASSWORD", "USER", currentSession.getUserId(),
                       "User changed their own password");
    persistData();
    QMessageBox::information(this, QStringLiteral("Смена пароля"),
                             QStringLiteral("Пароль успешно изменён."));
}

void MainWindow::logout()
{
    const auto answer = QMessageBox::question(this, QStringLiteral("Выход из системы"),
        QStringLiteral("Завершить текущий сеанс?"), QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    if (!saveData())
        return;
    agency.recordAudit(currentSession.getUserId(), "LOGOUT", "USER", currentSession.getUserId(),
                       "User session ended");
    if (!runSafely(QStringLiteral("Сохранение журнала выхода"), [this] { persistData(); }))
        return;
    currentSession.clear();
    if (!initializeUsersAndAuthenticate())
    {
        close();
        return;
    }

    setDataActionsEnabled(dataLoaded);
    configureRoleAccess();
    refreshAll();
}

void MainWindow::resetSelectedUserPassword()
{
    const int userId = selectedId(usersTable);
    if (userId <= 0 || !agency.getUserManager().findUserById(userId))
        return;

    bool accepted = false;
    const QString password = QInputDialog::getText(this, QStringLiteral("Сброс пароля"),
        QStringLiteral("Введите новый пароль (не менее 10 символов):"), QLineEdit::Password, {}, &accepted);
    if (!accepted)
        return;

    const User* actor = agency.getUserManager().findUserById(currentSession.getUserId());
    if (!actor)
        throw std::runtime_error("Current user account was not found");
    agency.getUserManager().changePassword(userId, password.toUtf8().toStdString(), *actor);
    agency.recordAudit(currentSession.getUserId(), "PASSWORD", "USER", userId, "Administrator reset the password");
    persistData();
    QMessageBox::information(this, QStringLiteral("Сброс пароля"),
                             QStringLiteral("Пароль пользователя успешно изменён."));
}

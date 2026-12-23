#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementSubcontrollers.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"

#include "../headers/authorizationUtils.h"
#include "../exceptions/authenticationException.h"
#include "../exceptions/authorizationException.h"

#include <QAbstractItemView>
#include <QCalendarWidget>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFont>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QObject>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <utility>

using namespace MainWindowUtils;
using namespace MainWindowManagementHelpers;

namespace
{
// Настраивает кнопки диалогового окна с учётом ограничений гостевого режима.
template <typename GuestAction>
void setupDialogButtonsWithGuestAccess(QDialog& dialog, QDialogButtonBox& buttons,
                                       QVBoxLayout& layout, GuestAction&& onGuestSelected)
{
    auto* guestButton = new QPushButton(QStringLiteral("Продолжить как гость"), &dialog);
    buttons.addButton(guestButton, QDialogButtonBox::ActionRole);
    layout.addWidget(&buttons);

    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    QObject::connect(guestButton, &QPushButton::clicked, &dialog,
                     [&dialog, action = std::forward<GuestAction>(onGuestSelected)]() mutable
    {
        action();
        dialog.accept();
    });
}
} // namespace

// Связывает главное окно, систему данных и контроллеры дополнительных страниц интерфейса.
MainWindowManagementController::MainWindowManagementController(MainWindow& windowTemp)
    : window(windowTemp), agency(window.agency), ui(window.ui),
      currentSession(window.currentSession), dataLoaded(window.dataLoaded)
{
    taskController = std::make_unique<MainWindowTasksController>(*this);
    userController = std::make_unique<MainWindowUsersController>(*this);
    projectIntelligenceController = std::make_unique<MainWindowProjectIntelligenceController>(*this);
}

MainWindowManagementController::~MainWindowManagementController() = default;

// Подготавливает учётные записи и выполняет вход пользователя в систему.
bool MainWindowManagementController::initializeUsersAndAuthenticate()
{
    guestMode = false;
    const auto enterGuestMode = [this]
    {
        currentSession.clear();
        guestMode = true;
    };

    while (agency.getData().users.empty())
    {
        QDialog dialog(&window);
        dialog.setWindowTitle(QStringLiteral("Первоначальная настройка"));
        dialog.setMinimumWidth(390);
        auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();
        auto* description = new QLabel(
            QStringLiteral("В системе пока нет учётных записей. Создайте первоначальную учётную запись администратора для управления системой или продолжите работу в гостевом режиме."),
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
        setupDialogButtonsWithGuestAccess(dialog, *buttons, *layout, enterGuestMode);

        if (dialog.exec() != QDialog::Accepted)
            return false;
        if (guestMode)
            return true;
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
        setupDialogButtonsWithGuestAccess(dialog, *buttons, *layout, enterGuestMode);

        if (dialog.exec() != QDialog::Accepted)
            return false;
        if (guestMode)
            return true;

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

// Создаёт и настраивает дополнительные страницы приложения.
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


    const QFont titleFont = initializeTasksPage();
    initializeUsersPage(titleFont);
    initializeCalendarPage(titleFont);
    initializeFinancePage(titleFont);
    initializeReportsPage(titleFont);
    initializeProjectIntelligencePage(titleFont);
    initializeNotificationsPage(titleFont);
    applyManagementPageStyle();
    initializeAccountControls();
    initializeGuestPage();

    if (!guestMode)
        refreshManagementPages();
}

// Подготавливает страницу гостевого режима с ограниченным доступом к функциям.
void MainWindowManagementController::initializeGuestPage()
{
    guestPage = new QWidget(&window);
    guestPage->setObjectName(QStringLiteral("guestPage"));
    guestPage->setStyleSheet(QStringLiteral(R"(
        QWidget#guestPage { background-color: #4d1b7b; border: 1px solid #673888; border-radius: 12px; }
        QLabel { color: #FFFFFF; background: transparent; }
        QLabel#guestNotice { background-color: #673888; border: 1px solid #8050A0;
                            border-radius: 8px; padding: 10px; }
        QTableWidget { background-color: #41467e; color: #FFFFFF; gridline-color: #8050A0;
                       border: 1px solid #8050A0; border-radius: 8px; }
        QTableWidget::item { padding: 8px 10px; }
        QHeaderView::section { background-color: #673888; color: #FFFFFF;
                               border: 1px solid #8050A0; padding: 7px; font-weight: 600; }
    )"));

    auto* pageLayout = new QVBoxLayout(guestPage);
    pageLayout->setContentsMargins(22, 22, 22, 22);
    pageLayout->setSpacing(14);

    auto* title = new QLabel(QStringLiteral("Информация о рекламном агентстве"), guestPage);
    QFont titleFont = title->font();
    titleFont.setPointSize(17);
    titleFont.setBold(true);
    title->setFont(titleFont);
    pageLayout->addWidget(title);

    auto* introduction = new QLabel(
        QStringLiteral("Система предназначена для организации работы рекламного агентства: "
                       "управления клиентами, рекламными кампаниями, проектами, услугами и задачами. "
                       "В гостевом режиме доступна только общая информация и перечень поддерживаемых видов услуг."),
        guestPage);
    introduction->setWordWrap(true);
    pageLayout->addWidget(introduction);

    auto* servicesTitle = new QLabel(QStringLiteral("Виды рекламных услуг, доступные в системе"), guestPage);
    QFont sectionFont = servicesTitle->font();
    sectionFont.setPointSize(12);
    sectionFont.setBold(true);
    servicesTitle->setFont(sectionFont);
    pageLayout->addWidget(servicesTitle);

    auto* servicesTable = new QTableWidget(3, 3, guestPage);
    servicesTable->setObjectName(QStringLiteral("guestServicesTable"));
    servicesTable->setHorizontalHeaderLabels({QStringLiteral("Вид услуги"),
                                               QStringLiteral("Описание"),
                                               QStringLiteral("Формирование стоимости")});
    servicesTable->verticalHeader()->setVisible(false);
    servicesTable->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    servicesTable->verticalHeader()->setDefaultSectionSize(90);
    servicesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    servicesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    servicesTable->setSelectionMode(QAbstractItemView::NoSelection);
    servicesTable->setFocusPolicy(Qt::NoFocus);
    servicesTable->setAlternatingRowColors(true);
    servicesTable->setWordWrap(true);
    servicesTable->setTextElideMode(Qt::ElideNone);
    // Fixed row heights avoid oversized rows from resizeRowsToContents() before
    // the layout has assigned the table's final column widths.
    servicesTable->setFixedHeight(320);

    const std::array<std::array<QString, 3>, 3> serviceRows{{
        {{QStringLiteral("Дизайнерские услуги"),
          QStringLiteral("Разработка визуальных макетов и графических материалов."),
          QStringLiteral("Цена за единицу × количество × коэффициент сложности (1,0; 1,5; 2,0).")}},
        {{QStringLiteral("Копирайтинг"),
          QStringLiteral("Подготовка рекламных и информационных текстов."),
          QStringLiteral("Цена за 1000 слов × количество слов / 1000.")}},
        {{QStringLiteral("Продвижение"),
          QStringLiteral("Продвижение материалов по выбранным каналам в течение заданного периода."),
          QStringLiteral("Цена за канал × количество каналов × число месяцев.")}}
    }};

    for (int row = 0; row < static_cast<int>(serviceRows.size()); ++row)
    {
        for (int column = 0; column < static_cast<int>(serviceRows[static_cast<std::size_t>(row)].size()); ++column)
        {
            auto item = std::make_unique<QTableWidgetItem>(
                serviceRows[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)]);
            item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            // QTableWidget takes ownership of the item after setItem().
            servicesTable->setItem(row, column, item.release());
        }
        servicesTable->setRowHeight(row, 90);
    }
    pageLayout->addWidget(servicesTable);

    auto* notice = new QLabel(
        QStringLiteral("Гостевой режим не требует регистрации. Просмотр клиентских данных, "
                       "специалистов, кампаний, проектов, бюджетов и внутренних отчётов, "
                       "а также любые операции изменения данных доступны только после входа в систему. "
                       "Единый фиксированный прайс-лист не задан: стоимость рассчитывается по параметрам конкретной услуги."),
        guestPage);
    notice->setObjectName(QStringLiteral("guestNotice"));
    notice->setWordWrap(true);
    pageLayout->addWidget(notice);
    pageLayout->addStretch(1);

    ui->contentStack->addWidget(guestPage);
}

// Проверяет, работает ли приложение в гостевом режиме.
bool MainWindowManagementController::isGuestMode() const noexcept
{
    return guestMode;
}

// Обновляет содержимое дополнительных страниц после изменения данных.
void MainWindowManagementController::refreshManagementPages()
{
    if (guestMode)
        return;

    taskController->refreshTasks();
    userController->refreshUsers();
    refreshCalendar();
    refreshFinance();
    refreshNotifications();
    refreshReports();
    projectIntelligenceController->refreshProjectIntelligence();
}

// Проверяет наличие у текущего пользователя разрешения на выполнение операции.
void MainWindowManagementController::requireCurrentPermission(Permission permission) const
{
    if (guestMode)
        throw AuthorizationException("Guest mode is read-only and does not allow management operations");

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (actor == nullptr || !currentSession.isValid())
        throw AuthorizationException("No authenticated user session is active");
    Authorization::requirePermission(*actor, permission);
}

// Настраивает доступ к разделам и действиям в соответствии с ролью пользователя.
void MainWindowManagementController::configureRoleAccess()
{
    if (guestMode)
    {
        for (auto* button : {ui->clientsButton, ui->specialistsButton, ui->campaignsButton,
                             ui->projectsButton, tasks.navigationButton, finance.navigationButton,
                             calendar.navigationButton, reports.navigationButton,
                             intelligence.navigationButton, notifications.navigationButton,
                             users.navigationButton, ui->saveButton, ui->addClientButton,
                             ui->editClientButton, ui->removeClientButton, ui->addSpecialistsButton,
                             ui->editSpecialistButton, ui->removeSpecialistButton, ui->deleteSpecialistButton,
                             ui->addCampaignsButton, ui->editCampaignButton, ui->removeCampaignButton,
                             ui->addCampaignExpenseButton, ui->addProjectButton, ui->editProjectButton,
                             ui->removeProjectButton})
        {
            button->setVisible(false);
            button->setEnabled(false);
        }

        for (auto* button : {tasks.addButton, tasks.editButton, tasks.assignButton,
                             tasks.startButton, tasks.submitButton, tasks.blockButton,
                             tasks.acceptButton, tasks.returnButton, tasks.cancelButton,
                             tasks.commentButton, tasks.timeButton, users.addButton,
                             users.toggleButton, users.changeRoleButton,
                             users.resetPasswordButton, users.removeButton,
                             reports.exportButton,
                             notifications.markReadButton, intelligence.applyAssignmentButton,
                             intelligence.simulateButton, account.changePasswordButton,
                             account.viewAuditLogButton, account.addClientInteractionButton})
        {
            if (button)
            {
                button->setVisible(false);
                button->setEnabled(false);
            }
        }

        account.statusLabel->setText(QStringLiteral("Гостевой режим — просмотр общедоступной информации"));
        account.logoutButton->setText(QStringLiteral("Закрыть приложение"));
        account.changePasswordButton->setVisible(false);
        ui->saveButton->setVisible(false);
        ui->contentStack->setCurrentWidget(guestPage);
        ui->pageTitleLabel->setText(QStringLiteral("Гостевой доступ"));
        return;
    }

    account.changePasswordButton->setVisible(true);
    account.logoutButton->setText(QStringLiteral("Выйти"));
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

// Подключает команды дополнительных разделов к соответствующим функциям контроллеров.
void MainWindowManagementController::connectManagementActions()
{
    QObject::connect(tasks.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(tasks.page);
        ui->pageTitleLabel->setText(QStringLiteral("Задачи"));
        taskController->refreshTasks();
    });
    QObject::connect(users.navigationButton, &QPushButton::clicked, &window, [this]
    {
        ui->contentStack->setCurrentWidget(users.page);
        ui->pageTitleLabel->setText(QStringLiteral("Пользователи"));
        userController->refreshUsers();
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
        projectIntelligenceController->refreshProjectIntelligence();
    });
    QObject::connect(intelligence.projectCombo, qOverload<int>(&QComboBox::currentIndexChanged), &window,
                     [this](int) { window.runSafely(QStringLiteral("Анализ проекта"), [this] { projectIntelligenceController->refreshProjectIntelligence(); }); });
    QObject::connect(intelligence.simulateButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Моделирование сценария проекта"), [this] { projectIntelligenceController->simulateProjectScenario(); });
    });
    QObject::connect(intelligence.applyAssignmentButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Применение рекомендации по назначению"), [this] { projectIntelligenceController->applySelectedAssignmentSuggestion(); });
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
    QObject::connect(tasks.addButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Создание задачи"), [this] { taskController->addTask(); }); });
    QObject::connect(tasks.editButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение задачи"), [this] { taskController->editSelectedTask(); }); });
    QObject::connect(tasks.assignButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Назначение исполнителя"), [this] { taskController->assignSelectedTask(); }); });
    QObject::connect(tasks.startButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Начало выполнения задачи"), [this] { taskController->changeSelectedTaskStatus(TaskStatus::InProgress); }); });
    QObject::connect(tasks.submitButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Передача задачи на проверку"), [this] { taskController->changeSelectedTaskStatus(TaskStatus::OnReview); }); });
    QObject::connect(tasks.blockButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Блокировка задачи"), [this] { taskController->changeSelectedTaskStatus(TaskStatus::Blocked); }); });
    QObject::connect(tasks.acceptButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Приём результата задачи"), [this] { taskController->changeSelectedTaskStatus(TaskStatus::Completed); }); });
    QObject::connect(tasks.returnButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Возврат задачи на доработку"), [this] { taskController->changeSelectedTaskStatus(TaskStatus::InProgress); }); });
    QObject::connect(tasks.cancelButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Отмена задачи"), [this] { taskController->changeSelectedTaskStatus(TaskStatus::Cancelled); }); });
    QObject::connect(tasks.commentButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Добавление комментария"), [this] { taskController->addCommentToSelectedTask(); }); });
    QObject::connect(tasks.timeButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Учёт времени"), [this] { taskController->recordTimeForSelectedTask(); }); });
    QObject::connect(users.addButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Создание пользователя"), [this] { userController->addUser(); }); });
    QObject::connect(users.toggleButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение состояния пользователя"), [this] { userController->toggleSelectedUser(); }); });
    QObject::connect(users.changeRoleButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение роли пользователя"), [this] { userController->changeSelectedUserRole(); }); });
    QObject::connect(users.resetPasswordButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Сброс пароля пользователя"), [this] { userController->resetSelectedUserPassword(); }); });
    QObject::connect(users.removeButton, &QPushButton::clicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Удаление учётной записи"), [this] { userController->removeSelectedUser(); });
    });
    QObject::connect(users.table, &QTableWidget::itemSelectionChanged, &window, [this]
    {
        users.removeButton->setEnabled(users.table->currentRow() >= 0);
    });
    QObject::connect(account.viewAuditLogButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Просмотр журнала действий"), [this] { userController->viewAuditLog(); }); });
    QObject::connect(account.changePasswordButton, &QPushButton::clicked, &window, [this] { window.runSafely(QStringLiteral("Изменение собственного пароля"), [this] { userController->changeOwnPassword(); }); });
    QObject::connect(account.logoutButton, &QPushButton::clicked, &window, [this]
    {
        if (guestMode)
        {
            window.close();
            return;
        }
        window.runSafely(QStringLiteral("Выход из учётной записи"), [this] { userController->logout(); });
    });
    QObject::connect(tasks.table, &QTableWidget::itemDoubleClicked, &window, [this]
    {
        window.runSafely(QStringLiteral("Просмотр задачи"), [this] { taskController->showSelectedTaskDetails(); });
    });
}

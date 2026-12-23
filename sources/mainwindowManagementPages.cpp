#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementController.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"

#include <QCalendarWidget>
#include <QComboBox>
#include <QFont>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

#include <memory>

using namespace MainWindowUtils;
using namespace MainWindowManagementHelpers;

// Создаёт и настраивает страницу управления задачами.
QFont MainWindowManagementController::initializeTasksPage()
{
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
    return titleFont;
}

// Создаёт и настраивает страницу управления учётными записями.
void MainWindowManagementController::initializeUsersPage(const QFont& titleFont)
{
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
}

// Создаёт и настраивает календарь задач, проектов и кампаний.
void MainWindowManagementController::initializeCalendarPage(const QFont& titleFont)
{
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
}

// Создаёт и настраивает страницу финансовых показателей и расходов.
void MainWindowManagementController::initializeFinancePage(const QFont& titleFont)
{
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
}

// Создаёт и настраивает страницу формирования и просмотра отчётов.
void MainWindowManagementController::initializeReportsPage(const QFont& titleFont)
{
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
}

// Создаёт интерфейс анализа рисков, рекомендаций и моделирования сценариев.
void MainWindowManagementController::initializeProjectIntelligencePage(const QFont& titleFont)
{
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
}

// Создаёт и настраивает страницу уведомлений пользователя.
void MainWindowManagementController::initializeNotificationsPage(const QFont& titleFont)
{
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
}

// Применяет единый стиль к дополнительным страницам приложения.
void MainWindowManagementController::applyManagementPageStyle()
{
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
}

// Создаёт и настраивает элементы управления учётной записью пользователя.
void MainWindowManagementController::initializeAccountControls()
{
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
}

#pragma once

#include "../headers/mainwindow.h"

class QComboBox;
class QFont;
class QSpinBox;

class MainWindowManagementController
{
private:
    MainWindow& window;
    AgencySystem& agency;
    std::unique_ptr<Ui::MainWindow>& ui;
    UserSession& currentSession;
    bool& dataLoaded;

    struct TaskWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QLabel* summaryLabel{};
        QPushButton* navigationButton{};
        QPushButton* addButton{};
        QPushButton* editButton{};
        QPushButton* assignButton{};
        QPushButton* startButton{};
        QPushButton* submitButton{};
        QPushButton* blockButton{};
        QPushButton* acceptButton{};
        QPushButton* returnButton{};
        QPushButton* cancelButton{};
        QPushButton* commentButton{};
        QPushButton* timeButton{};
    };
    TaskWidgets tasks;

    struct UserWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QPushButton* navigationButton{};
        QPushButton* addButton{};
        QPushButton* toggleButton{};
        QPushButton* changeRoleButton{};
        QPushButton* resetPasswordButton{};
        QPushButton* removeButton{};
    };
    UserWidgets users;

    struct CalendarWidgets
    {
        QWidget* page{};
        QCalendarWidget* calendar{};
        QTableWidget* tasksTable{};
        QPushButton* navigationButton{};
    };
    CalendarWidgets calendar;

    struct FinanceWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QLabel* summaryLabel{};
        QPushButton* navigationButton{};
    };
    FinanceWidgets finance;

    struct ReportWidgets
    {
        QWidget* page{};
        QTableWidget* workloadTable{};
        QPushButton* navigationButton{};
        QPushButton* exportButton{};
        QLabel* summaryLabel{};
    };
    ReportWidgets reports;

    struct NotificationWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QPushButton* navigationButton{};
        QPushButton* markReadButton{};
    };
    NotificationWidgets notifications;

    struct ProjectIntelligenceWidgets
    {
        QWidget* page{};
        QPushButton* navigationButton{};
        QComboBox* projectCombo{};
        QLabel* riskLabel{};
        QLabel* overviewLabel{};
        QTableWidget* risksTable{};
        QLabel* assignmentsSummaryLabel{};
        QTableWidget* assignmentsTable{};
        QPushButton* applyAssignmentButton{};
        QSpinBox* deadlineChangeSpinBox{};
        QSpinBox* budgetReductionSpinBox{};
        QSpinBox* capacityReductionSpinBox{};
        QComboBox* unavailableSpecialistCombo{};
        QPushButton* simulateButton{};
        QLabel* simulationResultLabel{};
    };
    ProjectIntelligenceWidgets intelligence;

    struct AccountWidgets
    {
        QPushButton* addClientInteractionButton{};
        QPushButton* viewAuditLogButton{};
        QPushButton* changePasswordButton{};
        QPushButton* logoutButton{};
        QLabel* statusLabel{};
    };
    AccountWidgets account;

    QFont initializeTasksPage();
    void initializeUsersPage(const QFont& titleFont);
    void initializeCalendarPage(const QFont& titleFont);
    void initializeFinancePage(const QFont& titleFont);
    void initializeReportsPage(const QFont& titleFont);
    void initializeProjectIntelligencePage(const QFont& titleFont);
    void initializeNotificationsPage(const QFont& titleFont);
    void applyManagementPageStyle();
    void initializeAccountControls();

public:
    explicit MainWindowManagementController(MainWindow& window);

    bool initializeUsersAndAuthenticate();
    void initializeManagementPages();
    void configureRoleAccess();
    void requireCurrentPermission(Permission permission) const;
    void connectManagementActions();
    void refreshTasks();
    void refreshUsers();
    void refreshCalendar();
    void refreshFinance();
    void refreshNotifications();
    void refreshReports();
    void refreshProjectIntelligence();
    void simulateProjectScenario();
    void applySelectedAssignmentSuggestion();
    void createDeadlineNotifications();
    void markSelectedNotificationRead();
    void exportReport();
    void addClientInteraction();
    void addTask();
    void editSelectedTask();
    void showSelectedTaskDetails();
    void assignSelectedTask();
    void changeSelectedTaskStatus(TaskStatus status);
    void addCommentToSelectedTask();
    void recordTimeForSelectedTask();
    void addUser();
    void toggleSelectedUser();
    void changeSelectedUserRole();
    void resetSelectedUserPassword();
    void removeSelectedUser();
    void viewAuditLog();
    void changeOwnPassword();
    void logout();
};

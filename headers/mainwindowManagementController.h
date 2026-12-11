#pragma once

#include "../headers/mainwindow.h"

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
    } tasks;

    struct UserWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QPushButton* navigationButton{};
        QPushButton* addButton{};
        QPushButton* toggleButton{};
        QPushButton* changeRoleButton{};
        QPushButton* resetPasswordButton{};
    } users;

    struct CalendarWidgets
    {
        QWidget* page{};
        QCalendarWidget* calendar{};
        QTableWidget* tasksTable{};
        QPushButton* navigationButton{};
    } calendar;

    struct FinanceWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QLabel* summaryLabel{};
        QPushButton* navigationButton{};
    } finance;

    struct ReportWidgets
    {
        QWidget* page{};
        QTableWidget* workloadTable{};
        QPushButton* navigationButton{};
        QPushButton* exportButton{};
        QLabel* summaryLabel{};
    } reports;

    struct NotificationWidgets
    {
        QWidget* page{};
        QTableWidget* table{};
        QPushButton* navigationButton{};
        QPushButton* markReadButton{};
    } notifications;

    struct AccountWidgets
    {
        QPushButton* addClientInteractionButton{};
        QPushButton* viewAuditLogButton{};
        QPushButton* changePasswordButton{};
        QPushButton* logoutButton{};
        QLabel* statusLabel{};
    } account;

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
    void viewAuditLog();
    void changeOwnPassword();
    void logout();
};

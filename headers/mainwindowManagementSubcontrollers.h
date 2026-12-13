#pragma once

#include "../headers/mainwindowManagementController.h"

class MainWindowTasksController
{
private:
    MainWindowManagementController& controller;
    MainWindow& window;
    AgencySystem& agency;
    UserSession& currentSession;
    MainWindowManagementController::TaskWidgets& widgets;

public:
    explicit MainWindowTasksController(MainWindowManagementController& controller);

    void refreshTasks();
    void addTask();
    void editSelectedTask();
    void showSelectedTaskDetails();
    void assignSelectedTask();
    void changeSelectedTaskStatus(TaskStatus status);
    void addCommentToSelectedTask();
    void recordTimeForSelectedTask();
};

class MainWindowUsersController
{
private:
    MainWindowManagementController& controller;
    MainWindow& window;
    AgencySystem& agency;
    UserSession& currentSession;
    bool& dataLoaded;
    MainWindowManagementController::UserWidgets& widgets;

public:
    explicit MainWindowUsersController(MainWindowManagementController& controller);

    void refreshUsers();
    void addUser();
    void toggleSelectedUser();
    void removeSelectedUser();
    void changeSelectedUserRole();
    void resetSelectedUserPassword();
    void viewAuditLog();
    void changeOwnPassword();
    void logout();
};

class MainWindowProjectIntelligenceController
{
private:
    MainWindowManagementController& controller;
    MainWindow& window;
    AgencySystem& agency;
    UserSession& currentSession;
    MainWindowManagementController::ProjectIntelligenceWidgets& widgets;

public:
    explicit MainWindowProjectIntelligenceController(MainWindowManagementController& controller);

    void refreshProjectIntelligence();
    void simulateProjectScenario();
    void applySelectedAssignmentSuggestion();
};

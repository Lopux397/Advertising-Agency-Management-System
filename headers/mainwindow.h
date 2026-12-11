#pragma once

#include "../headers/agencySystem.h"
#include "../headers/userSession.h"

#include <QMainWindow>
#include <QString>
#include <memory>
#include <exception>
#include <utility>

class QCloseEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTableWidget;
class QPushButton;
class QWidget;
class QCalendarWidget;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    std::unique_ptr<Ui::MainWindow> ui;
    AgencySystem agency;
    bool dataLoaded{true};
    UserSession currentSession;

    QWidget* tasksPage{};
    QTableWidget* tasksTable{};
    QLabel* tasksSummaryLabel{};
    QPushButton* tasksButton{};
    QPushButton* addTaskButton{};
    QPushButton* editTaskButton{};
    QPushButton* assignTaskButton{};
    QPushButton* startTaskButton{};
    QPushButton* submitTaskButton{};
    QPushButton* blockTaskButton{};
    QPushButton* acceptTaskButton{};
    QPushButton* returnTaskButton{};
    QPushButton* cancelTaskButton{};
    QPushButton* commentTaskButton{};
    QPushButton* timeTaskButton{};

    QWidget* usersPage{};
    QTableWidget* usersTable{};
    QPushButton* usersButton{};
    QPushButton* addUserButton{};
    QPushButton* toggleUserButton{};
    QPushButton* changeUserRoleButton{};
    QPushButton* resetUserPasswordButton{};

    QWidget* calendarPage{};
    QCalendarWidget* calendarWidget{};
    QTableWidget* calendarTasksTable{};
    QPushButton* calendarButton{};

    QWidget* financePage{};
    QTableWidget* financeTable{};
    QLabel* financeSummaryLabel{};
    QPushButton* financeButton{};

    QWidget* reportsPage{};
    QTableWidget* workloadTable{};
    QPushButton* reportsButton{};
    QPushButton* exportReportButton{};
    QLabel* reportSummaryLabel{};

    QWidget* notificationsPage{};
    QTableWidget* notificationsTable{};
    QPushButton* notificationsButton{};
    QPushButton* markNotificationReadButton{};

    QPushButton* addClientInteractionButton{};
    QPushButton* viewAuditLogButton{};
    QPushButton* changePasswordButton{};
    QPushButton* logoutButton{};
    QLabel* accountStatusLabel{};

    bool initializeUsersAndAuthenticate();
    void initializeManagementPages();
    void configureRoleAccess();
    void requireCurrentPermission(Permission permission) const;
    void connectManagementActions();
    void connectActions();
    void refreshAll();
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
    void refreshClients(const QString& filter = {});
    void refreshSpecialists(const QString& filter = {});
    void refreshCampaigns(const QString& filter = {});
    void refreshProjects(const QString& filter = {});
    bool saveData();
    void persistData();
    void setDataActionsEnabled(bool enabled);
    void closeEvent(QCloseEvent* event) override;
    void reportException(QWidget* parent, const QString& context, const std::exception& error) noexcept;
    void reportUnknownException(QWidget* parent, const QString& context) noexcept;

    template <typename Callable>
    bool runSafely(const QString& context, Callable&& callable) noexcept
    {
        try
        {
            std::forward<Callable>(callable)();
            return true;
        }
        catch (const std::exception& error) // Единая граница обработки Qt перехватывает стандартные исключения и исключения предметной области.
        {
            reportException(this, context, error);
            return false;
        }
        catch (...) // Единая граница обработки Qt также перехватывает исключения нестандартных типов.
        {
            reportUnknownException(this, context);
            return false;
        }
    }

    int selectedId(const QTableWidget* table) const;
    void addOrEditClient(bool edit);
    void addOrEditSpecialist(bool edit);
    void addOrEditCampaign(bool edit);
    void addCampaignExpense();
    void addOrEditProject(bool edit);
    void removeSelectedClient();
    void removeSelectedSpecialist();
    void removeSelectedCampaign();
    void removeSelectedProject();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
};

#pragma once

#include "../headers/agencySystem.h"
#include "../headers/userSession.h"

#include <QMainWindow>
#include <QString>
#include <memory>
#include <exception>
#include <utility>

class QCloseEvent;
class QDate;
class QTableWidget;
class QPushButton;
class QWidget;
class QCalendarWidget;
class QLabel;
class MainWindowManagementController;
class MainWindowTasksController;
class MainWindowUsersController;
class MainWindowProjectIntelligenceController;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

    friend class MainWindowManagementController;
    friend class MainWindowTasksController;
    friend class MainWindowUsersController;
    friend class MainWindowProjectIntelligenceController;

private:
    std::unique_ptr<Ui::MainWindow> ui;
    AgencySystem agency;
    bool dataLoaded{true};
    UserSession currentSession;
    std::unique_ptr<MainWindowManagementController> managementController;

    void connectActions();
    void refreshAll();
    void refreshClients(const QString& filter = {});
    void refreshSpecialists(const QString& filter = {});
    void refreshCampaigns(const QString& filter = {});
    void refreshProjects(const QString& filter = {});
    void persistData();
    bool saveData();
    void setDataActionsEnabled(bool enabled);
    void requireCurrentPermission(Permission permission) const;
    void closeEvent(QCloseEvent* event) override;
    void reportException(QWidget* parent, const QString& context, const std::exception& error) noexcept;
    void reportUnknownException(QWidget* parent, const QString& context) noexcept;

    // Выполняет переданную операцию и перехватывает исключения, чтобы безопасно обработать ошибку.
    template <typename Callable>
    bool runSafely(const QString& context, Callable&& callable) noexcept
    {
        try
        {
            std::forward<Callable>(callable)();
            return true;
        }
        catch (const std::exception& error)
        {
            reportException(this, context, error);
            return false;
        }
        catch (...)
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
    void saveCampaignExpense(int campaignId, double amount, ExpenseCategory category,
                             const QDate& expenseDate, const QString& description);
    void addOrEditProject(bool edit);
    void removeSelectedClient();
    void deactivateSelectedSpecialist();
    void deleteSelectedSpecialistProfile();
    void removeSelectedCampaign();
    void removeSelectedProject();

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;
};

#pragma once

#include "../headers/agencySystem.h"

#include <QMainWindow>
#include <QString>
#include <memory>
#include <exception>
#include <utility>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTableWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    std::unique_ptr<Ui::MainWindow> ui;
    AgencySystem agency;
    bool dataLoaded{true};

    void connectActions();
    void refreshAll();
    void refreshDashboard();
    void refreshClients(const QString& filter = {});
    void refreshSpecialists(const QString& filter = {});
    void refreshCampaigns(const QString& filter = {});
    void refreshProjects(const QString& filter = {});
    bool saveData();
    void reportException(QWidget* parent, const QString& context, const std::exception& error) noexcept;
    void reportUnknownException(QWidget* parent, const QString& context) noexcept;

    template <typename Callable>
    void runSafely(const QString& context, Callable&& callable) noexcept
    {
        try
        {
            std::forward<Callable>(callable)();
        }
        catch (const std::exception& error)
        {
            reportException(this, context, error);
        }
        catch (...)
        {
            reportUnknownException(this, context);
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

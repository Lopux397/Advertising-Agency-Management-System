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

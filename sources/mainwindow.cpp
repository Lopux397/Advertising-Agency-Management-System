#include "../headers/mainwindow.h"
#include "ui_mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStatusBar>
#include <QList>
#include <string>

using namespace MainWindowUtils;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(std::make_unique<Ui::MainWindow>())
{
    ui->setupUi(this);

    prepareDataTable(ui->recentProjectsTable);
    prepareDataTable(ui->clientsTable);
    prepareDataTable(ui->specialistsTable);
    prepareDataTable(ui->campaignsTable);
    prepareDataTable(ui->projectsTable);

    try
    {
        agency.loadAll();
    }
    catch (const std::exception& error)
    {
        dataLoaded = false;
        reportException(this, QStringLiteral("Ошибка загрузки данных"), error);
        QMessageBox::warning(this, QStringLiteral("Загрузка данных отключена"),
                             QStringLiteral("Проверьте папку data и все четыре файла данных. "
                                            "Изменения не будут сохраняться, пока данные не будут загружены полностью."));
    }
    catch (...)
    {
        dataLoaded = false;
        reportUnknownException(this, QStringLiteral("Ошибка загрузки данных"));
    }

    connectActions();
    if (!dataLoaded)
    {
        const QList<QPushButton*> mutationButtons = {
            ui->pushButton,
            ui->addClientButton, ui->editClientButton, ui->removeClientButton,
            ui->addSpecialistsButton, ui->editSpecialistButton, ui->removeSpecialistButton,
            ui->addCampaignsButton, ui->addCampaignExpenseButton, ui->editCampaignButton, ui->removeCampaignButton,
            ui->addProjectButton, ui->editProjectButton, ui->removeProjectButton
        };
        for (QPushButton* button : mutationButtons)
            button->setEnabled(false);
    }
    runSafely(QStringLiteral("Первичное обновление интерфейса"), [this] { refreshAll(); });
    agency.logInfo("Application window started");
}


MainWindow::~MainWindow()
{
    agency.logInfo("Application window closed");
}


void MainWindow::refreshAll()
{
    refreshDashboard();
    refreshClients(ui->clientsSearchEdit->text());
    refreshSpecialists(ui->specialistsSearchEdit->text());
    refreshCampaigns(ui->campaignsSearchEdit->text());
    refreshProjects(ui->projectsSearchEdit->text());
}


bool MainWindow::saveData()
{
    if (!dataLoaded)
    {
        QMessageBox::warning(this, QStringLiteral("Сохранение недоступно"),
                             QStringLiteral("Данные не были загружены полностью. Чтобы не перезаписать их некорректным набором, сохранение отключено."));
        return false;
    }
    try
    {
        agency.saveAll();
        ui->statusbar->showMessage(QStringLiteral("Данные успешно сохранены"), 4000);
        return true;
    }
    catch (const std::exception& error)
    {
        reportException(this, QStringLiteral("Ошибка сохранения"), error);
    }
    catch (...)
    {
        reportUnknownException(this, QStringLiteral("Ошибка сохранения"));
    }
    return false;
}

void MainWindow::reportException(QWidget* parent, const QString& context, const std::exception& error) noexcept
{
    try
    {
        const std::string logMessage = context.toUtf8().toStdString() + ": " + error.what();
        agency.logError(logMessage);
    }
    catch (...) {}

    try
    {
        QMessageBox::critical(parent ? parent : this, context,
                              QStringLiteral("Не удалось выполнить операцию:\n%1")
                                  .arg(QString::fromUtf8(error.what())));
    }
    catch (...) {}
}

void MainWindow::reportUnknownException(QWidget* parent, const QString& context) noexcept
{
    try
    {
        const std::string logMessage = context.toUtf8().toStdString() + ": unknown non-standard exception";
        agency.logError(logMessage);
    }
    catch (...) {}
    try
    {
        QMessageBox::critical(parent ? parent : this, context,
                              QStringLiteral("Произошла неизвестная ошибка. Подробности записаны в logs/agency.log."));
    }
    catch (...) {}
}


int MainWindow::selectedId(const QTableWidget* table) const
{
    if (!table || table->currentRow() < 0)
        return -1;
    const QTableWidgetItem* item = table->item(table->currentRow(), 0);
    return item ? item->data(Qt::UserRole).toInt() : -1;
}


#include "../headers/mainwindow.h"
#include "ui_mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStatusBar>
#include <QList>
#include <cstdio>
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

    dataLoaded = runSafely(QStringLiteral("Ошибка загрузки данных"), [this]
    {
        agency.loadAll();
    });
    if (!dataLoaded)
    {
        QMessageBox::warning(this, QStringLiteral("Загрузка данных отключена"),
                             QStringLiteral("Проверьте папку data и все четыре файла данных. "
                                            "Изменения не будут сохраняться, пока данные не будут загружены полностью."));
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
    return runSafely(QStringLiteral("Ошибка сохранения"), [this]
    {
        agency.saveAll();
        ui->statusbar->showMessage(QStringLiteral("Данные успешно сохранены"), 4000);
    });
}

void MainWindow::reportException(QWidget* parent, const QString& context, const std::exception& error) noexcept
{
    try
    {
        const std::string logMessage = context.toUtf8().toStdString() + ": " + error.what();
        agency.logError(logMessage);
    }
    catch (...) // Обработчик не выбрасывает исключения; при сбое форматирования или выделения памяти используется stderr.
    {
        std::fputs("[ERROR] Failed to format or write an exception to the log.\n", stderr);
        std::fflush(stderr);
    }

    try
    {
        QMessageBox::critical(parent ? parent : this, context,
                              QStringLiteral("Не удалось выполнить операцию:\n%1")
                                  .arg(QString::fromUtf8(error.what())));
    }
    catch (...) // Обработчик не выбрасывает исключения; stderr используется как последний резервный канал вывода.
    {
        std::fputs("[ERROR] Could not display the exception message.\n", stderr);
        std::fflush(stderr);
    }
}

void MainWindow::reportUnknownException(QWidget* parent, const QString& context) noexcept
{
    try
    {
        const std::string logMessage = context.toUtf8().toStdString() + ": unknown non-standard exception";
        agency.logError(logMessage);
    }
    catch (...) // Обработчик не выбрасывает исключения; при сбое журналирования используется stderr.
    {
        std::fputs("[ERROR] Failed to log an unknown exception.\n", stderr);
        std::fflush(stderr);
    }
    try
    {
        QMessageBox::critical(parent ? parent : this, context,
                              QStringLiteral("Произошла неизвестная ошибка. Подробности записаны в logs/agency.log."));
    }
    catch (...) // Обработчик не выбрасывает исключения; stderr используется как последний резервный канал вывода.
    {
        std::fputs("[ERROR] Could not display an unknown exception message.\n", stderr);
        std::fflush(stderr);
    }
}


int MainWindow::selectedId(const QTableWidget* table) const
{
    if (!table || table->currentRow() < 0)
        return -1;
    const QTableWidgetItem* item = table->item(table->currentRow(), 0);
    return item ? item->data(Qt::UserRole).toInt() : -1;
}


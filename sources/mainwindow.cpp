#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementController.h"
#include "ui_mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include <QByteArray>
#include <QCloseEvent>
#include <QMessageBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStatusBar>
#include <QTimer>
#include <cstdio>
#include <string>
#include <filesystem>

using namespace MainWindowUtils;

namespace
{
// Преобразует файловый путь в строку Qt для отображения или передачи интерфейсу.
QString filePathToQString(const std::filesystem::path& value)
{
#ifdef _WIN32
    return QString::fromStdWString(value.wstring());
#else
    const auto utf8 = value.u8string();
    return QString::fromUtf8(utf8.data(), static_cast<qsizetype>(utf8.size()));
#endif
}
} // анонимное пространство имён

// Создаёт главное окно, инициализирует интерфейс и подготавливает основные компоненты приложения.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(std::make_unique<Ui::MainWindow>())
{
    ui->setupUi(this);
    managementController = std::make_unique<MainWindowManagementController>(*this);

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
        QMessageBox::critical(this, QStringLiteral("Загрузка данных не выполнена"),
                              QStringLiteral("Файл данных содержит ошибки или не может быть прочитан. "
                                             "Приложение будет закрыто, чтобы не перезаписать исходные данные."));
        QTimer::singleShot(0, this, &QWidget::close);
        return;
    }

    if (!managementController->initializeUsersAndAuthenticate())
    {
        QTimer::singleShot(0, this, &QWidget::close);
        return;
    }

    managementController->initializeManagementPages();
    connectActions();
    managementController->connectManagementActions();
    if (!managementController->isGuestMode())
        setDataActionsEnabled(dataLoaded);
    managementController->configureRoleAccess();
    if (!managementController->isGuestMode())
        runSafely(QStringLiteral("Первичное обновление интерфейса"), [this] { refreshAll(); });
    if (!managementController->isGuestMode())
        agency.logInfo("Application window started");
}


// Освобождает ресурсы объекта и выполняет необходимые завершающие действия.
MainWindow::~MainWindow()
{
    if (!managementController || !managementController->isGuestMode())
        agency.logInfo("Application window closed");
}


// Обновляет основные данные и страницы приложения.
void MainWindow::refreshAll()
{
    if (managementController && managementController->isGuestMode())
        return;

    refreshClients(ui->clientsSearchEdit->text());
    refreshSpecialists(ui->specialistsSearchEdit->text());
    refreshCampaigns(ui->campaignsSearchEdit->text());
    refreshProjects(ui->projectsSearchEdit->text());
    managementController->refreshManagementPages();
}


// Проверяет наличие у текущего пользователя разрешения на выполнение операции.
void MainWindow::requireCurrentPermission(Permission permission) const
{
    managementController->requireCurrentPermission(permission);
}


// Сохраняет текущее состояние системы в файл данных.
void MainWindow::persistData()
{
    if (managementController && managementController->isGuestMode())
        return;

    agency.saveAll();
}

// Сохраняет данные.
bool MainWindow::saveData()
{
    if (managementController && managementController->isGuestMode())
        return false;

    if (!dataLoaded)
    {
        QMessageBox::warning(this, QStringLiteral("Сохранение недоступно"),
                             QStringLiteral("Данные не были загружены полностью. Сохранение недоступно."));
        return false;
    }

    const bool saved = runSafely(QStringLiteral("Ошибка сохранения"), [this]
    {
        agency.saveAll();
        ui->statusbar->showMessage(
            QStringLiteral("Данные сохранены: %1").arg(filePathToQString(agency.getDataFilePath())), 5000);
    });

    return saved;
}

// Включает или отключает действия с данными в зависимости от состояния приложения.
void MainWindow::setDataActionsEnabled(bool enabled)
{
    ui->saveButton->setEnabled(enabled);
    ui->addClientButton->setEnabled(enabled);
    ui->editClientButton->setEnabled(enabled && ui->clientsTable->currentRow() >= 0);
    ui->removeClientButton->setEnabled(enabled && ui->clientsTable->currentRow() >= 0);

    ui->addSpecialistsButton->setEnabled(enabled);
    ui->editSpecialistButton->setEnabled(enabled && ui->specialistsTable->currentRow() >= 0);
    const int selectedSpecialistId = selectedId(ui->specialistsTable);
    const Specialist* selectedSpecialist = selectedSpecialistId >= 0
        ? agency.getManagers().specialistManager.findSpecialistById(selectedSpecialistId) : nullptr;
    ui->removeSpecialistButton->setEnabled(enabled && selectedSpecialist != nullptr && selectedSpecialist->isActive());
    ui->deleteSpecialistButton->setEnabled(enabled && selectedSpecialist != nullptr && !selectedSpecialist->isActive());

    ui->addCampaignsButton->setEnabled(enabled);
    ui->addCampaignExpenseButton->setEnabled(enabled && ui->campaignsTable->currentRow() >= 0);
    ui->editCampaignButton->setEnabled(enabled && ui->campaignsTable->currentRow() >= 0);
    ui->removeCampaignButton->setEnabled(enabled && ui->campaignsTable->currentRow() >= 0);

    ui->addProjectButton->setEnabled(enabled);
    ui->editProjectButton->setEnabled(enabled && ui->projectsTable->currentRow() >= 0);
    ui->removeProjectButton->setEnabled(enabled && ui->projectsTable->currentRow() >= 0);
}

// Обрабатывает закрытие главного окна и выполняет необходимые действия перед завершением приложения.
void MainWindow::closeEvent(QCloseEvent* event)
{
    if (managementController && managementController->isGuestMode())
    {
        event->accept();
        return;
    }

    if (currentSession.isValid() && dataLoaded)
        agency.recordAudit(currentSession.getUserId(), "LOGOUT", "USER", currentSession.getUserId(), "User session ended");

    if (!dataLoaded)
    {
        event->accept();
        return;
    }

    if (saveData())
    {
        event->accept();
        return;
    }

    const auto choice = QMessageBox::warning(
        this, QStringLiteral("Не удалось сохранить данные"),
        QStringLiteral("Не удалось сохранить данные в текущий файл. Закрыть приложение без сохранения?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (choice == QMessageBox::Yes)
        event->accept();
    else
        event->ignore();
}

// Формирует и отображает сообщение о перехваченном исключении.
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

// Обрабатывает неизвестное исключение и показывает пользователю общее сообщение об ошибке.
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


// Получает идентификатор объекта, выбранного в элементе интерфейса.
int MainWindow::selectedId(const QTableWidget* table) const
{
    if (!table || table->currentRow() < 0)
        return -1;
    const QTableWidgetItem* item = table->item(table->currentRow(), 0);
    return item ? item->data(Qt::UserRole).toInt() : -1;
}


#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QWidget>

using namespace MainWindowUtils;
// Подключает сигналы элементов интерфейса к обработчикам действий пользователя.
void MainWindow::connectActions()
{
    auto navigateTo = [this](QWidget* page, const QString& title)
    {
        ui->contentStack->setCurrentWidget(page);
        ui->pageTitleLabel->setText(title);
    };

    connect(ui->clientsButton, &QPushButton::clicked, this, [this, navigateTo] { runSafely(QStringLiteral("Переход к клиентам"), [this, navigateTo] { navigateTo(ui->clientsPage, QStringLiteral("Клиенты")); }); });
    connect(ui->specialistsButton, &QPushButton::clicked, this, [this, navigateTo] { runSafely(QStringLiteral("Переход к специалистам"), [this, navigateTo] { navigateTo(ui->specialistsPage, QStringLiteral("Специалисты")); }); });
    connect(ui->campaignsButton, &QPushButton::clicked, this, [this, navigateTo] { runSafely(QStringLiteral("Переход к кампаниям"), [this, navigateTo] { navigateTo(ui->campaignsPage, QStringLiteral("Кампании")); }); });
    connect(ui->projectsButton, &QPushButton::clicked, this, [this, navigateTo] { runSafely(QStringLiteral("Переход к проектам"), [this, navigateTo] { navigateTo(ui->projectsPage, QStringLiteral("Проекты")); }); });

    connect(ui->addClientButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Добавление клиента"), [this] { addOrEditClient(false); }); });
    connect(ui->editClientButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Редактирование клиента"), [this] { addOrEditClient(true); }); });
    connect(ui->removeClientButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Удаление клиента"), [this] { removeSelectedClient(); }); });
    connect(ui->clientsSearchEdit, &QLineEdit::textChanged, this, [this](const QString& text) { runSafely(QStringLiteral("Обновление списка клиентов"), [this, text] { refreshClients(text); }); });

    connect(ui->addSpecialistsButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Добавление специалиста"), [this] { addOrEditSpecialist(false); }); });
    connect(ui->editSpecialistButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Редактирование специалиста"), [this] { addOrEditSpecialist(true); }); });
    connect(ui->removeSpecialistButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Деактивация специалиста"), [this] { deactivateSelectedSpecialist(); }); });
    connect(ui->deleteSpecialistButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Удаление профиля специалиста"), [this] { deleteSelectedSpecialistProfile(); }); });
    connect(ui->specialistsSearchEdit, &QLineEdit::textChanged, this, [this](const QString& text) { runSafely(QStringLiteral("Обновление списка специалистов"), [this, text] { refreshSpecialists(text); }); });

    connect(ui->addCampaignsButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Добавление кампании"), [this] { addOrEditCampaign(false); }); });
    connect(ui->editCampaignButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Редактирование кампании"), [this] { addOrEditCampaign(true); }); });
    connect(ui->removeCampaignButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Удаление кампании"), [this] { removeSelectedCampaign(); }); });
    connect(ui->addCampaignExpenseButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Добавление расхода"), [this] { addCampaignExpense(); }); });
    connect(ui->campaignsSearchEdit, &QLineEdit::textChanged, this, [this](const QString& text) { runSafely(QStringLiteral("Обновление списка кампаний"), [this, text] { refreshCampaigns(text); }); });

    connect(ui->addProjectButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Добавление проекта"), [this] { addOrEditProject(false); }); });
    connect(ui->editProjectButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Редактирование проекта"), [this] { addOrEditProject(true); }); });
    connect(ui->removeProjectButton, &QPushButton::clicked, this, [this] { runSafely(QStringLiteral("Удаление проекта"), [this] { removeSelectedProject(); }); });
    connect(ui->projectsSearchEdit, &QLineEdit::textChanged, this, [this](const QString& text) { runSafely(QStringLiteral("Обновление списка проектов"), [this, text] { refreshProjects(text); }); });

    connect(ui->saveButton, &QPushButton::clicked, this, [this]
    {
        runSafely(QStringLiteral("Сохранение данных"), [this] { saveData(); });
    });

    auto updateClientActions = [this]() {
        runSafely(QStringLiteral("Обновление действий клиентов"), [this] {
            const bool selected = dataLoaded && ui->clientsTable->currentRow() >= 0;
            ui->editClientButton->setEnabled(selected);
            ui->removeClientButton->setEnabled(selected);
        });
    };
    auto updateSpecialistActions = [this]() {
        runSafely(QStringLiteral("Обновление действий специалистов"), [this] {
            const int id = selectedId(ui->specialistsTable);
            const Specialist* specialist = id >= 0
                ? agency.getManagers().specialistManager.findSpecialistById(id) : nullptr;
            const bool selected = dataLoaded && specialist != nullptr;
            ui->editSpecialistButton->setEnabled(selected);
            ui->removeSpecialistButton->setEnabled(selected && specialist->isActive());
            ui->deleteSpecialistButton->setEnabled(selected && !specialist->isActive());
        });
    };
    auto updateCampaignActions = [this]() {
        runSafely(QStringLiteral("Обновление действий кампаний"), [this] {
            const bool selected = dataLoaded && ui->campaignsTable->currentRow() >= 0;
            ui->editCampaignButton->setEnabled(selected);
            ui->removeCampaignButton->setEnabled(selected);
            ui->addCampaignExpenseButton->setEnabled(selected);
        });
    };
    auto updateProjectActions = [this]() {
        runSafely(QStringLiteral("Обновление действий проектов"), [this] {
            const bool selected = dataLoaded && ui->projectsTable->currentRow() >= 0;
            ui->editProjectButton->setEnabled(selected);
            ui->removeProjectButton->setEnabled(selected);
        });
    };
    connect(ui->clientsTable, &QTableWidget::itemSelectionChanged, this, updateClientActions);
    connect(ui->specialistsTable, &QTableWidget::itemSelectionChanged, this, updateSpecialistActions);
    connect(ui->campaignsTable, &QTableWidget::itemSelectionChanged, this, updateCampaignActions);
    connect(ui->projectsTable, &QTableWidget::itemSelectionChanged, this, updateProjectActions);

    updateClientActions();
    updateSpecialistActions();
    updateCampaignActions();
    updateProjectActions();

    navigateTo(ui->clientsPage, QStringLiteral("Клиенты"));
}


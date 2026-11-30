#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"
#include <QTableWidget>

using namespace MainWindowUtils;
void MainWindow::refreshDashboard()
{
    const auto& clients = agency.getClientManager().getClients();
    const auto& specialists = agency.getSpecialistManager().getSpecialists();
    const auto& campaigns = agency.getCampaignManager().getCampaigns();
    const auto& projects = agency.getProjectManager().getProjects();

    ui->clientsCountLabel->setText(QString::number(clients.size()));
    ui->specialistsCountLabel->setText(QString::number(specialists.size()));
    ui->campaignsCountLabel->setText(QString::number(campaigns.size()));
    ui->projectsCountLabel->setText(QString::number(projects.size()));

    auto* table = ui->recentProjectsTable;
    TableRefreshGuard tableUpdate(table);
    table->setRowCount(0);
    for (const auto& project : projects)
    {
        const int row = table->rowCount();
        table->insertRow(row);
        const auto* campaign = agency.getCampaignManager().findCampaignById(project.getCampaignId());
        const auto* client = campaign ? agency.getClientManager().findClientById(campaign->getClientId()) : nullptr;
        setCell(table, row, 0, fromUtf8(project.getName()), project.getId());
        setCell(table, row, 1, client ? fromUtf8(client->getName()) : QStringLiteral("—"));
        setCell(table, row, 2, projectStatusText(project.getStatus()));
        setCell(table, row, 3, toQDate(project.getPlannedEndDate()).toString(QStringLiteral("dd.MM.yyyy")), -1, toQDate(project.getPlannedEndDate()));
    }
}


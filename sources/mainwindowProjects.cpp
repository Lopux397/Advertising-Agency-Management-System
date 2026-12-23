#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTableWidget>

using namespace MainWindowUtils;
// Обновляет список проектов с учётом введённого фильтра.
void MainWindow::refreshProjects(const QString& filter)
{
    auto* table = ui->projectsTable;
    TableRefreshGuard tableUpdate(table);
    table->setRowCount(0);
    const QString needle = filter.trimmed();
    for (const auto& project : agency.getManagers().projectManager.getProjects())
    {
        const auto* campaign = agency.getManagers().campaignManager.findCampaignById(project.getCampaignId());
        const QString name = fromUtf8(project.getName());
        const QString description = fromUtf8(project.getDescription());
        const QString campaignName = campaign ? fromUtf8(campaign->getName()) : QStringLiteral("—");
        if (!needle.isEmpty() && !name.contains(needle, Qt::CaseInsensitive) && !description.contains(needle, Qt::CaseInsensitive) &&
            !campaignName.contains(needle, Qt::CaseInsensitive))
            continue;

        const int row = table->rowCount();
        table->insertRow(row);
        setCell(table, row, 0, QString::number(project.getId()), project.getId(), project.getId());
        setCell(table, row, 1, name);
        setCell(table, row, 2, campaignName);
        setCell(table, row, 3, toQDate(project.getStartDate()).toString(QStringLiteral("dd.MM.yyyy")), -1, toQDate(project.getStartDate()));
        setCell(table, row, 4, toQDate(project.getPlannedEndDate()).toString(QStringLiteral("dd.MM.yyyy")), -1, toQDate(project.getPlannedEndDate()));
        setCell(table, row, 5, projectStatusText(project.getStatus()));
        setCell(table, row, 6, money(project.calculateTotalCost()), -1, project.calculateTotalCost());
    }
}


// Удаляет выбранный проект после проверки ограничений и связанных задач.
void MainWindow::removeSelectedProject()
{
    requireCurrentPermission(Permission::ManageProjects);
    const int id = selectedId(ui->projectsTable);
    if (id < 0) return;
    if (QMessageBox::question(this, QStringLiteral("Удаление проекта"), QStringLiteral("Удалить выбранный проект вместе со всеми его услугами?"), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    runSafely(QStringLiteral("Удаление проекта"), [this, id]
    {
        agency.getManagers().projectManager.removeProject(id);
        agency.recordAudit(currentSession.getUserId(), "DELETE", "PROJECT", id, "Project removed");
        saveData();
        refreshAll();
    });
}


#include "../headers/reportService.h"

// Формирует сводный отчёт по основным показателям рекламного агентства.
AgencyReport ReportService::buildAgencyReport(const Date& currentDate) const
{
    AgencyReport report;
    report.clientsCount = static_cast<int>(clients.size());
    report.specialistsCount = static_cast<int>(specialists.size());
    report.campaignsCount = static_cast<int>(campaigns.size());
    report.projectsCount = static_cast<int>(projects.size());
    report.tasksCount = static_cast<int>(tasks.size());

    for (const auto& campaign : campaigns)
    {
        if (campaign.getStatus() == CampaignStatus::Active)
            ++report.activeCampaignsCount;
        report.allocatedBudget += campaign.getBudget().getAllocatedAmount();
        report.spentBudget += campaign.getBudget().getSpentAmount();
    }
    report.remainingBudget = report.allocatedBudget - report.spentBudget;

    for (const auto& project : projects)
        if (project.getStatus() == ProjectStatus::InProgress)
            ++report.activeProjectsCount;

    for (const auto& task : tasks)
    {
        if (task.getStatus() == TaskStatus::Completed)
            ++report.completedTasksCount;
        else if (task.getStatus() != TaskStatus::Cancelled)
        {
            ++report.activeTasksCount;
            if (task.isOverdue(currentDate))
                ++report.overdueTasksCount;
        }
    }
    return report;
}

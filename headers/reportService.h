#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"
#include "../headers/task.h"
#include "../headers/campaignExpense.h"

struct AgencyReport
{
    int clientsCount{};
    int specialistsCount{};
    int campaignsCount{};
    int activeCampaignsCount{};
    int projectsCount{};
    int activeProjectsCount{};
    int tasksCount{};
    int activeTasksCount{};
    int completedTasksCount{};
    int overdueTasksCount{};
    double allocatedBudget{};
    double spentBudget{};
    double remainingBudget{};
};

class ReportService
{
private:
    const Collection<Client>& clients;
    const Collection<Specialist>& specialists;
    const Collection<AdvertisingCampaign>& campaigns;
    const Collection<Project>& projects;
    const Collection<Task>& tasks;
public:
    // Сохраняет ссылки на коллекции, по которым формируются сводные отчёты агентства.
    ReportService(const Collection<Client>& clientsTemp, const Collection<Specialist>& specialistsTemp,
                  const Collection<AdvertisingCampaign>& campaignsTemp, const Collection<Project>& projectsTemp,
                  const Collection<Task>& tasksTemp)
        : clients(clientsTemp), specialists(specialistsTemp), campaigns(campaignsTemp), projects(projectsTemp), tasks(tasksTemp) {}

    AgencyReport buildAgencyReport(const Date& currentDate) const;
};

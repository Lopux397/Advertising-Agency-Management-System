#pragma once

#include "../headers/collection.h"
#include "../headers/project.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/specialist.h"
#include "../headers/user.h"
#include "../headers/task.h"
#include "../headers/timeEntry.h"
#include "../headers/projectIntelligenceEngine.h"

class ProjectIntelligenceService
{
private:
    const Collection<Project>& projects;
    const Collection<AdvertisingCampaign>& campaigns;
    const Collection<Specialist>& specialists;
    const Collection<User>& users;
    const Collection<Task>& tasks;
    const Collection<TimeEntry>& timeEntries;

    ProjectIntelligence::ProjectData buildProjectData(int projectId) const;

public:
    // Сохраняет ссылки на коллекции, необходимые для подготовки и анализа данных проекта.
    ProjectIntelligenceService(const Collection<Project>& projectsTemp,
                               const Collection<AdvertisingCampaign>& campaignsTemp,
                               const Collection<Specialist>& specialistsTemp,
                               const Collection<User>& usersTemp,
                               const Collection<Task>& tasksTemp,
                               const Collection<TimeEntry>& timeEntriesTemp)
        : projects(projectsTemp), campaigns(campaignsTemp), specialists(specialistsTemp),
          users(usersTemp), tasks(tasksTemp), timeEntries(timeEntriesTemp) {}

    ProjectIntelligence::Analysis analyzeProject(int projectId, const Date& currentDate) const;
    ProjectIntelligence::SimulationResult simulateProject(int projectId, const Date& currentDate,
                                                           const ProjectIntelligence::Scenario& scenario) const;
};

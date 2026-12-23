#pragma once

#include "../headers/collection.h"
#include "../headers/project.h"
#include "../headers/task.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/specialist.h"
#include "../headers/user.h"
#include "../headers/logger.h"
#include "../headers/projectReadinessChecker.h"

#include <optional>
#include <string_view>
#include <vector>
#include <unordered_set>

class ProjectManager
{
private:
    Collection<Project>& projects;
    const Collection<AdvertisingCampaign>& campaigns;
    const Collection<Specialist>& specialists;
    const Collection<User>& users;
    const Collection<Task>& tasks;
    Logger& logger;
    ProjectReadinessChecker readinessChecker;

    void validateProjectCanStart(const Project& replacement, int projectId);
    void validateProjectTasksCanComplete(int projectId) const;
    void validateProjectCanComplete(const Project& replacement, int projectId) const;
    std::unordered_set<int> validateReplacementServices(const Project& replacement, int projectId) const;
    void validateTaskServiceRelations(int projectId, const std::unordered_set<int>& serviceIds) const;
public:
    // Сохраняет ссылки на коллекции и журнал, необходимые для управления проектами.
    ProjectManager(Collection<Project>& projectsTemp, const Collection<AdvertisingCampaign>& campaignsTemp,
                   const Collection<Specialist>& specialistsTemp, const Collection<User>& usersTemp,
                   const Collection<Task>& tasksTemp, Logger& loggerTemp)
        : projects(projectsTemp), campaigns(campaignsTemp), specialists(specialistsTemp),
          users(usersTemp), tasks(tasksTemp), logger(loggerTemp) {}

    int addProject(Project project);
    void updateProject(int projectId, std::string_view name, std::string_view description);
    void replaceProject(Project replacement);
    void removeProject(int projectId);
    const Project* findProjectById(int projectId) const;
    const Collection<Project>& getProjects() const;
    void setProjectStatus(int projectId, ProjectStatus status);
    void completeProject(int projectId, const Date& actualEndDate);
    void setProjectPeriod(int projectId, const Date& startDate, const Date& plannedEndDate);
    void setProjectActualEndDate(int projectId, std::optional<Date> actualEndDate);
    double calculateProjectCost(int projectId) const;

    void addService(int projectId, ServicePtr service);
    void updateService(int projectId, ServicePtr service);
    void removeService(int projectId, int serviceId);
    const Service* findServiceById(int projectId, int serviceId) const;
    double calculateServiceCost(int projectId, int serviceId) const;

    std::vector<std::string> checkProjectReadiness(int projectId);
    bool isProjectReady(int projectId);

    std::vector<const Project*> findProjectsByStatus(ProjectStatus status) const;
    std::vector<const Project*> findProjectsByCampaign(int campaignId) const;
    void sortProjectsByDeadline();
};

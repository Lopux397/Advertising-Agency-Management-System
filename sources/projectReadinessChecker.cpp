#include "../headers/projectReadinessChecker.h"

#include <unordered_set>

namespace ProjectReadinessUtils
{
bool recordedExpensesExceedBudget(const Budget& budget)
{
    return budget.isOverBudget();
}

bool projectCostsExceedBudget(const Collection<Project>& projects, int campaignId, const Budget& budget)
{
    double totalProjectCost{};
    for (const Project& currentProject : projects)
    {
        if (currentProject.getCampaignId() == campaignId)
            totalProjectCost += currentProject.calculateTotalCost();
    }

    return totalProjectCost > budget.getAllocatedAmount();
}
} // пространство имён ProjectReadinessUtils

const std::vector<std::string>& ProjectReadinessChecker::getIssues() const{ return issues; }

bool ProjectReadinessChecker::isReady() const { return issues.empty(); }

void ProjectReadinessChecker::checkProject(const Project& project,
                                           const Collection<AdvertisingCampaign>& campaigns,
                                           const Collection<Project>& projects,
                                           const Collection<Specialist>& specialists,
                                           const Collection<User>& users,
                                           const Collection<Task>& tasks,
                                           bool checkBudgetLimits)
{
    issues.clear();

    const AdvertisingCampaign* campaign = campaigns.findById(project.getCampaignId());
    if (campaign == nullptr)
        issues.emplace_back("The project's advertising campaign was not found");
    else if (campaign->getStatus() != CampaignStatus::Active)
        issues.emplace_back("The advertising campaign must be active before the project can start");

    if (project.getServices().empty())
        issues.emplace_back("The project contains no services");

    bool hasActiveTasks = false;
    std::unordered_set<int> coveredServiceIds;
    for (const auto& task : tasks)
    {
        if (task.getProjectId() != project.getId() || task.getStatus() == TaskStatus::Cancelled)
            continue;

        if (task.getServiceId())
        {
            if (project.findServiceById(*task.getServiceId()) == nullptr)
                issues.emplace_back("A task refers to a service that does not belong to the project");
            else
                coveredServiceIds.insert(*task.getServiceId());
        }

        if (task.getStatus() == TaskStatus::Completed)
            continue;

        hasActiveTasks = true;
        if (!task.getAssignedSpecialistId())
        {
            issues.emplace_back("A task has no assigned specialist");
            continue;
        }

        const Specialist* specialist = specialists.findById(*task.getAssignedSpecialistId());
        if (specialist == nullptr)
        {
            issues.emplace_back("A task contains a non-existent specialist");
            continue;
        }
        if (!specialist->isActive())
        {
            issues.emplace_back("A task is assigned to an inactive specialist");
            continue;
        }

        const bool hasActiveAccount = !users.findIf([specialistId = specialist->getId()](const User& user)
        {
            return user.isActive() && user.getRole() == Role::Specialist &&
                   user.getSpecialistId() == specialistId;
        }).empty();
        if (!hasActiveAccount)
            issues.emplace_back("The assigned specialist has no active user account");
    }

    if (!hasActiveTasks)
        issues.emplace_back("The project contains no active tasks");

    for (const auto& service : project.getServices())
    {
        if (service && !coveredServiceIds.contains(service->getId()))
            issues.emplace_back("A project service has no associated task");
    }

    if (campaign != nullptr && checkBudgetLimits)
    {
        if (ProjectReadinessUtils::recordedExpensesExceedBudget(campaign->getBudget()))
            issues.emplace_back("Recorded campaign expenses exceed the allocated campaign budget");
        if (ProjectReadinessUtils::projectCostsExceedBudget(projects, project.getCampaignId(), campaign->getBudget()))
            issues.emplace_back("Total costs of the campaign projects exceed the allocated campaign budget");
    }
}

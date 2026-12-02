#include "../headers/projectReadinessChecker.h"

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

void ProjectReadinessChecker::checkProject(const Project& project, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects, const Collection<Specialist>& specialists)
{
    issues.clear();

    const AdvertisingCampaign* campaign =
        campaigns.findById(project.getCampaignId());
    if (campaign == nullptr)
        issues.emplace_back("The project's advertising campaign was not found");

    if (project.getServices().empty())
        issues.emplace_back("The project contains no services");

    for (const auto& service : project.getServices())
    {
        if (service->getSpecialistIds().empty())
        {
            issues.emplace_back("A service has no assigned specialists");
            continue;
        }
        for (int specialistId : service->getSpecialistIds())
            if (specialists.findById(specialistId) == nullptr)
                issues.emplace_back("A service contains a non-existent specialist");
    }

    if (campaign != nullptr)
    {
        if (ProjectReadinessUtils::recordedExpensesExceedBudget(campaign->getBudget()))
            issues.emplace_back("Recorded campaign expenses exceed the allocated campaign budget");
        if (ProjectReadinessUtils::projectCostsExceedBudget(projects, project.getCampaignId(), campaign->getBudget()))
            issues.emplace_back("Total costs of the campaign projects exceed the allocated campaign budget");
    }
}


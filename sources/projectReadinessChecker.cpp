#include "../headers/projectReadinessChecker.h"
#include "../headers/serviceEligibility.h"

#include <unordered_set>

namespace ProjectReadinessUtils
{
// Проверяет, превышают ли зарегистрированные расходы выделенный бюджет кампании.
bool recordedExpensesExceedBudget(const Budget& budget)
{
    return budget.isOverBudget();
}

// Проверяет, превышает ли суммарная стоимость проектов кампании её бюджет.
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

// Возвращает список замечаний, обнаруженных при проверке проекта.
const std::vector<std::string>& ProjectReadinessChecker::getIssues() const{ return issues; }

// Проверяет, пуст ли список замечаний и выполнены ли условия готовности.
bool ProjectReadinessChecker::isReady() const { return issues.empty(); }

// Ищет и возвращает кампания по заданным параметрам.
const AdvertisingCampaign* ProjectReadinessChecker::findCampaign(
    const Project& project, const Collection<AdvertisingCampaign>& campaigns)
{
    const AdvertisingCampaign* campaign = campaigns.findById(project.getCampaignId());
    if (campaign == nullptr)
        issues.emplace_back("The project's advertising campaign was not found");
    else if (campaign->getStatus() != CampaignStatus::Active)
        issues.emplace_back("The advertising campaign must be active before the project can start");
    return campaign;
}

// Проверяет обязательные данные и связи конкретной задачи, добавляя найденные замечания.
void ProjectReadinessChecker::checkTask(
    const Project& project, const Task& task, const Collection<Specialist>& specialists,
    const Collection<User>& users, std::unordered_set<int>& coveredServiceIds, bool& hasActiveTasks)
{
    if (task.getProjectId() != project.getId() || task.getStatus() == TaskStatus::Cancelled)
        return;

    if (task.getServiceId().has_value())
    {
        if (project.findServiceById(*task.getServiceId()) == nullptr)
            issues.emplace_back("A task refers to a service that does not belong to the project");
        else
            coveredServiceIds.insert(*task.getServiceId());
    }

    if (task.getStatus() == TaskStatus::Completed)
        return;

    hasActiveTasks = true;
    if (!task.getAssignedSpecialistId().has_value())
    {
        issues.emplace_back("A task has no assigned specialist");
        return;
    }

    const Specialist* specialist = specialists.findById(*task.getAssignedSpecialistId());
    if (specialist == nullptr)
    {
        issues.emplace_back("A task contains a non-existent specialist");
        return;
    }
    if (!specialist->isActive())
    {
        issues.emplace_back("A task is assigned to an inactive specialist");
        return;
    }

    if (task.getServiceId().has_value())
    {
        if (const Service* service = project.findServiceById(*task.getServiceId());
            service != nullptr && !isSpecialistEligibleForService(*specialist, *service))
            issues.emplace_back("A task is assigned to a specialist who is not qualified for its service");
    }

    if (const bool hasActiveAccount = !users.findIf([specialistId = specialist->getId()](const User& user)
        {
            return user.isActive() && user.getRole() == Role::Specialist &&
                   user.getSpecialistId() == specialistId;
        }).empty(); !hasActiveAccount)
        issues.emplace_back("The assigned specialist has no active user account");
}

// Проверяет набор задач проекта и выявляет незавершённые или некорректно связанные работы.
void ProjectReadinessChecker::checkTasks(
    const Project& project, const Collection<Task>& tasks, const Collection<Specialist>& specialists,
    const Collection<User>& users, std::unordered_set<int>& coveredServiceIds, bool& hasActiveTasks)
{
    for (const auto& task : tasks)
        checkTask(project, task, specialists, users, coveredServiceIds, hasActiveTasks);
}

// Проверяет соблюдение бюджетных ограничений кампании с учётом проектов и расходов.
void ProjectReadinessChecker::checkBudget(
    const Project& project, const AdvertisingCampaign* campaign,
    const Collection<Project>& projects, bool checkBudgetLimits)
{
    if (campaign == nullptr || !checkBudgetLimits)
        return;

    if (ProjectReadinessUtils::recordedExpensesExceedBudget(campaign->getBudget()))
        issues.emplace_back("Recorded campaign expenses exceed the allocated campaign budget");
    if (ProjectReadinessUtils::projectCostsExceedBudget(projects, project.getCampaignId(), campaign->getBudget()))
        issues.emplace_back("Total costs of the campaign projects exceed the allocated campaign budget");
}

// Проверяет обязательные условия готовности проекта и добавляет найденные проблемы в список замечаний.
void ProjectReadinessChecker::checkProject(const Project& project,
                                           const Collection<AdvertisingCampaign>& campaigns,
                                           const Collection<Project>& projects,
                                           const Collection<Specialist>& specialists,
                                           const Collection<User>& users,
                                           const Collection<Task>& tasks,
                                           bool checkBudgetLimits)
{
    issues.clear();
    const AdvertisingCampaign* campaign = findCampaign(project, campaigns);

    if (project.getServices().empty())
        issues.emplace_back("The project contains no services");

    std::unordered_set<int> coveredServiceIds;
    bool hasActiveTasks = false;
    checkTasks(project, tasks, specialists, users, coveredServiceIds, hasActiveTasks);

    if (!hasActiveTasks)
        issues.emplace_back("The project contains no active tasks");

    for (const auto& service : project.getServices())
    {
        if (service && !coveredServiceIds.contains(service->getId()))
            issues.emplace_back("A project service has no associated task");
    }

    checkBudget(project, campaign, projects, checkBudgetLimits);
}

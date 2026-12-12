#include "../headers/projectIntelligenceEngine.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <ranges>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace ProjectIntelligence
{
namespace
{
bool isActiveTask(TaskState status) noexcept
{
    return status != TaskState::Completed && status != TaskState::Cancelled;
}

std::int64_t saturatingAdd(std::int64_t value, std::int64_t increment) noexcept
{
    if (increment > 0 && value > std::numeric_limits<std::int64_t>::max() - increment)
        return std::numeric_limits<std::int64_t>::max();
    if (increment < 0 && value < std::numeric_limits<std::int64_t>::min() - increment)
        return std::numeric_limits<std::int64_t>::min();
    return value + increment;
}

std::int64_t remainingTaskMinutes(const TaskData& task) noexcept
{
    const std::int64_t remaining = static_cast<std::int64_t>(task.estimatedMinutes) -
                                   static_cast<std::int64_t>(task.recordedMinutes);
    return std::max<std::int64_t>(0, remaining);
}

std::int64_t safeDayDifference(std::int64_t laterDay, std::int64_t earlierDay) noexcept
{
    if (earlierDay < 0 && laterDay > std::numeric_limits<std::int64_t>::max() + earlierDay)
        return std::numeric_limits<std::int64_t>::max();
    if (earlierDay > 0 && laterDay < std::numeric_limits<std::int64_t>::min() + earlierDay)
        return std::numeric_limits<std::int64_t>::min();
    return laterDay - earlierDay;
}

int clampScore(double value) noexcept
{
    if (!std::isfinite(value))
        return 100;
    return static_cast<int>(std::lround(std::clamp(value, 0.0, 100.0)));
}

int roundedNonNegativeInt(double value) noexcept
{
    if (!std::isfinite(value))
        return value > 0.0 ? std::numeric_limits<int>::max() : 0;
    if (value <= 0.0)
        return 0;
    if (value >= static_cast<double>(std::numeric_limits<int>::max()))
        return std::numeric_limits<int>::max();
    return static_cast<int>(std::lround(value));
}

RiskLevel riskLevelFor(int score) noexcept
{
    if (score >= 75) return RiskLevel::Critical;
    if (score >= 50) return RiskLevel::High;
    if (score >= 25) return RiskLevel::Moderate;
    return RiskLevel::Low;
}

double utilizationRisk(double utilization) noexcept
{
    if (utilization < 80.0)
        return 0.0;
    if (utilization < 100.0)
        return (utilization - 80.0) * 1.5;
    if (utilization < 125.0)
        return 30.0 + (utilization - 100.0) * 2.8;
    return 100.0;
}

double budgetRisk(double pressurePercent) noexcept
{
    if (pressurePercent <= 60.0)
        return 0.0;
    if (pressurePercent <= 75.0)
        return (pressurePercent - 60.0) * (35.0 / 15.0);
    if (pressurePercent <= 90.0)
        return 35.0 + (pressurePercent - 75.0) * (35.0 / 15.0);
    if (pressurePercent <= 100.0)
        return 70.0 + (pressurePercent - 90.0) * 3.0;
    return 100.0;
}

std::int64_t safeAddDays(std::int64_t day, int offset)
{
    if (offset > 0 && day > std::numeric_limits<std::int64_t>::max() - offset)
        return std::numeric_limits<std::int64_t>::max();
    if (offset < 0 && day < std::numeric_limits<std::int64_t>::min() - offset)
        return std::numeric_limits<std::int64_t>::min();
    return day + offset;
}

int projectWindowWeeks(const ProjectData& project, std::int64_t endDay, std::int64_t currentDay) noexcept
{
    const std::int64_t effectiveStart = std::max(project.startDay, currentDay);
    if (endDay < effectiveStart)
        return 1;

    const std::int64_t durationDays = saturatingAdd(safeDayDifference(endDay, effectiveStart), 1);
    const std::int64_t weeks = durationDays / 7 + (durationDays % 7 == 0 ? 0 : 1);
    return static_cast<int>(std::clamp<std::int64_t>(weeks, 1, std::numeric_limits<int>::max()));
}

const SpecialistData* findSpecialist(const ProjectData& project, int specialistId)
{
    const auto it = std::ranges::find(project.specialists, specialistId, &SpecialistData::id);
    return it == project.specialists.end() ? nullptr : &*it;
}

const ServiceData* findService(const ProjectData& project, int serviceId)
{
    const auto it = std::ranges::find(project.services, serviceId, &ServiceData::id);
    return it == project.services.end() ? nullptr : &*it;
}

std::string specialistName(const ProjectData& project, const std::optional<int>& specialistId)
{
    if (!specialistId)
        return "Не назначен";
    const SpecialistData* specialist = findSpecialist(project, *specialistId);
    if (specialist == nullptr)
        return "Специалист не найден";
    return specialist->name;
}

bool isSpecialistAvailable(const SpecialistData& specialist, const Scenario& scenario) noexcept
{
    return specialist.active && specialist.hasActiveAccount && specialist.weeklyCapacityMinutes > 0 &&
           (!scenario.unavailableSpecialistId || *scenario.unavailableSpecialistId != specialist.id);
}

bool isEligibleForService(const SpecialistData& specialist, const ServiceData& service)
{
    const bool legacyAssignment = std::ranges::find(service.eligibleSpecialistIds, specialist.id) !=
                                  service.eligibleSpecialistIds.end();

    switch (service.type)
    {
    case ServiceType::Design: return legacyAssignment || specialist.specialization == SpecialistType::Designer;
    case ServiceType::Promotion: return legacyAssignment || specialist.specialization == SpecialistType::Marketer;
    case ServiceType::Copywriting: return legacyAssignment || specialist.specialization == SpecialistType::Copywriter;
    case ServiceType::Unknown: return legacyAssignment;
    }
    return legacyAssignment;
}

void addRecommendation(Analysis& result, const std::string& recommendation)
{
    if (!recommendation.empty() &&
        std::ranges::find(result.recommendations, recommendation) == result.recommendations.end())
        result.recommendations.push_back(recommendation);
}

void addRisk(Analysis& result, RiskCategory category, int severity,
             std::string title, std::string details, std::string recommendation)
{
    if (severity <= 0)
        return;

    result.riskFactors.push_back({category, clampScore(severity), std::move(title),
                                  std::move(details), recommendation});
    addRecommendation(result, recommendation);
}

std::unordered_map<int, std::int64_t> calculateAgencyLoads(const ProjectData& project,
                                                           std::int64_t endDay,
                                                           const Scenario& scenario)
{
    std::unordered_map<int, std::int64_t> loads;
    for (const TaskData& task : project.tasks)
    {
        if (!isActiveTask(task.status) || !task.assignedSpecialistId || task.startDay > endDay)
            continue;

        const SpecialistData* specialist = findSpecialist(project, *task.assignedSpecialistId);
        if (specialist == nullptr || !isSpecialistAvailable(*specialist, scenario))
            continue;

        std::int64_t& specialistLoad = loads[*task.assignedSpecialistId];
        specialistLoad = saturatingAdd(specialistLoad, remainingTaskMinutes(task));
    }

    return loads;
}

std::vector<AssignmentSuggestion> buildAssignmentSuggestions(const ProjectData& project,
                                                             std::int64_t currentDay,
                                                             std::int64_t endDay,
                                                             const Scenario& scenario)
{
    std::vector<AssignmentSuggestion> suggestions;
    if (project.status == ProjectState::Completed || project.status == ProjectState::Suspended)
        return suggestions;

    const int weeks = projectWindowWeeks(project, endDay, currentDay);
    auto loads = calculateAgencyLoads(project, endDay, scenario);

    std::vector<const TaskData*> projectTasks;
    for (const TaskData& task : project.tasks)
    {
        if (task.projectId == project.id && isActiveTask(task.status) && task.serviceId &&
            remainingTaskMinutes(task) > 0)
            projectTasks.push_back(&task);
    }

    std::ranges::sort(projectTasks, [](const TaskData* first, const TaskData* second)
    {
        if (first->priority != second->priority)
            return std::to_underlying(first->priority) > std::to_underlying(second->priority);
        if (first->dueDay != second->dueDay)
            return first->dueDay < second->dueDay;
        return first->id < second->id;
    });

    for (const TaskData* task : projectTasks)
    {
        const ServiceData* service = findService(project, *task->serviceId);
        if (service == nullptr)
            continue;

        const SpecialistData* currentSpecialist = task->assignedSpecialistId
            ? findSpecialist(project, *task->assignedSpecialistId) : nullptr;
        const bool currentSpecialistAvailable = currentSpecialist != nullptr &&
            isSpecialistAvailable(*currentSpecialist, scenario);
        const bool currentAssignmentValid = currentSpecialistAvailable &&
            isEligibleForService(*currentSpecialist, *service);
        const std::int64_t currentLoad = currentSpecialistAvailable
            ? (loads.contains(currentSpecialist->id) ? loads.at(currentSpecialist->id) : 0)
            : 0;
        const double capacityFactor = (100.0 - scenario.capacityReductionPercent) / 100.0;
        const double currentCapacity = currentSpecialistAvailable
            ? static_cast<double>(currentSpecialist->weeklyCapacityMinutes) * weeks * capacityFactor
            : 0.0;
        const double currentUtilization = currentCapacity > 0.0
            ? 100.0 * static_cast<double>(currentLoad) / currentCapacity
            : currentSpecialistAvailable || task->assignedSpecialistId ? 100.0 : 0.0;

        if (currentAssignmentValid && currentUtilization < 100.0)
            continue;

        const SpecialistData* bestCandidate = nullptr;
        double bestUtilization = std::numeric_limits<double>::max();
        for (const SpecialistData& candidate : project.specialists)
        {
            if (candidate.id == task->assignedSpecialistId.value_or(-1) ||
                !isSpecialistAvailable(candidate, scenario) || !isEligibleForService(candidate, *service))
                continue;

            const double availableCapacity = static_cast<double>(candidate.weeklyCapacityMinutes) *
                weeks * capacityFactor;
            if (availableCapacity <= 0.0)
                continue;

            const std::int64_t existingLoad = loads.contains(candidate.id) ? loads.at(candidate.id) : 0;
            const double projectedLoad = static_cast<double>(saturatingAdd(
                existingLoad, remainingTaskMinutes(*task)));
            const double projectedUtilization = 100.0 * projectedLoad / availableCapacity;

            if (projectedUtilization < bestUtilization)
            {
                bestUtilization = projectedUtilization;
                bestCandidate = &candidate;
            }
        }

        if (bestCandidate == nullptr)
            continue;
        if (currentAssignmentValid && bestUtilization + 10.0 >= currentUtilization)
            continue;

        std::string reason;
        if (!task->assignedSpecialistId)
            reason = "У задачи не назначен исполнитель";
        else if (!currentSpecialistAvailable)
            reason = "Текущий исполнитель недоступен или не имеет активной учётной записи";
        else if (!currentAssignmentValid)
            reason = "Специализация текущего исполнителя не соответствует типу услуги";
        else
            reason = "Перегрузка текущего исполнителя; новый исполнитель будет загружен на " +
                std::to_string(roundedNonNegativeInt(bestUtilization)) + "%";

        suggestions.push_back({task->id, bestCandidate->id, task->assignedSpecialistId,
            task->title, specialistName(project, task->assignedSpecialistId), bestCandidate->name,
            std::move(reason), currentUtilization, bestUtilization});

        const std::int64_t taskMinutes = remainingTaskMinutes(*task);
        if (currentSpecialistAvailable)
        {
            std::int64_t& currentLoadValue = loads[currentSpecialist->id];
            currentLoadValue = std::max<std::int64_t>(0, currentLoadValue - taskMinutes);
        }
        std::int64_t& candidateLoad = loads[bestCandidate->id];
        candidateLoad = saturatingAdd(candidateLoad, taskMinutes);
    }

    return suggestions;
}

void validateScenario(const ProjectData& project, const Scenario& scenario)
{
    if (scenario.deadlineChangeDays < -3650 || scenario.deadlineChangeDays > 3650)
        throw std::invalid_argument("Deadline change must be between -3650 and 3650 days");
    if (!std::isfinite(scenario.budgetReductionPercent) ||
        scenario.budgetReductionPercent < 0.0 || scenario.budgetReductionPercent > 100.0)
        throw std::invalid_argument("Budget reduction must be between 0 and 100 percent");
    if (!std::isfinite(scenario.capacityReductionPercent) ||
        scenario.capacityReductionPercent < 0.0 || scenario.capacityReductionPercent > 100.0)
        throw std::invalid_argument("Capacity reduction must be between 0 and 100 percent");
    if (scenario.unavailableSpecialistId &&
        (*scenario.unavailableSpecialistId <= 0 ||
         findSpecialist(project, *scenario.unavailableSpecialistId) == nullptr))
        throw std::invalid_argument("The unavailable specialist must exist in the project data");
}
} // анонимное пространство имён

Analysis Engine::analyze(const ProjectData& project, std::int64_t currentDay, const Scenario& scenario)
{
    validateScenario(project, scenario);

    Analysis result;
    result.projectId = project.id;
    result.projectName = project.name;
    const std::int64_t effectiveEndDay = safeAddDays(project.plannedEndDay, scenario.deadlineChangeDays);
    result.daysUntilDeadline = static_cast<int>(std::clamp<std::int64_t>(
        safeDayDifference(effectiveEndDay, currentDay),
        std::numeric_limits<int>::min(), std::numeric_limits<int>::max()));

    int activeProjectTaskCount{};
    int deadlineMismatchCount{};
    int timeOverrunTaskCount{};
    int unassignedTaskCount{};
    int overdueTaskCount{};
    int blockedTaskCount{};
    int completedTaskCount{};
    std::int64_t remainingMinutes{};

    for (const TaskData& task : project.tasks)
    {
        if (task.projectId != project.id)
            continue;
        if (task.status == TaskState::Cancelled)
            continue;
        if (task.recordedMinutes > task.estimatedMinutes)
            ++timeOverrunTaskCount;
        if (task.status == TaskState::Completed)
        {
            ++completedTaskCount;
            continue;
        }

        ++activeProjectTaskCount;
        remainingMinutes = saturatingAdd(remainingMinutes, remainingTaskMinutes(task));
        if (task.dueDay < currentDay)
            ++overdueTaskCount;
        if (task.status == TaskState::Blocked)
            ++blockedTaskCount;
        if (task.dueDay > effectiveEndDay)
            ++deadlineMismatchCount;

        const SpecialistData* specialist = task.assignedSpecialistId
            ? findSpecialist(project, *task.assignedSpecialistId) : nullptr;
        if (specialist == nullptr || !isSpecialistAvailable(*specialist, scenario))
            ++unassignedTaskCount;
    }

    result.activeTaskCount = activeProjectTaskCount;
    result.completedTaskCount = completedTaskCount;
    result.overdueTaskCount = overdueTaskCount;
    result.blockedTaskCount = blockedTaskCount;
    result.unassignedTaskCount = unassignedTaskCount;
    result.timeOverrunTaskCount = timeOverrunTaskCount;
    result.remainingEstimatedMinutes = static_cast<int>(std::min<std::int64_t>(
        remainingMinutes, std::numeric_limits<int>::max()));

    const int totalTasks = activeProjectTaskCount + completedTaskCount;
    if (totalTasks > 0)
        result.completionPercent = static_cast<int>(std::lround(100.0 * completedTaskCount / totalTasks));

    if (project.status == ProjectState::Completed)
    {
        result.riskScore = 0;
        result.riskLevel = RiskLevel::Low;
        result.completionPercent = 100;
        addRecommendation(result, "Проект завершён. Новых управленческих действий не требуется.");
        return result;
    }

    const int weeks = projectWindowWeeks(project, effectiveEndDay, currentDay);
    const auto agencyLoads = calculateAgencyLoads(project, effectiveEndDay, scenario);
    double maxUtilization{};
    for (const SpecialistData& specialist : project.specialists)
    {
        if (!isSpecialistAvailable(specialist, scenario))
            continue;

        const double capacity = static_cast<double>(specialist.weeklyCapacityMinutes) * weeks *
            (100.0 - scenario.capacityReductionPercent) / 100.0;
        const std::int64_t load = agencyLoads.contains(specialist.id) ? agencyLoads.at(specialist.id) : 0;
        const double utilization = capacity > 0.0
            ? 100.0 * static_cast<double>(load) / capacity
            : load > 0 ? 100.0 : 0.0;
        if (utilization >= 100.0)
            ++result.overloadedSpecialistCount;
        maxUtilization = std::max(maxUtilization, utilization);
    }

    const double overdueRatio = activeProjectTaskCount > 0
        ? 100.0 * overdueTaskCount / activeProjectTaskCount : 0.0;
    const double blockedRatio = activeProjectTaskCount > 0
        ? 100.0 * blockedTaskCount / activeProjectTaskCount : 0.0;
    const double unassignedRatio = activeProjectTaskCount > 0
        ? 100.0 * unassignedTaskCount / activeProjectTaskCount : 0.0;
    const double deadlineMismatchRatio = activeProjectTaskCount > 0
        ? 100.0 * deadlineMismatchCount / activeProjectTaskCount : 0.0;

    double deadlinePressure{};
    if (activeProjectTaskCount > 0)
    {
        if (result.daysUntilDeadline < 0) deadlinePressure = 100.0;
        else if (result.daysUntilDeadline <= 2) deadlinePressure = 90.0;
        else if (result.daysUntilDeadline <= 7) deadlinePressure = 75.0;
        else if (result.daysUntilDeadline <= 14) deadlinePressure = 55.0;
        else if (result.daysUntilDeadline <= 30) deadlinePressure = 35.0;
        else if (result.daysUntilDeadline <= 60) deadlinePressure = 15.0;
    }

    const double timeOverrunRatio = totalTasks > 0
        ? 100.0 * timeOverrunTaskCount / totalTasks : 0.0;
    const double scheduleRisk = std::max({overdueRatio, deadlinePressure,
        deadlineMismatchRatio * 0.85, blockedRatio * 0.75, timeOverrunRatio * 0.70});
    const double workloadRisk = std::max(unassignedRatio, utilizationRisk(maxUtilization));

    const double adjustedBudget = project.campaignBudget *
        ((100.0 - scenario.budgetReductionPercent) / 100.0);
    double actualBudgetPressure{};
    double plannedBudgetPressure{};
    if (adjustedBudget <= 0.0)
    {
        actualBudgetPressure = project.campaignSpent > 0.0 ? 150.0 : 0.0;
        plannedBudgetPressure = project.campaignProjectsCost > 0.0 ? 150.0 : 0.0;
    }
    else
    {
        actualBudgetPressure = 100.0 * (project.campaignSpent / adjustedBudget);
        plannedBudgetPressure = 100.0 * (project.campaignProjectsCost / adjustedBudget);
    }
    result.budgetPressurePercent = std::max(actualBudgetPressure, plannedBudgetPressure);
    const double financialRisk = budgetRisk(result.budgetPressurePercent);

    double executionRisk = std::min(100.0, static_cast<double>(project.readinessIssues.size()) * 14.0);
    if (!project.campaignExists)
        executionRisk = std::max(executionRisk, 75.0);
    else if (!project.campaignActive)
        executionRisk = std::max(executionRisk, 45.0);
    if (project.status == ProjectState::Suspended)
        executionRisk = std::max(executionRisk, 70.0);
    if (activeProjectTaskCount == 0 && completedTaskCount == 0)
        executionRisk = std::max(executionRisk, 35.0);

    const double combinedScore = scheduleRisk * 0.35 + workloadRisk * 0.30 +
                                 financialRisk * 0.25 + executionRisk * 0.10;
    result.riskScore = clampScore(combinedScore);
    result.riskLevel = riskLevelFor(result.riskScore);

    if (overdueTaskCount > 0)
    {
        const int severity = clampScore(overdueRatio + (result.daysUntilDeadline < 0 ? 30.0 : 0.0));
        addRisk(result, RiskCategory::Schedule, severity,
            "Просроченные задачи",
            "Есть просроченные незавершённые задачи: " + std::to_string(overdueTaskCount) + ".",
            "Пересмотреть сроки просроченных задач и устранить причины задержки.");
    }
    if (deadlinePressure >= 35.0)
    {
        addRisk(result, RiskCategory::Schedule, clampScore(deadlinePressure),
            "Приближается срок завершения проекта",
            "До планового завершения осталось дней: " + std::to_string(result.daysUntilDeadline) + ".",
            "Проверить оставшийся объём работ и согласовать реалистичный график завершения.");
    }
    if (deadlineMismatchCount > 0)
    {
        addRisk(result, RiskCategory::Schedule, clampScore(deadlineMismatchRatio),
            "Задачи выходят за срок проекта",
            "Срок выполнения задач позже плановой даты завершения проекта: " +
                std::to_string(deadlineMismatchCount) + ".",
            "Скорректировать сроки задач или плановую дату завершения проекта.");
    }
    if (blockedTaskCount > 0)
    {
        addRisk(result, RiskCategory::Schedule, clampScore(blockedRatio),
            "Заблокированные задачи",
            "Заблокировано задач: " + std::to_string(blockedTaskCount) + ".",
            "Определить причины блокировки и назначить ответственных за их устранение.");
    }
    if (unassignedTaskCount > 0)
    {
        addRisk(result, RiskCategory::Workload, clampScore(unassignedRatio),
            "Есть задачи без доступного исполнителя",
            "Не назначено или недоступно исполнителей для задач: " +
                std::to_string(unassignedTaskCount) + ".",
            "Назначить задачи активным специалистам с подходящей специализацией.");
    }
    if (timeOverrunTaskCount > 0)
    {
        addRisk(result, RiskCategory::Schedule, clampScore(45.0 + timeOverrunRatio * 0.45),
            "Превышена оценка трудозатрат",
            "Фактическое время превысило первоначальную оценку по задачам: " +
                std::to_string(timeOverrunTaskCount) + ".",
            "Пересмотреть оценки оставшихся работ и выяснить причины превышения времени.");
    }
    if (result.overloadedSpecialistCount > 0)
    {
        addRisk(result, RiskCategory::Workload, clampScore(utilizationRisk(maxUtilization)),
            "Перегрузка специалистов",
            "Количество перегруженных специалистов: " + std::to_string(result.overloadedSpecialistCount) +
                ". Максимальная расчётная загрузка: " +
                std::to_string(roundedNonNegativeInt(maxUtilization)) + "%.",
            "Перераспределить часть задач между доступными специалистами с подходящей специализацией.");
    }
    if (result.budgetPressurePercent >= 75.0)
    {
        addRisk(result, RiskCategory::Budget, clampScore(financialRisk),
            "Высокая нагрузка на бюджет",
            "Расходы или стоимость проектов составляют " +
                std::to_string(roundedNonNegativeInt(result.budgetPressurePercent)) +
                "% выделенного бюджета кампании.",
            "Проверить плановые затраты и фактические расходы до принятия новых обязательств.");
    }
    if (!project.campaignExists || !project.campaignActive)
    {
        addRisk(result, RiskCategory::Execution, project.campaignExists ? 45 : 75,
            "Кампания недоступна для выполнения проекта",
            project.campaignExists ? "Связанная рекламная кампания не активна."
                                   : "Связанная рекламная кампания не найдена.",
            "Проверить состояние рекламной кампании и её связь с проектом.");
    }
    if (project.status == ProjectState::Suspended)
    {
        addRisk(result, RiskCategory::Execution, 70,
            "Проект приостановлен", "Проект находится в приостановленном состоянии.",
            "Проверить причину приостановки и определить условия возобновления работ.");
    }
    if (activeProjectTaskCount == 0 && completedTaskCount == 0)
    {
        addRisk(result, RiskCategory::Execution, 35,
            "В проекте нет активных задач", "Не найдено ни одной незавершённой задачи.",
            "Сформировать план работ и добавить задачи перед запуском проекта.");
    }

    for (const std::string& issue : project.readinessIssues)
    {
        if (issue.find("budget") != std::string::npos || issue.find("Budget") != std::string::npos)
            addRisk(result, RiskCategory::Budget, 70, "Проверка готовности выявила проблему с бюджетом",
                    issue, "Проверить бюджет кампании и плановые затраты проектов.");
        else if (issue.find("specialist") != std::string::npos || issue.find("Specialist") != std::string::npos)
            addRisk(result, RiskCategory::Workload, 65, "Проверка готовности выявила проблему с исполнителем",
                    issue, "Проверить назначение специалиста и состояние его учётной записи.");
        else
            addRisk(result, RiskCategory::Execution, 35, "Проверка готовности выявила замечание",
                    issue, "Устранить замечания проверки готовности перед запуском проекта.");
    }

    if (result.riskFactors.empty())
        addRecommendation(result, "Критичных отклонений не выявлено. Продолжайте контролировать сроки и загрузку команды.");

    std::ranges::sort(result.riskFactors, [](const RiskFactor& first, const RiskFactor& second)
    {
        if (first.severity != second.severity)
            return first.severity > second.severity;
        return std::to_underlying(first.category) < std::to_underlying(second.category);
    });

    result.assignmentSuggestions = buildAssignmentSuggestions(project, currentDay, effectiveEndDay, scenario);
    return result;
}

SimulationResult Engine::simulate(const ProjectData& project, std::int64_t currentDay,
                                  const Scenario& scenario)
{
    const Analysis baseline = analyze(project, currentDay);
    Analysis simulated = analyze(project, currentDay, scenario);
    return {baseline.riskScore, simulated.riskScore,
            simulated.riskScore - baseline.riskScore,
            baseline.riskLevel, simulated.riskLevel, std::move(simulated)};
}

const char* riskLevelName(RiskLevel level) noexcept
{
    switch (level)
    {
    case RiskLevel::Low: return "Низкий";
    case RiskLevel::Moderate: return "Умеренный";
    case RiskLevel::High: return "Высокий";
    case RiskLevel::Critical: return "Критический";
    }
    return "Неизвестно";
}

const char* riskCategoryName(RiskCategory category) noexcept
{
    switch (category)
    {
    case RiskCategory::Schedule: return "Сроки";
    case RiskCategory::Workload: return "Команда";
    case RiskCategory::Budget: return "Бюджет";
    case RiskCategory::Execution: return "Выполнение";
    }
    return "Другое";
}
} // namespace ProjectIntelligence

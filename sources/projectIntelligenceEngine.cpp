#include "../headers/projectIntelligenceEngine.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <limits>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace ProjectIntelligence
{
namespace
{
// Проверяет, является ли задача незавершённой и неотменённой.
bool isActiveTask(TaskState status) noexcept
{
    return status != TaskState::Completed && status != TaskState::Cancelled;
}

// Складывает целые числа с защитой от переполнения диапазона типа.
std::int64_t saturatingAdd(std::int64_t value, std::int64_t increment) noexcept
{
    if (increment > 0 && value > std::numeric_limits<std::int64_t>::max() - increment)
        return std::numeric_limits<std::int64_t>::max();
    if (increment < 0 && value < std::numeric_limits<std::int64_t>::min() - increment)
        return std::numeric_limits<std::int64_t>::min();
    return value + increment;
}

// Вычисляет оставшееся время задачи с учётом уже зарегистрированных трудозатрат.
std::int64_t remainingTaskMinutes(const TaskData& task) noexcept
{
    const std::int64_t remaining = static_cast<std::int64_t>(task.estimatedMinutes) -
                                   static_cast<std::int64_t>(task.recordedMinutes);
    return std::max<std::int64_t>(0, remaining);
}

// Вычисляет разницу между днями с защитой от переполнения целочисленного диапазона.
std::int64_t safeDayDifference(std::int64_t laterDay, std::int64_t earlierDay) noexcept
{
    if (earlierDay < 0 && laterDay > std::numeric_limits<std::int64_t>::max() + earlierDay)
        return std::numeric_limits<std::int64_t>::max();
    if (earlierDay > 0 && laterDay < std::numeric_limits<std::int64_t>::min() + earlierDay)
        return std::numeric_limits<std::int64_t>::min();
    return laterDay - earlierDay;
}

// Ограничивает числовую оценку диапазоном от 0 до 100 и обрабатывает некорректные значения.
int clampScore(double value) noexcept
{
    if (!std::isfinite(value))
        return 100;
    return static_cast<int>(std::lround(std::clamp(value, 0.0, 100.0)));
}

// Преобразует число в неотрицательное целое значение с округлением и проверкой границ типа.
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

// Определяет категорию риска по рассчитанному индексу.
RiskLevel riskLevelFor(int score) noexcept
{
    using enum RiskLevel;
    if (score >= 75) return Critical;
    if (score >= 50) return High;
    if (score >= 25) return Moderate;
    return Low;
}

// Рассчитывает риск, связанный с процентом загрузки специалиста.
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

// Рассчитывает риск превышения или чрезмерного использования бюджета.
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

// Добавляет смещение в днях с защитой от целочисленного переполнения.
std::int64_t safeAddDays(std::int64_t day, int offset)
{
    if (offset > 0 && day > std::numeric_limits<std::int64_t>::max() - offset)
        return std::numeric_limits<std::int64_t>::max();
    if (offset < 0 && day < std::numeric_limits<std::int64_t>::min() - offset)
        return std::numeric_limits<std::int64_t>::min();
    return day + offset;
}

// Определяет продолжительность рабочего окна проекта в неделях.
int projectWindowWeeks(const ProjectData& project, std::int64_t endDay, std::int64_t currentDay) noexcept
{
    const std::int64_t effectiveStart = std::max(project.startDay, currentDay);
    if (endDay < effectiveStart)
        return 1;

    const std::int64_t durationDays = saturatingAdd(safeDayDifference(endDay, effectiveStart), 1);
    const std::int64_t weeks = durationDays / 7 + (durationDays % 7 == 0 ? 0 : 1);
    return static_cast<int>(std::clamp<std::int64_t>(weeks, 1, std::numeric_limits<int>::max()));
}

// Находит специалиста в данных проекта по идентификатору.
const SpecialistData* findSpecialist(const ProjectData& project, int specialistId)
{
    const auto it = std::ranges::find(project.specialists, specialistId, &SpecialistData::id);
    return it == project.specialists.end() ? nullptr : std::to_address(it);
}

// Находит услугу проекта по идентификатору.
const ServiceData* findService(const ProjectData& project, int serviceId)
{
    const auto it = std::ranges::find(project.services, serviceId, &ServiceData::id);
    return it == project.services.end() ? nullptr : std::to_address(it);
}

// Возвращает имя специалиста по идентификатору или поясняющий текст, если специалист не найден.
std::string specialistName(const ProjectData& project, const std::optional<int>& specialistId)
{
    if (!specialistId.has_value())
        return "Не назначен";
    const SpecialistData* specialist = findSpecialist(project, *specialistId);
    if (specialist == nullptr)
        return "Специалист не найден";
    return specialist->name;
}

// Проверяет активность специалиста, наличие учётной записи, рабочую ёмкость и доступность в сценарии.
bool isSpecialistAvailable(const SpecialistData& specialist, const Scenario& scenario) noexcept
{
    return specialist.active && specialist.hasActiveAccount && specialist.weeklyCapacityMinutes > 0 &&
           (!scenario.unavailableSpecialistId.has_value() ||
            *scenario.unavailableSpecialistId != specialist.id);
}

// Проверяет, соответствует ли специализация специалиста типу услуги.
bool isEligibleForService(const SpecialistData& specialist, const ServiceData& service)
{
    using enum ServiceType;
    using enum SpecialistType;

    const bool legacyAssignment = std::ranges::find(service.eligibleSpecialistIds, specialist.id) !=
                                  service.eligibleSpecialistIds.end();

    switch (service.type)
    {
    case Design: return legacyAssignment || specialist.specialization == Designer;
    case Promotion: return legacyAssignment || specialist.specialization == Marketer;
    case Copywriting: return legacyAssignment || specialist.specialization == Copywriter;
    case Unknown: return legacyAssignment;
    }
    return legacyAssignment;
}

// Добавляет непустую рекомендацию в результат, не допуская повторов.
void addRecommendation(Analysis& result, const std::string& recommendation)
{
    if (!recommendation.empty() &&
        std::ranges::find(result.recommendations, recommendation) == result.recommendations.end())
        result.recommendations.emplace_back(recommendation);
}

// Добавляет в результат фактор риска с категорией, серьёзностью, описанием и рекомендацией.
void addRisk(Analysis& result, RiskCategory category, int severity,
             std::string title, std::string details, const std::string& recommendation)
{
    if (severity <= 0)
        return;

    result.riskFactors.emplace_back(category, clampScore(severity), std::move(title),
                                    std::move(details), recommendation);
    addRecommendation(result, recommendation);
}

// Рассчитывает текущую и предполагаемую загрузку специалистов по незавершённым задачам.
std::unordered_map<int, std::int64_t> calculateAgencyLoads(const ProjectData& project,
                                                           std::int64_t endDay,
                                                           const Scenario& scenario)
{
    std::unordered_map<int, std::int64_t> loads;
    for (const TaskData& task : project.tasks)
    {
        if (!isActiveTask(task.status) || !task.assignedSpecialistId.has_value() || task.startDay > endDay)
            continue;

        if (const SpecialistData* specialist = findSpecialist(project, *task.assignedSpecialistId);
            specialist == nullptr || !isSpecialistAvailable(*specialist, scenario))
            continue;

        std::int64_t& specialistLoad = loads[*task.assignedSpecialistId];
        specialistLoad = saturatingAdd(specialistLoad, remainingTaskMinutes(task));
    }

    return loads;
}

struct CurrentAssignment
{
    const SpecialistData* specialist{};
    bool available{};
    bool valid{};
    double utilizationPercent{};
};

// Проверяет текущее назначение исполнителя и определяет, требуется ли подобрать замену.
CurrentAssignment inspectCurrentAssignment(const ProjectData& project, const TaskData& task,
                                           const ServiceData& service,
                                           const std::unordered_map<int, std::int64_t>& loads,
                                           const Scenario& scenario, int weeks, double capacityFactor)
{
    CurrentAssignment result;
    if (task.assignedSpecialistId.has_value())
        result.specialist = findSpecialist(project, *task.assignedSpecialistId);

    result.available = result.specialist != nullptr &&
        isSpecialistAvailable(*result.specialist, scenario);
    result.valid = result.available && isEligibleForService(*result.specialist, service);

    if (!result.available)
    {
        result.utilizationPercent = task.assignedSpecialistId.has_value() ? 100.0 : 0.0;
        return result;
    }

    const auto load = loads.find(result.specialist->id);
    const std::int64_t currentLoad = load == loads.end() ? 0 : load->second;
    if (const double currentCapacity = static_cast<double>(result.specialist->weeklyCapacityMinutes) *
        weeks * capacityFactor; currentCapacity > 0.0)
        result.utilizationPercent = 100.0 * static_cast<double>(currentLoad) / currentCapacity;
    else
        result.utilizationPercent = 100.0;

    return result;
}

struct CandidateSelection
{
    const SpecialistData* specialist{};
    double utilizationPercent{std::numeric_limits<double>::max()};
};

// Подбирает подходящего специалиста с учётом специализации, доступности и ожидаемой загрузки.
CandidateSelection findBestCandidate(const ProjectData& project, const TaskData& task,
                                     const ServiceData& service,
                                     const std::unordered_map<int, std::int64_t>& loads,
                                     const Scenario& scenario, int weeks, double capacityFactor)
{
    CandidateSelection result;
    for (const SpecialistData& candidate : project.specialists)
    {
        if (candidate.id == task.assignedSpecialistId.value_or(-1) ||
            !isSpecialistAvailable(candidate, scenario) || !isEligibleForService(candidate, service))
            continue;

        const double availableCapacity = static_cast<double>(candidate.weeklyCapacityMinutes) *
            weeks * capacityFactor;
        if (availableCapacity <= 0.0)
            continue;

        const auto load = loads.find(candidate.id);
        const std::int64_t existingLoad = load == loads.end() ? 0 : load->second;
        const auto projectedLoad = static_cast<double>(saturatingAdd(
            existingLoad, remainingTaskMinutes(task)));
        const double projectedUtilization = 100.0 * projectedLoad / availableCapacity;

        if (projectedUtilization < result.utilizationPercent)
        {
            result.utilizationPercent = projectedUtilization;
            result.specialist = &candidate;
        }
    }

    return result;
}

// Формирует объяснение, почему для задачи предлагается конкретный исполнитель.
std::string assignmentSuggestionReason(const TaskData& task, const CurrentAssignment& current,
                                       double recommendedUtilization)
{
    if (!task.assignedSpecialistId.has_value())
        return "У задачи не назначен исполнитель";
    if (!current.available)
        return "Текущий исполнитель недоступен или не имеет активной учётной записи";
    if (!current.valid)
        return "Специализация текущего исполнителя не соответствует типу услуги";
    return std::format("Перегрузка текущего исполнителя; новый исполнитель будет загружен на {}%",
                       roundedNonNegativeInt(recommendedUtilization));
}

// Обновляет расчётную загрузку специалистов после обработки назначения задачи.
void updateAssignmentLoads(std::unordered_map<int, std::int64_t>& loads, const TaskData& task,
                           const CurrentAssignment& current, const SpecialistData& recommended)
{
    const std::int64_t taskMinutes = remainingTaskMinutes(task);
    if (current.available)
    {
        std::int64_t& currentLoad = loads[current.specialist->id];
        currentLoad = std::max<std::int64_t>(0, currentLoad - taskMinutes);
    }

    std::int64_t& recommendedLoad = loads[recommended.id];
    recommendedLoad = saturatingAdd(recommendedLoad, taskMinutes);
}

// Отбирает задачи, относящиеся к анализируемому проекту.
std::vector<const TaskData*> collectProjectTasks(const ProjectData& project)
{
    std::vector<const TaskData*> result;
    for (const TaskData& task : project.tasks)
    {
        if (task.projectId == project.id && isActiveTask(task.status) && task.serviceId.has_value() &&
            remainingTaskMinutes(task) > 0)
            result.emplace_back(&task);
    }

    std::ranges::sort(result, [](const TaskData* first, const TaskData* second)
    {
        if (first->priority != second->priority)
            return std::to_underlying(first->priority) > std::to_underlying(second->priority);
        if (first->dueDay != second->dueDay)
            return first->dueDay < second->dueDay;
        return first->id < second->id;
    });
    return result;
}

// Формирует предложения по назначению или замене исполнителей для задач проекта.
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

    const double capacityFactor = (100.0 - scenario.capacityReductionPercent) / 100.0;
    const std::vector<const TaskData*> projectTasks = collectProjectTasks(project);
    for (const TaskData* task : projectTasks)
    {
        const ServiceData* service = findService(project, *task->serviceId);
        if (service == nullptr)
            continue;

        const CurrentAssignment current = inspectCurrentAssignment(
            project, *task, *service, loads, scenario, weeks, capacityFactor);
        if (current.valid && current.utilizationPercent < 100.0)
            continue;

        const CandidateSelection candidate = findBestCandidate(
            project, *task, *service, loads, scenario, weeks, capacityFactor);
        if (candidate.specialist == nullptr)
            continue;
        if (current.valid && candidate.utilizationPercent + 10.0 >= current.utilizationPercent)
            continue;

        suggestions.emplace_back(task->id, candidate.specialist->id, task->assignedSpecialistId,
            task->title, specialistName(project, task->assignedSpecialistId), candidate.specialist->name,
            assignmentSuggestionReason(*task, current, candidate.utilizationPercent),
            current.utilizationPercent, candidate.utilizationPercent);

        updateAssignmentLoads(loads, *task, current, *candidate.specialist);
    }

    return suggestions;
}

// Проверяет допустимость параметров сценария моделирования до повторного анализа.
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
    if (scenario.unavailableSpecialistId.has_value() &&
        (*scenario.unavailableSpecialistId <= 0 ||
         findSpecialist(project, *scenario.unavailableSpecialistId) == nullptr))
        throw std::invalid_argument("The unavailable specialist must exist in the project data");
}

struct TaskMetrics
{
    int activeTaskCount{};
    int completedTaskCount{};
    int overdueTaskCount{};
    int blockedTaskCount{};
    int unassignedTaskCount{};
    int timeOverrunTaskCount{};
    int deadlineMismatchCount{};
    int remainingEstimatedMinutes{};
};

// Собирает показатели задач, необходимые для расчёта рисков и трудозатрат.
TaskMetrics collectTaskMetrics(const ProjectData& project, std::int64_t currentDay,
                               std::int64_t effectiveEndDay, const Scenario& scenario)
{
    TaskMetrics result;
    std::int64_t remainingMinutes{};

    for (const TaskData& task : project.tasks)
    {
        if (task.projectId != project.id || task.status == TaskState::Cancelled)
            continue;

        if (task.recordedMinutes > task.estimatedMinutes)
            ++result.timeOverrunTaskCount;
        if (task.status == TaskState::Completed)
        {
            ++result.completedTaskCount;
            continue;
        }

        ++result.activeTaskCount;
        remainingMinutes = saturatingAdd(remainingMinutes, remainingTaskMinutes(task));
        if (task.dueDay < currentDay)
            ++result.overdueTaskCount;
        if (task.status == TaskState::Blocked)
            ++result.blockedTaskCount;
        if (task.dueDay > effectiveEndDay)
            ++result.deadlineMismatchCount;

        const SpecialistData* specialist = task.assignedSpecialistId.has_value()
            ? findSpecialist(project, *task.assignedSpecialistId) : nullptr;
        if (specialist == nullptr || !isSpecialistAvailable(*specialist, scenario))
            ++result.unassignedTaskCount;
    }

    result.remainingEstimatedMinutes = static_cast<int>(std::min<std::int64_t>(
        remainingMinutes, std::numeric_limits<int>::max()));
    return result;
}

// Применяет собранные показатели задач к расчётной модели проекта.
void applyTaskMetrics(Analysis& result, const TaskMetrics& metrics)
{
    result.activeTaskCount = metrics.activeTaskCount;
    result.completedTaskCount = metrics.completedTaskCount;
    result.overdueTaskCount = metrics.overdueTaskCount;
    result.blockedTaskCount = metrics.blockedTaskCount;
    result.unassignedTaskCount = metrics.unassignedTaskCount;
    result.timeOverrunTaskCount = metrics.timeOverrunTaskCount;
    result.remainingEstimatedMinutes = metrics.remainingEstimatedMinutes;

    const int totalTasks = metrics.activeTaskCount + metrics.completedTaskCount;
    if (totalTasks > 0)
        result.completionPercent = static_cast<int>(std::lround(
            100.0 * metrics.completedTaskCount / totalTasks));
}

struct WorkloadMetrics
{
    int overloadedSpecialistCount{};
    double maxUtilization{};
};

// Рассчитывает показатели загрузки команды и отдельных специалистов.
WorkloadMetrics calculateWorkloadMetrics(const ProjectData& project, std::int64_t effectiveEndDay,
                                         int weeks, const Scenario& scenario)
{
    WorkloadMetrics result;
    const auto agencyLoads = calculateAgencyLoads(project, effectiveEndDay, scenario);

    for (const SpecialistData& specialist : project.specialists)
    {
        if (!isSpecialistAvailable(specialist, scenario))
            continue;

        const double capacity = static_cast<double>(specialist.weeklyCapacityMinutes) * weeks *
            (100.0 - scenario.capacityReductionPercent) / 100.0;
        const auto loadIterator = agencyLoads.find(specialist.id);
        const std::int64_t load = loadIterator == agencyLoads.end() ? 0 : loadIterator->second;
        double utilization{};
        if (capacity > 0.0)
            utilization = 100.0 * static_cast<double>(load) / capacity;
        else if (load > 0)
            utilization = 100.0;
        if (utilization >= 100.0)
            ++result.overloadedSpecialistCount;
        result.maxUtilization = std::max(result.maxUtilization, utilization);
    }

    return result;
}

// Вычисляет относительное значение показателя задачи для дальнейшего расчёта риска.
double taskRatio(int count, int total) noexcept
{
    return total > 0 ? 100.0 * count / total : 0.0;
}

// Оценивает давление сроков с учётом плановой даты завершения и состояния задач.
double calculateDeadlinePressure(int activeTaskCount, int daysUntilDeadline) noexcept
{
    if (activeTaskCount == 0)
        return 0.0;
    if (daysUntilDeadline < 0) return 100.0;
    if (daysUntilDeadline <= 2) return 90.0;
    if (daysUntilDeadline <= 7) return 75.0;
    if (daysUntilDeadline <= 14) return 55.0;
    if (daysUntilDeadline <= 30) return 35.0;
    if (daysUntilDeadline <= 60) return 15.0;
    return 0.0;
}

// Оценивает использование бюджета по расходам и плановой стоимости проектов кампании.
double calculateBudgetPressure(const ProjectData& project, const Scenario& scenario) noexcept
{
    const double adjustedBudget = project.campaignBudget *
        ((100.0 - scenario.budgetReductionPercent) / 100.0);
    if (adjustedBudget <= 0.0)
        return project.campaignSpent > 0.0 || project.campaignProjectsCost > 0.0 ? 150.0 : 0.0;

    const double actualBudgetPressure = 100.0 * (project.campaignSpent / adjustedBudget);
    const double plannedBudgetPressure = 100.0 * (project.campaignProjectsCost / adjustedBudget);
    return std::max(actualBudgetPressure, plannedBudgetPressure);
}

// Рассчитывает риск, связанный с фактическим ходом выполнения работ.
double calculateExecutionRisk(const ProjectData& project, const TaskMetrics& metrics) noexcept
{
    double result = std::min(100.0, static_cast<double>(project.readinessIssues.size()) * 14.0);
    if (!project.campaignExists)
        result = std::max(result, 75.0);
    else if (!project.campaignActive)
        result = std::max(result, 45.0);
    if (project.status == ProjectState::Suspended)
        result = std::max(result, 70.0);
    if (metrics.activeTaskCount == 0 && metrics.completedTaskCount == 0)
        result = std::max(result, 35.0);
    return result;
}

// Добавляет факторы риска, связанные с просрочками и приближением сроков.
void appendScheduleRisks(Analysis& result, const TaskMetrics& metrics, double overdueRatio,
                         double blockedRatio, double deadlineMismatchRatio, double deadlinePressure)
{
    using enum RiskCategory;

    if (metrics.overdueTaskCount > 0)
    {
        const int severity = clampScore(overdueRatio +
            (result.daysUntilDeadline < 0 ? 30.0 : 0.0));
        addRisk(result, Schedule, severity,
            "Просроченные задачи",
            std::format("Есть просроченные незавершённые задачи: {}.", metrics.overdueTaskCount),
            "Пересмотреть сроки просроченных задач и устранить причины задержки.");
    }
    if (deadlinePressure >= 35.0)
    {
        addRisk(result, Schedule, clampScore(deadlinePressure),
            "Приближается срок завершения проекта",
            std::format("До планового завершения осталось дней: {}.", result.daysUntilDeadline),
            "Проверить оставшийся объём работ и согласовать реалистичный график завершения.");
    }
    if (metrics.deadlineMismatchCount > 0)
    {
        addRisk(result, Schedule, clampScore(deadlineMismatchRatio),
            "Задачи выходят за срок проекта",
            std::format("Срок выполнения задач позже плановой даты завершения проекта: {}.",
                        metrics.deadlineMismatchCount),
            "Скорректировать сроки задач или плановую дату завершения проекта.");
    }
    if (metrics.blockedTaskCount > 0)
    {
        addRisk(result, Schedule, clampScore(blockedRatio),
            "Заблокированные задачи",
            std::format("Заблокировано задач: {}.", metrics.blockedTaskCount),
            "Определить причины блокировки и назначить ответственных за их устранение.");
    }
}

// Добавляет замечания о задачах, для которых не назначен исполнитель.
void appendUnassignedRisk(Analysis& result, const TaskMetrics& metrics, double unassignedRatio)
{
    using enum RiskCategory;
    if (metrics.unassignedTaskCount > 0)
    {
        addRisk(result, Workload, clampScore(unassignedRatio),
            "Есть задачи без доступного исполнителя",
            std::format("Не назначено или недоступно исполнителей для задач: {}.",
                        metrics.unassignedTaskCount),
            "Назначить задачи активным специалистам с подходящей специализацией.");
    }
}

// Добавляет фактор риска при превышении фактическими трудозатратами плановой оценки.
void appendTimeOverrunRisk(Analysis& result, const TaskMetrics& metrics, double timeOverrunRatio)
{
    using enum RiskCategory;
    if (metrics.timeOverrunTaskCount > 0)
    {
        addRisk(result, Schedule, clampScore(45.0 + timeOverrunRatio * 0.45),
            "Превышена оценка трудозатрат",
            std::format("Фактическое время превысило первоначальную оценку по задачам: {}.",
                        metrics.timeOverrunTaskCount),
            "Пересмотреть оценки оставшихся работ и выяснить причины превышения времени.");
    }
}

// Добавляет факторы риска, связанные с перегрузкой специалистов.
void appendOverloadRisk(Analysis& result, const WorkloadMetrics& workload)
{
    using enum RiskCategory;
    if (workload.overloadedSpecialistCount > 0)
    {
        addRisk(result, Workload, clampScore(utilizationRisk(workload.maxUtilization)),
            "Перегрузка специалистов",
            std::format("Количество перегруженных специалистов: {}. Максимальная расчётная загрузка: {}%.",
                        workload.overloadedSpecialistCount,
                        roundedNonNegativeInt(workload.maxUtilization)),
            "Перераспределить часть задач между доступными специалистами с подходящей специализацией.");
    }
}

// Добавляет факторы риска, связанные с расходами и ограничениями бюджета.
void appendBudgetRisks(Analysis& result, double financialRisk)
{
    using enum RiskCategory;
    if (result.budgetPressurePercent < 75.0)
        return;

    addRisk(result, Budget, clampScore(financialRisk),
        "Высокая нагрузка на бюджет",
        std::format("Расходы или стоимость проектов составляют {}% выделенного бюджета кампании.",
                    roundedNonNegativeInt(result.budgetPressurePercent)),
        "Проверить плановые затраты и фактические расходы до принятия новых обязательств.");
}

// Добавляет факторы риска, связанные со статусами и ходом выполнения задач.
void appendExecutionRisks(Analysis& result, const ProjectData& project, const TaskMetrics& metrics)
{
    using enum RiskCategory;

    if (!project.campaignExists || !project.campaignActive)
    {
        const int severity = project.campaignExists ? 45 : 75;
        const std::string details = project.campaignExists
            ? "Связанная рекламная кампания не активна."
            : "Связанная рекламная кампания не найдена.";
        addRisk(result, Execution, severity,
            "Кампания недоступна для выполнения проекта", details,
            "Проверить состояние рекламной кампании и её связь с проектом.");
    }
    if (project.status == ProjectState::Suspended)
    {
        addRisk(result, Execution, 70,
            "Проект приостановлен", "Проект находится в приостановленном состоянии.",
            "Проверить причину приостановки и определить условия возобновления работ.");
    }
    if (metrics.activeTaskCount == 0 && metrics.completedTaskCount == 0)
    {
        addRisk(result, Execution, 35,
            "В проекте нет активных задач", "Не найдено ни одной незавершённой задачи.",
            "Сформировать план работ и добавить задачи перед запуском проекта.");
    }
}

// Переносит замечания проверки готовности в общий результат анализа рисков.
void appendReadinessRisks(Analysis& result, const std::vector<std::string>& readinessIssues)
{
    using enum RiskCategory;

    for (const std::string& issue : readinessIssues)
    {
        if (issue.contains("budget") || issue.contains("Budget"))
            addRisk(result, Budget, 70, "Проверка готовности выявила проблему с бюджетом",
                    issue, "Проверить бюджет кампании и плановые затраты проектов.");
        else if (issue.contains("specialist") || issue.contains("Specialist"))
            addRisk(result, Workload, 65, "Проверка готовности выявила проблему с исполнителем",
                    issue, "Проверить назначение специалиста и состояние его учётной записи.");
        else
            addRisk(result, Execution, 35, "Проверка готовности выявила замечание",
                    issue, "Устранить замечания проверки готовности перед запуском проекта.");
    }
}
} // анонимное пространство имён

// Анализирует показатели проекта, рассчитывает индекс риска и формирует список факторов и рекомендаций.
Analysis analyze(const ProjectData& project, std::int64_t currentDay, const Scenario& scenario)
{
    validateScenario(project, scenario);

    Analysis result;
    result.projectId = project.id;
    result.projectName = project.name;
    const std::int64_t effectiveEndDay = safeAddDays(project.plannedEndDay, scenario.deadlineChangeDays);
    result.daysUntilDeadline = static_cast<int>(std::clamp<std::int64_t>(
        safeDayDifference(effectiveEndDay, currentDay),
        std::numeric_limits<int>::min(), std::numeric_limits<int>::max()));

    const TaskMetrics taskMetrics = collectTaskMetrics(project, currentDay, effectiveEndDay, scenario);
    applyTaskMetrics(result, taskMetrics);

    if (project.status == ProjectState::Completed)
    {
        result.riskScore = 0;
        result.riskLevel = RiskLevel::Low;
        result.completionPercent = 100;
        addRecommendation(result, "Проект завершён. Новых управленческих действий не требуется.");
        return result;
    }

    const int weeks = projectWindowWeeks(project, effectiveEndDay, currentDay);
    const WorkloadMetrics workload = calculateWorkloadMetrics(
        project, effectiveEndDay, weeks, scenario);
    result.overloadedSpecialistCount = workload.overloadedSpecialistCount;

    const double overdueRatio = taskRatio(taskMetrics.overdueTaskCount, taskMetrics.activeTaskCount);
    const double blockedRatio = taskRatio(taskMetrics.blockedTaskCount, taskMetrics.activeTaskCount);
    const double unassignedRatio = taskRatio(taskMetrics.unassignedTaskCount, taskMetrics.activeTaskCount);
    const double deadlineMismatchRatio = taskRatio(
        taskMetrics.deadlineMismatchCount, taskMetrics.activeTaskCount);
    const int totalTasks = taskMetrics.activeTaskCount + taskMetrics.completedTaskCount;
    const double timeOverrunRatio = taskRatio(taskMetrics.timeOverrunTaskCount, totalTasks);
    const double deadlinePressure = calculateDeadlinePressure(
        taskMetrics.activeTaskCount, result.daysUntilDeadline);

    const double scheduleRisk = std::max({overdueRatio, deadlinePressure,
        deadlineMismatchRatio * 0.85, blockedRatio * 0.75, timeOverrunRatio * 0.70});
    const double workloadRisk = std::max(unassignedRatio, utilizationRisk(workload.maxUtilization));
    result.budgetPressurePercent = calculateBudgetPressure(project, scenario);
    const double financialRisk = budgetRisk(result.budgetPressurePercent);
    const double executionRisk = calculateExecutionRisk(project, taskMetrics);

    const double combinedScore = scheduleRisk * 0.35 + workloadRisk * 0.30 +
                                 financialRisk * 0.25 + executionRisk * 0.10;
    result.riskScore = clampScore(combinedScore);
    result.riskLevel = riskLevelFor(result.riskScore);

    appendScheduleRisks(result, taskMetrics, overdueRatio, blockedRatio,
                        deadlineMismatchRatio, deadlinePressure);
    appendUnassignedRisk(result, taskMetrics, unassignedRatio);
    appendTimeOverrunRisk(result, taskMetrics, timeOverrunRatio);
    appendOverloadRisk(result, workload);
    appendBudgetRisks(result, financialRisk);
    appendExecutionRisks(result, project, taskMetrics);
    appendReadinessRisks(result, project.readinessIssues);

    if (result.riskFactors.empty())
        addRecommendation(result,
            "Критичных отклонений не выявлено. Продолжайте контролировать сроки и загрузку команды.");

    std::ranges::sort(result.riskFactors, [](const RiskFactor& first, const RiskFactor& second)
    {
        if (first.severity != second.severity)
            return first.severity > second.severity;
        return std::to_underlying(first.category) < std::to_underlying(second.category);
    });

    result.assignmentSuggestions = buildAssignmentSuggestions(
        project, currentDay, effectiveEndDay, scenario);
    return result;
}

// Повторяет анализ проекта с изменёнными параметрами и возвращает сравнение с исходным состоянием.
SimulationResult simulate(const ProjectData& project, std::int64_t currentDay,
                                  const Scenario& scenario)
{
    const Analysis baseline = analyze(project, currentDay);
    Analysis simulated = analyze(project, currentDay, scenario);
    return {baseline.riskScore, simulated.riskScore,
            simulated.riskScore - baseline.riskScore,
            baseline.riskLevel, simulated.riskLevel, std::move(simulated)};
}

// Возвращает текстовое название уровня риска.
const char* riskLevelName(RiskLevel level) noexcept
{
    using enum RiskLevel;
    switch (level)
    {
    case Low: return "Низкий";
    case Moderate: return "Умеренный";
    case High: return "Высокий";
    case Critical: return "Критический";
    }
    return "Неизвестно";
}

// Возвращает текстовое название категории фактора риска.
const char* riskCategoryName(RiskCategory category) noexcept
{
    using enum RiskCategory;
    switch (category)
    {
    case Schedule: return "Сроки";
    case Workload: return "Команда";
    case Budget: return "Бюджет";
    case Execution: return "Выполнение";
    }
    return "Другое";
}
} // namespace ProjectIntelligence

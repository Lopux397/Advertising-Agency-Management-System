#include "../headers/projectIntelligenceService.h"
#include "../headers/projectIntelligenceEngine.h"
#include "../headers/projectReadinessChecker.h"
#include "../exceptions/entityNotFoundException.h"

#include <algorithm>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace
{

// Преобразует статус проекта из модели системы во внутреннее представление модуля анализа.
ProjectIntelligence::ProjectState convertProjectStatus(ProjectStatus status)
{
    using enum ProjectStatus;
    using ProjectIntelligence::ProjectState;
    switch (status)
    {
    case Planned: return ProjectState::Planned;
    case InProgress: return ProjectState::InProgress;
    case Completed: return ProjectState::Completed;
    case Suspended: return ProjectState::Suspended;
    }
    return ProjectState::Planned;
}

// Преобразует статус задачи в формат, используемый алгоритмами анализа проекта.
ProjectIntelligence::TaskState convertTaskStatus(TaskStatus status)
{
    using enum TaskStatus;
    using ProjectIntelligence::TaskState;
    switch (status)
    {
    case New: return TaskState::New;
    case Assigned: return TaskState::Assigned;
    case InProgress: return TaskState::InProgress;
    case OnReview: return TaskState::OnReview;
    case Completed: return TaskState::Completed;
    case Blocked: return TaskState::Blocked;
    case Cancelled: return TaskState::Cancelled;
    }
    return TaskState::New;
}

// Преобразует приоритет задачи во внутреннее перечисление модуля анализа.
ProjectIntelligence::TaskPriority convertTaskPriority(TaskPriority priority)
{
    using enum TaskPriority;
    using ProjectIntelligence::TaskPriority;
    switch (priority)
    {
    case Low: return TaskPriority::Low;
    case Normal: return TaskPriority::Normal;
    case High: return TaskPriority::High;
    case Urgent: return TaskPriority::Urgent;
    }
    return TaskPriority::Normal;
}

// Преобразует специализацию специалиста в тип, используемый при подборе исполнителей.
ProjectIntelligence::SpecialistType convertSpecialistType(::SpecialistType type)
{
    using enum ::SpecialistType;
    using ProjectIntelligence::SpecialistType;
    switch (type)
    {
    case Designer: return SpecialistType::Designer;
    case Marketer: return SpecialistType::Marketer;
    case Copywriter: return SpecialistType::Copywriter;
    case Unspecified: return SpecialistType::Unspecified;
    }
    return SpecialistType::Unspecified;
}

// Определяет внутренний тип услуги по строковому обозначению.
ProjectIntelligence::ServiceType convertServiceType(std::string_view type)
{
    using enum ProjectIntelligence::ServiceType;
    if (type == "DesignService") return Design;
    if (type == "PromotionService") return Promotion;
    if (type == "CopywritingService") return Copywriting;
    return Unknown;
}

// Собирает идентификаторы специалистов, связанных с активными учётными записями.
std::unordered_set<int> getActiveSpecialistAccounts(const Collection<User>& users)
{
    std::unordered_set<int> specialistIds;
    for (const User& user : users)
    {
        if (user.isActive() && user.getRole() == Role::Specialist)
        {
            const auto specialistId = user.getSpecialistId();
            if (specialistId.has_value())
                specialistIds.insert(*specialistId);
        }
    }
    return specialistIds;
}

// Группирует записи рабочего времени и суммирует минуты отдельно для каждой задачи.
std::unordered_map<int, std::int64_t> getRecordedMinutesByTask(const Collection<TimeEntry>& timeEntries)
{
    std::unordered_map<int, std::int64_t> recordedMinutes;
    for (const TimeEntry& entry : timeEntries)
    {
        std::int64_t& total = recordedMinutes[entry.getTaskId()];
        const std::int64_t duration = entry.getDurationMinutes();
        if (duration > 0 && total > std::numeric_limits<std::int64_t>::max() - duration)
            total = std::numeric_limits<std::int64_t>::max();
        else
            total += duration;
    }
    return recordedMinutes;
}
} // анонимное пространство имён

// Собирает сведения о проекте, задачах, услугах, специалистах и бюджете в структуру для анализа.
ProjectIntelligence::ProjectData ProjectIntelligenceService::buildProjectData(int projectId) const
{
    const Project* project = projects.findById(projectId);
    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    ProjectIntelligence::ProjectData result;
    result.id = project->getId();
    result.name = std::string(project->getName());
    result.status = convertProjectStatus(project->getStatus());
    result.startDay = project->getStartDate().daysSinceEpoch();
    result.plannedEndDay = project->getPlannedEndDate().daysSinceEpoch();

    if (const AdvertisingCampaign* campaign = campaigns.findById(project->getCampaignId()))
    {
        result.campaignExists = true;
        result.campaignActive = campaign->getStatus() == CampaignStatus::Active;
        result.campaignBudget = campaign->getBudget().getAllocatedAmount();
        result.campaignSpent = campaign->getBudget().getSpentAmount();
    }

    for (const Project& currentProject : projects)
    {
        if (currentProject.getCampaignId() == project->getCampaignId())
            result.campaignProjectsCost += currentProject.calculateTotalCost();
    }

    for (const auto& service : project->getServices())
    {
        if (!service)
            continue;
        result.services.emplace_back(service->getId(), convertServiceType(service->getType()),
                                     service->getSpecialistIds());
    }

    const std::unordered_set<int> activeSpecialistAccounts = getActiveSpecialistAccounts(users);
    for (const Specialist& specialist : specialists)
    {
        result.specialists.emplace_back(specialist.getId(), std::string(specialist.getName()),
            convertSpecialistType(specialist.getSpecialization()), specialist.isActive(),
            activeSpecialistAccounts.contains(specialist.getId()), specialist.getWeeklyCapacityMinutes());
    }

    const std::unordered_map<int, std::int64_t> recordedMinutesByTask =
        getRecordedMinutesByTask(timeEntries);
    for (const Task& task : tasks)
    {
        const auto recordedMinutes = recordedMinutesByTask.find(task.getId());
        const std::int64_t totalRecordedMinutes = recordedMinutes == recordedMinutesByTask.end()
            ? 0 : recordedMinutes->second;
        result.tasks.emplace_back(task.getId(), task.getProjectId(), task.getServiceId(),
            std::string(task.getTitle()), task.getAssignedSpecialistId(),
            convertTaskStatus(task.getStatus()), convertTaskPriority(task.getPriority()),
            task.getStartDate().daysSinceEpoch(), task.getDueDate().daysSinceEpoch(), task.getEstimatedMinutes(),
            totalRecordedMinutes);
    }

    ProjectReadinessChecker readinessChecker;
    readinessChecker.checkProject(*project, campaigns, projects, specialists, users, tasks);
    result.readinessIssues = readinessChecker.getIssues();
    return result;
}

// Получает данные проекта и запускает расчёт факторов и итогового индекса риска.
ProjectIntelligence::Analysis ProjectIntelligenceService::analyzeProject(int projectId,
                                                                         const Date& currentDate) const
{
    return ProjectIntelligence::analyze(buildProjectData(projectId), currentDate.daysSinceEpoch());
}

// Моделирует изменение условий проекта и повторно рассчитывает риск, не изменяя исходные данные.
ProjectIntelligence::SimulationResult ProjectIntelligenceService::simulateProject(
    int projectId, const Date& currentDate, const ProjectIntelligence::Scenario& scenario) const
{
    return ProjectIntelligence::simulate(buildProjectData(projectId), currentDate.daysSinceEpoch(), scenario);
}

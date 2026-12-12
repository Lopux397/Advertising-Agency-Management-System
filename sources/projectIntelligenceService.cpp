#include "../headers/projectIntelligenceService.h"
#include "../headers/projectReadinessChecker.h"
#include "../exceptions/entityNotFoundException.h"

#include <algorithm>
#include <ranges>
#include <limits>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace
{
std::int64_t daysFromDate(const Date& date) noexcept
{
    int year = date.getYear();
    const unsigned int month = static_cast<unsigned int>(date.getMonth());
    const unsigned int day = static_cast<unsigned int>(date.getDay());

    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned int yearOfEra = static_cast<unsigned int>(year - era * 400);
    const unsigned int adjustedMonth = month > 2 ? month - 3U : month + 9U;
    const unsigned int dayOfYear = (153U * adjustedMonth + 2U) / 5U + day - 1U;
    const unsigned int dayOfEra = yearOfEra * 365U + yearOfEra / 4U - yearOfEra / 100U + dayOfYear;

    return static_cast<std::int64_t>(era) * 146097 + static_cast<std::int64_t>(dayOfEra) - 719468;
}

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

ProjectIntelligence::ServiceType convertServiceType(std::string_view type)
{
    if (type == "DesignService") return ProjectIntelligence::ServiceType::Design;
    if (type == "PromotionService") return ProjectIntelligence::ServiceType::Promotion;
    if (type == "CopywritingService") return ProjectIntelligence::ServiceType::Copywriting;
    return ProjectIntelligence::ServiceType::Unknown;
}

std::unordered_set<int> getActiveSpecialistAccounts(const Collection<User>& users)
{
    std::unordered_set<int> specialistIds;
    for (const User& user : users)
    {
        if (user.isActive() && user.getRole() == Role::Specialist && user.getSpecialistId())
            specialistIds.insert(*user.getSpecialistId());
    }
    return specialistIds;
}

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

ProjectIntelligence::ProjectData ProjectIntelligenceService::buildProjectData(int projectId) const
{
    const Project* project = projects.findById(projectId);
    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    ProjectIntelligence::ProjectData result;
    result.id = project->getId();
    result.name = std::string(project->getName());
    result.status = convertProjectStatus(project->getStatus());
    result.startDay = daysFromDate(project->getStartDate());
    result.plannedEndDay = daysFromDate(project->getPlannedEndDate());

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
        result.services.push_back({service->getId(), convertServiceType(service->getType()),
                                   service->getSpecialistIds()});
    }

    const std::unordered_set<int> activeSpecialistAccounts = getActiveSpecialistAccounts(users);
    for (const Specialist& specialist : specialists)
    {
        result.specialists.push_back({specialist.getId(), std::string(specialist.getName()),
            convertSpecialistType(specialist.getSpecialization()), specialist.isActive(),
            activeSpecialistAccounts.contains(specialist.getId()), specialist.getWeeklyCapacityMinutes()});
    }

    const std::unordered_map<int, std::int64_t> recordedMinutesByTask =
        getRecordedMinutesByTask(timeEntries);
    for (const Task& task : tasks)
    {
        const auto recordedMinutes = recordedMinutesByTask.find(task.getId());
        const std::int64_t totalRecordedMinutes = recordedMinutes == recordedMinutesByTask.end()
            ? 0 : recordedMinutes->second;
        result.tasks.push_back({task.getId(), task.getProjectId(), task.getServiceId(),
            std::string(task.getTitle()), task.getAssignedSpecialistId(),
            convertTaskStatus(task.getStatus()), convertTaskPriority(task.getPriority()),
            daysFromDate(task.getStartDate()), daysFromDate(task.getDueDate()), task.getEstimatedMinutes(),
            static_cast<int>(std::min<std::int64_t>(totalRecordedMinutes, std::numeric_limits<int>::max()))});
    }

    ProjectReadinessChecker readinessChecker;
    readinessChecker.checkProject(*project, campaigns, projects, specialists, users, tasks);
    result.readinessIssues = readinessChecker.getIssues();
    return result;
}

ProjectIntelligence::Analysis ProjectIntelligenceService::analyzeProject(int projectId,
                                                                         const Date& currentDate) const
{
    return ProjectIntelligence::Engine::analyze(buildProjectData(projectId), daysFromDate(currentDate));
}

ProjectIntelligence::SimulationResult ProjectIntelligenceService::simulateProject(
    int projectId, const Date& currentDate, const ProjectIntelligence::Scenario& scenario) const
{
    return ProjectIntelligence::Engine::simulate(buildProjectData(projectId), daysFromDate(currentDate), scenario);
}

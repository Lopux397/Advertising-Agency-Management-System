#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace ProjectIntelligence
{
enum class ProjectState
{
    Planned,
    InProgress,
    Completed,
    Suspended
};

enum class TaskState
{
    New,
    Assigned,
    InProgress,
    OnReview,
    Completed,
    Blocked,
    Cancelled
};

enum class TaskPriority
{
    Low,
    Normal,
    High,
    Urgent
};

enum class SpecialistType
{
    Designer,
    Marketer,
    Copywriter,
    Unspecified
};

enum class ServiceType
{
    Design,
    Promotion,
    Copywriting,
    Unknown
};

enum class RiskCategory
{
    Schedule,
    Workload,
    Budget,
    Execution
};

enum class RiskLevel
{
    Low,
    Moderate,
    High,
    Critical
};

struct TaskData
{
    int id{};
    int projectId{};
    std::optional<int> serviceId;
    std::string title;
    std::optional<int> assignedSpecialistId;
    TaskState status{TaskState::New};
    TaskPriority priority{TaskPriority::Normal};
    std::int64_t startDay{};
    std::int64_t dueDay{};
    int estimatedMinutes{};
    std::int64_t recordedMinutes{};
};

struct SpecialistData
{
    int id{};
    std::string name;
    SpecialistType specialization{SpecialistType::Unspecified};
    bool active{};
    bool hasActiveAccount{};
    int weeklyCapacityMinutes{};
};

struct ServiceData
{
    int id{};
    ServiceType type{ServiceType::Unknown};
    std::vector<int> eligibleSpecialistIds;
};

struct ProjectData
{
    int id{};
    std::string name;
    ProjectState status{ProjectState::Planned};
    std::int64_t startDay{};
    std::int64_t plannedEndDay{};
    bool campaignExists{};
    bool campaignActive{};
    double campaignBudget{};
    double campaignSpent{};
    double campaignProjectsCost{};
    std::vector<std::string> readinessIssues;
    std::vector<ServiceData> services;
    std::vector<SpecialistData> specialists;
    std::vector<TaskData> tasks;
};

struct Scenario
{
    int deadlineChangeDays{};
    double budgetReductionPercent{};
    double capacityReductionPercent{};
    std::optional<int> unavailableSpecialistId;
};

struct RiskFactor
{
    RiskCategory category{RiskCategory::Execution};
    int severity{};
    std::string title;
    std::string details;
    std::string recommendation;
};

struct AssignmentSuggestion
{
    int taskId{};
    int recommendedSpecialistId{};
    std::optional<int> currentSpecialistId;
    std::string taskTitle;
    std::string currentSpecialistName;
    std::string recommendedSpecialistName;
    std::string reason;
    double currentUtilizationPercent{};
    double projectedUtilizationPercent{};
};

struct Analysis
{
    int projectId{};
    std::string projectName;
    int riskScore{};
    RiskLevel riskLevel{RiskLevel::Low};
    int completionPercent{};
    int activeTaskCount{};
    int completedTaskCount{};
    int overdueTaskCount{};
    int blockedTaskCount{};
    int unassignedTaskCount{};
    int overloadedSpecialistCount{};
    int timeOverrunTaskCount{};
    int remainingEstimatedMinutes{};
    int daysUntilDeadline{};
    double budgetPressurePercent{};
    std::vector<RiskFactor> riskFactors;
    std::vector<std::string> recommendations;
    std::vector<AssignmentSuggestion> assignmentSuggestions;
};

struct SimulationResult
{
    int baselineRiskScore{};
    int simulatedRiskScore{};
    int riskChange{};
    RiskLevel baselineRiskLevel{RiskLevel::Low};
    RiskLevel simulatedRiskLevel{RiskLevel::Low};
    Analysis simulatedAnalysis;
};

class Engine
{
public:
    static Analysis analyze(const ProjectData& project, std::int64_t currentDay,
                            const Scenario& scenario = {});
    static SimulationResult simulate(const ProjectData& project, std::int64_t currentDay,
                                     const Scenario& scenario);
};

const char* riskLevelName(RiskLevel level) noexcept;
const char* riskCategoryName(RiskCategory category) noexcept;
} // namespace ProjectIntelligence

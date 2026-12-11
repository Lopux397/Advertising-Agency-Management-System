#pragma once

#include "../headers/date.h"

#include <optional>
#include <ostream>
#include <string>
#include <string_view>

// Состояние отдельной работы, выполняемой в рамках проекта.
enum class TaskStatus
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

class Task
{
public:
    struct RestoreData
    {
        int id;
        int projectId;
        std::optional<int> serviceId;
        std::string title;
        std::string description;
        std::optional<int> assignedSpecialistId;
        int createdByUserId;
        TaskStatus status;
        TaskPriority priority;
        Date startDate;
        Date dueDate;
        int estimatedMinutes;
    };

    struct CreateData
    {
        int projectId;
        std::optional<int> serviceId;
        std::string title;
        std::string description;
        int createdByUserId;
        TaskPriority priority;
        Date startDate;
        Date dueDate;
        int estimatedMinutes;
    };

    struct UpdateData
    {
        std::string title;
        std::string description;
        TaskPriority priority;
        Date startDate;
        Date dueDate;
        int estimatedMinutes;
    };

private:
    int id{};
    inline static int nextId{1};
    int projectId{};
    std::optional<int> serviceId;
    std::string title;
    std::string description;
    std::optional<int> assignedSpecialistId;
    int createdByUserId{};
    TaskStatus status{TaskStatus::New};
    TaskPriority priority{TaskPriority::Normal};
    Date startDate;
    Date dueDate;
    int estimatedMinutes{};

    explicit Task(RestoreData data);

public:
    explicit Task(CreateData data);

    int getId() const noexcept;
    int getProjectId() const noexcept;
    const std::optional<int>& getServiceId() const noexcept;
    std::string_view getTitle() const noexcept;
    std::string_view getDescription() const noexcept;
    const std::optional<int>& getAssignedSpecialistId() const noexcept;
    int getCreatedByUserId() const noexcept;
    TaskStatus getStatus() const noexcept;
    TaskPriority getPriority() const noexcept;
    const Date& getStartDate() const noexcept;
    const Date& getDueDate() const noexcept;
    int getEstimatedMinutes() const noexcept;

    void setTitle(std::string_view titleTemp);
    void setDescription(std::string_view descriptionTemp);
    void setPriority(TaskPriority priorityTemp);
    void setPeriod(const Date& startDateTemp, const Date& dueDateTemp);
    void setEstimatedMinutes(int estimatedMinutesTemp);
    void assignSpecialist(std::optional<int> specialistId);
    void setStatus(TaskStatus statusTemp);

    bool isOverdue(const Date& currentDate) const;
    void save(std::ostream& os) const;
    static Task restore(RestoreData data);
};

bool isValidTaskStatus(TaskStatus status) noexcept;
bool isValidTaskPriority(TaskPriority priority) noexcept;

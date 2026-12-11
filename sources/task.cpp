#include "../headers/task.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <utility>

bool isValidTaskStatus(TaskStatus status) noexcept
{
    switch (status)
    {
    case TaskStatus::New:
    case TaskStatus::Assigned:
    case TaskStatus::InProgress:
    case TaskStatus::OnReview:
    case TaskStatus::Completed:
    case TaskStatus::Blocked:
    case TaskStatus::Cancelled:
        return true;
    }
    return false;
}

bool isValidTaskPriority(TaskPriority priority) noexcept
{
    switch (priority)
    {
    case TaskPriority::Low:
    case TaskPriority::Normal:
    case TaskPriority::High:
    case TaskPriority::Urgent:
        return true;
    }
    return false;
}

namespace
{
void validateTaskData(int projectId, const std::optional<int>& serviceId,
                      std::string_view title, int createdByUserId,
                      TaskStatus status, TaskPriority priority,
                      const Date& startDate, const Date& dueDate, int estimatedMinutes)
{
    if (projectId <= 0 || (serviceId && *serviceId <= 0) || createdByUserId <= 0)
        throw ValidationException("Invalid task relationship ID");
    if (ValidationUtils::isBlank(title))
        throw ValidationException("Task title cannot be empty");
    if (!isValidTaskStatus(status) || !isValidTaskPriority(priority))
        throw ValidationException("Invalid task status or priority");
    if (dueDate < startDate)
        throw ValidationException("Task due date cannot be earlier than start date");
    if (estimatedMinutes <= 0)
        throw ValidationException("Estimated task duration must be positive");
}
}

Task::Task(int projectIdTemp, std::optional<int> serviceIdTemp,
           std::string_view titleTemp, std::string_view descriptionTemp,
           int createdByUserIdTemp, TaskPriority priorityTemp,
           const Date& startDateTemp, const Date& dueDateTemp, int estimatedMinutesTemp)
    : id(nextId++), projectId(projectIdTemp), serviceId(serviceIdTemp), title(titleTemp),
      description(descriptionTemp), createdByUserId(createdByUserIdTemp),
      priority(priorityTemp), startDate(startDateTemp), dueDate(dueDateTemp),
      estimatedMinutes(estimatedMinutesTemp)
{
    validateTaskData(projectId, serviceId, title, createdByUserId, status, priority,
                     startDate, dueDate, estimatedMinutes);
}

Task::Task(RestoreData data)
    : id(data.id), projectId(data.projectId), serviceId(data.serviceId),
      title(std::move(data.title)), description(std::move(data.description)),
      assignedSpecialistId(data.assignedSpecialistId), createdByUserId(data.createdByUserId),
      status(data.status), priority(data.priority), startDate(data.startDate),
      dueDate(data.dueDate), estimatedMinutes(data.estimatedMinutes)
{
    if (id <= 0 || (assignedSpecialistId && *assignedSpecialistId <= 0))
        throw ValidationException("Invalid task ID or assigned specialist ID");
    validateTaskData(projectId, serviceId, title, createdByUserId, status, priority,
                     startDate, dueDate, estimatedMinutes);
    if ((status == TaskStatus::New) && assignedSpecialistId)
        throw ValidationException("A new task cannot already have an assigned specialist");
    if (status != TaskStatus::New && status != TaskStatus::Cancelled && !assignedSpecialistId)
        throw ValidationException("An active task must have an assigned specialist");
    if (id >= nextId)
        nextId = id + 1;
}

int Task::getId() const noexcept { return id; }
int Task::getProjectId() const noexcept { return projectId; }
const std::optional<int>& Task::getServiceId() const noexcept { return serviceId; }
std::string_view Task::getTitle() const noexcept { return title; }
std::string_view Task::getDescription() const noexcept { return description; }
const std::optional<int>& Task::getAssignedSpecialistId() const noexcept { return assignedSpecialistId; }
int Task::getCreatedByUserId() const noexcept { return createdByUserId; }
TaskStatus Task::getStatus() const noexcept { return status; }
TaskPriority Task::getPriority() const noexcept { return priority; }
const Date& Task::getStartDate() const noexcept { return startDate; }
const Date& Task::getDueDate() const noexcept { return dueDate; }
int Task::getEstimatedMinutes() const noexcept { return estimatedMinutes; }

void Task::setTitle(std::string_view titleTemp)
{
    if (ValidationUtils::isBlank(titleTemp))
        throw ValidationException("Task title cannot be empty");
    title = titleTemp;
}
void Task::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }
void Task::setPriority(TaskPriority priorityTemp)
{
    if (!isValidTaskPriority(priorityTemp))
        throw ValidationException("Invalid task priority");
    priority = priorityTemp;
}
void Task::setPeriod(const Date& startDateTemp, const Date& dueDateTemp)
{
    if (dueDateTemp < startDateTemp)
        throw ValidationException("Task due date cannot be earlier than start date");
    startDate = startDateTemp;
    dueDate = dueDateTemp;
}
void Task::setEstimatedMinutes(int estimatedMinutesTemp)
{
    if (estimatedMinutesTemp <= 0)
        throw ValidationException("Estimated task duration must be positive");
    estimatedMinutes = estimatedMinutesTemp;
}
void Task::assignSpecialist(std::optional<int> specialistId)
{
    if (specialistId && *specialistId <= 0)
        throw ValidationException("Invalid specialist ID");
    if (assignedSpecialistId == specialistId)
        return;

    assignedSpecialistId = specialistId;
    if (specialistId && status != TaskStatus::Completed && status != TaskStatus::Cancelled)
        status = TaskStatus::Assigned;
    else if (!specialistId && status != TaskStatus::Cancelled)
        status = TaskStatus::New;
}
void Task::setStatus(TaskStatus statusTemp)
{
    if (!isValidTaskStatus(statusTemp))
        throw ValidationException("Invalid task status");
    if (statusTemp != TaskStatus::New && statusTemp != TaskStatus::Cancelled && !assignedSpecialistId)
        throw ValidationException("A task must have an assigned specialist before work can begin");
    if (statusTemp == TaskStatus::New && assignedSpecialistId)
        throw ValidationException("Remove the task assignee before returning it to the new status");
    status = statusTemp;
}

bool Task::isOverdue(const Date& currentDate) const
{
    return dueDate < currentDate && status != TaskStatus::Completed && status != TaskStatus::Cancelled;
}

void Task::save(std::ostream& os) const
{
    os << "TASK#" << id << '#' << projectId << '#';
    if (serviceId) os << *serviceId; else os << '-';
    os << '#' << TextFieldCodec::encode(title) << '#'
       << TextFieldCodec::encode(description) << '#';
    if (assignedSpecialistId) os << *assignedSpecialistId; else os << '-';
    os << '#' << createdByUserId << '#' << static_cast<int>(status) << '#'
       << static_cast<int>(priority) << '#';
    startDate.save(os);
    os << '#';
    dueDate.save(os);
    os << '#' << estimatedMinutes;
}

Task Task::restore(RestoreData data) { return Task(std::move(data)); }

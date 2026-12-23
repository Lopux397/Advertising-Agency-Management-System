#include "../headers/timeEntryManager.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include "../exceptions/duplicateEntityException.h"

#include <format>
#include <limits>
#include <stdexcept>

// Регистрирует затраченное время по задаче после проверки пользователя и длительности.
int TimeEntryManager::addEntry(int taskId, const User& actor, const Date& date,
                               int durationMinutes, std::string_view description)
{
    const Task* task = tasks.findById(taskId);
    if (task == nullptr)
        throw EntityNotFoundException("Task not found");
    const User& authenticatedActor = Authorization::requireStoredUser(users, actor);
    const Project* project = projects.findById(task->getProjectId());
    if (project == nullptr)
        throw EntityNotFoundException("The task project was not found");
    if (project->getStatus() != ProjectStatus::InProgress)
        throw ValidationException("Work time can be recorded only while the project is in progress");
    if (task->getStatus() != TaskStatus::InProgress)
        throw ValidationException("Work time can be recorded only while the task is in progress");
    if (!authenticatedActor.getSpecialistId().has_value() || task->getAssignedSpecialistId() != authenticatedActor.getSpecialistId())
        throw AuthorizationException("Time can be recorded only by the specialist assigned to the task");
    if (authenticatedActor.getRole() != Role::Specialist)
        throw AuthorizationException("Only a specialist can record their own work time");

    const int specialistId = *authenticatedActor.getSpecialistId();
    const Specialist* specialist = specialists.findById(specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist profile not found");
    if (!specialist->isActive())
        throw ValidationException("An inactive specialist cannot record work time");
    TimeEntry entry(taskId, specialistId, date, durationMinutes, description);
    const int id = entry.getId();
    if (!entries.add(std::move(entry)))
        throw DuplicateEntityException("Time entry already exists");
    logger.log(LogLevel::Info, std::format("Work time recorded: task ID = {}, minutes = {}", taskId, durationMinutes));
    return id;
}
// Возвращает суммарное количество фактически зарегистрированных минут по задаче.
std::int64_t TimeEntryManager::getTaskRecordedMinutes(int taskId) const
{
    if (tasks.findById(taskId) == nullptr)
        throw EntityNotFoundException("Task not found");
    std::int64_t total = 0;
    for (const auto& entry : entries)
    {
        if (entry.getTaskId() != taskId)
            continue;
        const std::int64_t duration = entry.getDurationMinutes();
        if (total > std::numeric_limits<std::int64_t>::max() - duration)
            throw std::overflow_error("Recorded task time exceeds the supported range");
        total += duration;
    }
    return total;
}
// Возвращает суммарное количество рабочего времени, зарегистрированного специалистом.
std::int64_t TimeEntryManager::getSpecialistRecordedMinutes(int specialistId) const
{
    if (specialists.findById(specialistId) == nullptr)
        throw EntityNotFoundException("Specialist not found");
    std::int64_t total = 0;
    for (const auto& entry : entries)
    {
        if (entry.getSpecialistId() != specialistId)
            continue;
        const std::int64_t duration = entry.getDurationMinutes();
        if (total > std::numeric_limits<std::int64_t>::max() - duration)
            throw std::overflow_error("Recorded specialist time exceeds the supported range");
        total += duration;
    }
    return total;
}
// Возвращает записи рабочего времени.
const Collection<TimeEntry>& TimeEntryManager::getEntries() const { return entries; }

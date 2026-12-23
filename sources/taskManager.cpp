#include "../headers/taskManager.h"
#include "../headers/serviceEligibility.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"

#include <format>
#include <utility>
#include <ranges>

// Создаёт задачу в проекте после проверки обязательных данных и связанных объектов.
int TaskManager::addTask(const Task::CreateData& data, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageTasks);
    const Project* project = projects.findById(data.projectId);
    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (project->getStatus() == ProjectStatus::Completed || project->getStatus() == ProjectStatus::Suspended)
        throw ValidationException("Tasks cannot be added to a completed or suspended project");
    if (data.serviceId.has_value() && project->findServiceById(*data.serviceId) == nullptr)
        throw EntityNotFoundException("The selected service does not belong to the project");

    Task::CreateData taskData = data;
    taskData.createdByUserId = actor.getId();
    Task task(std::move(taskData));
    const int id = task.getId();
    if (!tasks.add(std::move(task)))
        throw DuplicateEntityException("Task already exists");
    logger.log(LogLevel::Info, std::format("Task created: ID = {}, project ID = {}", id, data.projectId));
    return id;
}

// Изменяет параметры существующей задачи с проверкой допустимости новых значений.
void TaskManager::updateTask(int taskId, const Task::UpdateData& data, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageTasks);
    Task* task = tasks.findById(taskId);
    if (task == nullptr)
        throw EntityNotFoundException("Task not found");
    if (task->getStatus() == TaskStatus::Completed || task->getStatus() == TaskStatus::Cancelled)
        throw ValidationException("A completed or cancelled task cannot be edited");
    const Project* project = projects.findById(task->getProjectId());
    if (project == nullptr)
        throw EntityNotFoundException("The task project was not found");
    if (project->getStatus() == ProjectStatus::Completed)
        throw ValidationException("A task in a completed project cannot be edited");
    Task replacement = *task;
    replacement.setTitle(data.title);
    replacement.setDescription(data.description);
    replacement.setPriority(data.priority);
    replacement.setPeriod(data.startDate, data.dueDate);
    replacement.setEstimatedMinutes(data.estimatedMinutes);
    *task = std::move(replacement);
    logger.log(LogLevel::Info, std::format("Task updated: ID = {}", taskId));
}

// Назначает специалиста на услугу или задачу после проверки его существования и специализации.
void TaskManager::assignSpecialist(int taskId, int specialistId, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageTasks);
    const Specialist* specialist = specialists.findById(specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");
    if (!specialist->isActive())
        throw ValidationException("An inactive specialist cannot be assigned to a task");
    if (!std::ranges::any_of(users, [specialistId](const User& user)
    {
        return user.isActive() && user.getRole() == Role::Specialist &&
               user.getSpecialistId() == specialistId;
    }))
        throw ValidationException("The specialist must have an active user account before receiving tasks");
    Task* task = tasks.findById(taskId);
    if (task == nullptr)
        throw EntityNotFoundException("Task not found");
    if (task->getStatus() == TaskStatus::Completed || task->getStatus() == TaskStatus::Cancelled)
        throw ValidationException("A completed or cancelled task cannot be assigned");
    const Project* project = projects.findById(task->getProjectId());
    if (project == nullptr)
        throw EntityNotFoundException("The task project was not found");
    if (project->getStatus() == ProjectStatus::Completed || project->getStatus() == ProjectStatus::Suspended)
        throw ValidationException("A specialist cannot be assigned to a task in a completed or suspended project");
    if (task->getServiceId().has_value())
    {
        const Service* service = project->findServiceById(*task->getServiceId());
        if (service == nullptr)
            throw ValidationException("The task refers to a service that does not belong to its project");
        if (!isSpecialistEligibleForService(*specialist, *service))
            throw ValidationException("The specialist is not qualified for the task service");
    }
    task->assignSpecialist(specialistId);
    logger.log(LogLevel::Info, std::format("Specialist assigned to task: task ID = {}, specialist ID = {}", taskId, specialistId));
}

// Снимает назначение специалиста с задачи.
void TaskManager::removeAssignee(int taskId, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageTasks);
    Task* task = tasks.findById(taskId);
    if (task == nullptr)
        throw EntityNotFoundException("Task not found");
    if (task->getStatus() == TaskStatus::Completed)
        throw ValidationException("A completed task cannot lose its assignee");
    task->assignSpecialist(std::nullopt);
    logger.log(LogLevel::Info, std::format("Task assignee removed: ID = {}", taskId));
}

// Проверяет, разрешён ли специалисту выбранный переход статуса задачи.
void TaskManager::validateSpecialistTransition(
    const Task& task, TaskStatus current, TaskStatus target, const User& actor) const
{
    using enum TaskStatus;
    if (!actor.getSpecialistId().has_value() ||
        task.getAssignedSpecialistId() != actor.getSpecialistId())
        throw AuthorizationException("A specialist can change only their assigned tasks");

    Authorization::requirePermission(actor, Permission::UpdateAssignedTasks);
    const bool allowed =
        (current == Assigned && target == InProgress) ||
        (current == InProgress &&
            (target == OnReview || target == Blocked)) ||
        (current == Blocked && target == InProgress);

    if (!allowed)
        throw ValidationException("A specialist cannot make this task status transition");
}

// Проверяет, допустим ли выбранный менеджером переход статуса задачи.
void TaskManager::validateManagerTransition(
    TaskStatus current, TaskStatus target, const User& actor) const
{
    using enum TaskStatus;
    Authorization::requirePermission(users, actor, Permission::ManageTasks);
    if (current == Completed || current == Cancelled)
        throw ValidationException("A completed or cancelled task cannot be changed");

    const bool allowed = target == Cancelled ||
        (current == Assigned && target == Blocked) ||
        (current == InProgress && target == Blocked) ||
        (current == OnReview &&
            (target == Completed || target == InProgress || target == Blocked)) ||
        (current == Blocked && target == InProgress);

    if (!allowed)
        throw ValidationException("The requested task status transition is not allowed");
}

// Изменяет статус задачи после проверки прав пользователя и допустимости перехода.
void TaskManager::changeStatus(int taskId, TaskStatus status, const User& actor)
{
    const User& authenticatedActor = Authorization::requireStoredUser(users, actor);
    Task* task = tasks.findById(taskId);
    if (task == nullptr)
        throw EntityNotFoundException("Task not found");

    const TaskStatus current = task->getStatus();
    const Project* project = projects.findById(task->getProjectId());
    if (project == nullptr)
        throw EntityNotFoundException("The task project was not found");

    if (const bool requiresActiveProject =
            status == TaskStatus::InProgress || status == TaskStatus::OnReview;
        requiresActiveProject && project->getStatus() != ProjectStatus::InProgress)
        throw ValidationException("A task can be started or submitted only while its project is in progress");

    if (authenticatedActor.getRole() == Role::Specialist)
    {
        if (const Specialist* specialist = authenticatedActor.getSpecialistId().has_value()
                ? specialists.findById(*authenticatedActor.getSpecialistId()) : nullptr;
            specialist == nullptr || !specialist->isActive())
            throw AuthorizationException("The specialist profile is missing or inactive");
        validateSpecialistTransition(*task, current, status, authenticatedActor);
    }
    else
        validateManagerTransition(current, status, authenticatedActor);

    task->setStatus(status);
    logger.log(LogLevel::Info, std::format("Task status changed: ID = {}, status = {}",
                                           taskId, std::to_underlying(status)));
}

// Удаляет задачу после проверки связанных комментариев и записей рабочего времени.
void TaskManager::removeTask(int taskId, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageTasks);
    Task* task = tasks.findById(taskId);
    if (task == nullptr)
        throw EntityNotFoundException("Task not found");
    if (task->getStatus() == TaskStatus::Completed)
        throw ValidationException("A completed task cannot be cancelled");
    task->setStatus(TaskStatus::Cancelled);
    logger.log(LogLevel::Info, std::format("Task cancelled: ID = {}", taskId));
}

// Находит задачу по идентификатору.
const Task* TaskManager::findTaskById(int taskId) const { return tasks.findById(taskId); }
// Возвращает коллекцию задач.
const Collection<Task>& TaskManager::getTasks() const { return tasks; }
// Возвращает задачи, относящиеся к указанному проекту.
std::vector<const Task*> TaskManager::findTasksByProject(int projectId) const
{
    if (projects.findById(projectId) == nullptr)
        throw EntityNotFoundException("Project not found");
    return std::as_const(tasks).findIf([projectId](const Task& task) { return task.getProjectId() == projectId; });
}
// Возвращает задачи, назначенные указанному специалисту.
std::vector<const Task*> TaskManager::findTasksBySpecialist(int specialistId) const
{
    if (specialists.findById(specialistId) == nullptr)
        throw EntityNotFoundException("Specialist not found");
    return std::as_const(tasks).findIf([specialistId](const Task& task)
    {
        return task.getAssignedSpecialistId() == specialistId;
    });
}
// Возвращает задачи с указанным статусом.
std::vector<const Task*> TaskManager::findTasksByStatus(TaskStatus status) const
{
    return std::as_const(tasks).findIf([status](const Task& task) { return task.getStatus() == status; });
}
// Возвращает задачи, срок выполнения которых уже истёк и которые ещё не завершены.
std::vector<const Task*> TaskManager::getOverdueTasks(const Date& currentDate) const
{
    return std::as_const(tasks).findIf([&currentDate](const Task& task) { return task.isOverdue(currentDate); });
}
// Вычисляет процент выполнения проекта по завершённым задачам.
int TaskManager::getProjectProgressPercent(int projectId) const
{
    const auto projectTasks = findTasksByProject(projectId);
    if (projectTasks.empty())
        return 0;
    std::size_t relevant = 0;
    std::size_t completed = 0;
    for (const Task* task : projectTasks)
    {
        if (task->getStatus() == TaskStatus::Cancelled)
            continue;
        ++relevant;
        if (task->getStatus() == TaskStatus::Completed)
            ++completed;
    }
    return relevant == 0 ? 0 : static_cast<int>((static_cast<double>(completed) * 100.0) / static_cast<double>(relevant));
}

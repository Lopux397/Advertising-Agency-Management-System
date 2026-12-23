#include "../headers/task.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <utility>

// Проверяет, соответствует ли статус задачи одному из разрешённых значений.
bool isValidTaskStatus(TaskStatus status) noexcept
{
    using enum TaskStatus;
    switch (status)
    {
    case New:
    case Assigned:
    case InProgress:
    case OnReview:
    case Completed:
    case Blocked:
    case Cancelled:
        return true;
    }
    return false;
}

// Проверяет допустимость указанного приоритета задачи.
bool isValidTaskPriority(TaskPriority priority) noexcept
{
    using enum TaskPriority;
    switch (priority)
    {
    case Low:
    case Normal:
    case High:
    case Urgent:
        return true;
    }
    return false;
}

namespace
{
// Проверяет обязательные поля задачи, даты, статус, приоритет и оценку трудозатрат.
void validateTaskData(const Task::CreateData& data, TaskStatus status)
{
    if (data.projectId <= 0 ||
        (data.serviceId.has_value() && *data.serviceId <= 0) ||
        data.createdByUserId <= 0)
        throw ValidationException("Invalid task relationship ID");
    if (ValidationUtils::isBlank(data.title))
        throw ValidationException("Task title cannot be empty");
    if (!isValidTaskStatus(status) || !isValidTaskPriority(data.priority))
        throw ValidationException("Invalid task status or priority");
    if (data.dueDate < data.startDate)
        throw ValidationException("Task due date cannot be earlier than start date");
    if (data.estimatedMinutes <= 0)
        throw ValidationException("Estimated task duration must be positive");
}
}

// Создаёт задачу и инициализирует её сроки, статус, приоритет и сведения об исполнителе.
Task::Task(CreateData data)
    : id(nextId++), projectId(data.projectId), serviceId(data.serviceId),
      title(data.title), description(data.description),
      createdByUserId(data.createdByUserId), priority(data.priority),
      startDate(data.startDate), dueDate(data.dueDate),
      estimatedMinutes(data.estimatedMinutes)
{
    validateTaskData(data, status);
}

// Создаёт задачу и инициализирует её сроки, статус, приоритет и сведения об исполнителе.
Task::Task(RestoreData data)
    : id(data.id), projectId(data.projectId), serviceId(data.serviceId),
      title(std::move(data.title)), description(std::move(data.description)),
      assignedSpecialistId(data.assignedSpecialistId), createdByUserId(data.createdByUserId),
      status(data.status), priority(data.priority), startDate(data.startDate),
      dueDate(data.dueDate), estimatedMinutes(data.estimatedMinutes)
{
    using enum TaskStatus;
    if (id <= 0 || (assignedSpecialistId.has_value() && *assignedSpecialistId <= 0))
        throw ValidationException("Invalid task ID or assigned specialist ID");
    validateTaskData({projectId, serviceId, title, description, createdByUserId,
                      priority, startDate, dueDate, estimatedMinutes}, status);
    if ((status == New) && assignedSpecialistId.has_value())
        throw ValidationException("A new task cannot already have an assigned specialist");
    if (status != New && status != Cancelled && !assignedSpecialistId.has_value())
        throw ValidationException("An active task must have an assigned specialist");
    if (id >= nextId)
        nextId = id + 1;
}

// Возвращает идентификатор объекта.
int Task::getId() const noexcept { return id; }
// Возвращает идентификатор проекта, к которому относится задача.
int Task::getProjectId() const noexcept { return projectId; }
// Возвращает идентификатор услуги, с которой связана задача.
const std::optional<int>& Task::getServiceId() const noexcept { return serviceId; }
// Возвращает название задачи.
std::string_view Task::getTitle() const noexcept { return title; }
// Возвращает описание объекта.
std::string_view Task::getDescription() const noexcept { return description; }
// Возвращает идентификатор специалиста, назначенного исполнителем задачи.
const std::optional<int>& Task::getAssignedSpecialistId() const noexcept { return assignedSpecialistId; }
// Возвращает идентификатор пользователя, создавшего задачу.
int Task::getCreatedByUserId() const noexcept { return createdByUserId; }
// Возвращает текущий статус объекта.
TaskStatus Task::getStatus() const noexcept { return status; }
// Возвращает приоритет задачи.
TaskPriority Task::getPriority() const noexcept { return priority; }
// Возвращает дату начала проекта или кампании.
const Date& Task::getStartDate() const noexcept { return startDate; }
// Возвращает плановую дату завершения задачи.
const Date& Task::getDueDate() const noexcept { return dueDate; }
// Возвращает оценку трудозатрат задачи в минутах.
int Task::getEstimatedMinutes() const noexcept { return estimatedMinutes; }

// Изменяет название задачи.
void Task::setTitle(std::string_view titleTemp)
{
    if (ValidationUtils::isBlank(titleTemp))
        throw ValidationException("Task title cannot be empty");
    title = titleTemp;
}
// Обновляет описание объекта.
void Task::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }
// Изменяет приоритет задачи.
void Task::setPriority(TaskPriority priorityTemp)
{
    if (!isValidTaskPriority(priorityTemp))
        throw ValidationException("Invalid task priority");
    priority = priorityTemp;
}
// Устанавливает начальную и конечную даты объекта, проверяя их взаимное соответствие.
void Task::setPeriod(const Date& startDateTemp, const Date& dueDateTemp)
{
    if (dueDateTemp < startDateTemp)
        throw ValidationException("Task due date cannot be earlier than start date");
    startDate = startDateTemp;
    dueDate = dueDateTemp;
}
// Устанавливает плановую оценку трудозатрат задачи.
void Task::setEstimatedMinutes(int estimatedMinutesTemp)
{
    if (estimatedMinutesTemp <= 0)
        throw ValidationException("Estimated task duration must be positive");
    estimatedMinutes = estimatedMinutesTemp;
}
// Назначает специалиста на услугу или задачу после проверки его существования и специализации.
void Task::assignSpecialist(std::optional<int> specialistId)
{
    using enum TaskStatus;
    if (specialistId.has_value() && *specialistId <= 0)
        throw ValidationException("Invalid specialist ID");
    if (assignedSpecialistId == specialistId)
        return;

    assignedSpecialistId = specialistId;
    if (specialistId.has_value() && status != Completed && status != Cancelled)
        status = Assigned;
    else if (!specialistId.has_value() && status != Cancelled)
        status = New;
}
// Изменяет статус объекта после проверки допустимого значения.
void Task::setStatus(TaskStatus statusTemp)
{
    using enum TaskStatus;
    if (!isValidTaskStatus(statusTemp))
        throw ValidationException("Invalid task status");
    if (statusTemp != New && statusTemp != Cancelled && !assignedSpecialistId.has_value())
        throw ValidationException("A task must have an assigned specialist before work can begin");
    if (statusTemp == New && assignedSpecialistId.has_value())
        throw ValidationException("Remove the task assignee before returning it to the new status");
    status = statusTemp;
}

// Проверяет, истёк ли срок выполнения объекта относительно текущей даты.
bool Task::isOverdue(const Date& currentDate) const
{
    return dueDate < currentDate && status != TaskStatus::Completed && status != TaskStatus::Cancelled;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Task::save(std::ostream& os) const
{
    os << "TASK#" << id << '#' << projectId << '#';
    if (serviceId.has_value()) os << *serviceId; else os << '-';
    os << '#' << TextFieldCodec::encode(title) << '#'
       << TextFieldCodec::encode(description) << '#';
    if (assignedSpecialistId.has_value()) os << *assignedSpecialistId; else os << '-';
    os << '#' << createdByUserId << '#' << std::to_underlying(status) << '#'
       << std::to_underlying(priority) << '#';
    startDate.save(os);
    os << '#';
    dueDate.save(os);
    os << '#' << estimatedMinutes;
}

// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
Task Task::restore(RestoreData data) { return Task(std::move(data)); }

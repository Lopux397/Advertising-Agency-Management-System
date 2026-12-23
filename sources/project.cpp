#include "../headers/project.h"
#include "../headers/localTime.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/dateTimeException.h"

#include <utility>
#include <ranges>
#include <algorithm>
#include <string>

namespace
{
// Проверяет, является ли статус проекта допустимым.
bool isValidProjectStatus(ProjectStatus status)
{
    using enum ProjectStatus;
    switch (status)
    {
    case Planned:
    case InProgress:
    case Completed:
    case Suspended:
        return true;
    }
    return false;
}

// Получает текущую локальную дату через системное время Qt и преобразует её в дату предметной области.
Date currentLocalDate()
{
    try
    {
        const QDate localDate = LocalTime::current().date();
        return Date(localDate.day(), localDate.month(), localDate.year());
    }
    catch (const DateTimeException& error)
    {
        throw DateTimeException(std::string("Could not determine the current local date: ") + error.what());
    }
}

// Проверяет идентификатор кампании, название и статус нового или изменяемого проекта.
void validateProjectIdentity(int campaignId, std::string_view name, ProjectStatus status)
{
    if (campaignId <= 0)
        throw ValidationException("Invalid project campaign ID");
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Project name cannot be empty");
    if (!isValidProjectStatus(status))
        throw ValidationException("Invalid project status");
}

// Проверяет, что фактическая дата завершения не противоречит дате начала проекта.
void validateActualEndDate(const std::optional<Date>& actualEndDate, const Date& startDate)
{
    if (!actualEndDate)
        return;

    if (*actualEndDate < startDate)
        throw ValidationException("Actual end date cannot be earlier than start date");
    if (*actualEndDate > currentLocalDate())
        throw ValidationException("Actual end date cannot be in the future");
}
} // анонимное пространство имён

// Создаёт проект и инициализирует его кампанию, сроки, статус и список услуг.
Project::Project(int campaignIdTemp, std::string_view nameTemp, std::string_view descriptionTemp, const Date& startDateTemp, const Date& plannedEndDateTemp, ProjectStatus statusTemp, ServiceList servicesTemp)
    : id(nextId++), campaignId(campaignIdTemp), name(nameTemp), description(descriptionTemp), startDate(startDateTemp), plannedEndDate(plannedEndDateTemp), status(statusTemp), services(std::move(servicesTemp))
{
    validateProjectIdentity(campaignIdTemp, nameTemp, statusTemp);
    if (plannedEndDate < startDate)
        throw ValidationException("Planned end date cannot be earlier than start date");
    if (std::ranges::any_of(services, [](const auto& service){ return !service; }))
        throw ValidationException("Service cannot be null");
    if (isCompleted())
        throw ValidationException("A project cannot be created in a completed state");
}
// Создаёт проект и инициализирует его кампанию, сроки, статус и список услуг.
Project::Project(RestoreData data)
    : id(data.id), campaignId(data.campaignId), name(std::move(data.name)), description(std::move(data.description)), startDate(data.startDate), plannedEndDate(data.plannedEndDate), actualEndDate(std::move(data.actualEndDate)), status(data.status), services(std::move(data.services))
{
    validateProjectIdentity(campaignId, name, status);
    if (plannedEndDate < startDate)
        throw ValidationException("Planned end date cannot be earlier than start date");
    if (actualEndDate.has_value() != (status == ProjectStatus::Completed))
        throw ValidationException("A completed project must have an actual end date, and an unfinished project must not have one");
    validateActualEndDate(actualEndDate, startDate);
    if (std::ranges::any_of(services, [](const auto& service){ return !service; }))
        throw ValidationException("Service cannot be null");
    if (id <= 0)
        throw ValidationException("Invalid project ID");

    if (id >= nextId)
        nextId = id + 1;
}

// Возвращает идентификатор объекта.
int Project::getId() const {return id;}
// Возвращает идентификатор рекламной кампании, к которой относится проект.
int Project::getCampaignId() const { return campaignId; }
// Возвращает имя или название объекта.
std::string_view Project::getName() const { return name; }
// Возвращает описание объекта.
std::string_view Project::getDescription() const { return description; }
// Возвращает дату начала проекта или кампании.
const Date& Project::getStartDate() const { return startDate; }
// Возвращает плановую дату завершения проекта.
const Date& Project::getPlannedEndDate() const { return plannedEndDate; }
// Возвращает фактическую дату завершения проекта, если она зафиксирована.
const std::optional<Date>& Project::getActualEndDate() const { return actualEndDate; }
// Возвращает текущий статус объекта.
ProjectStatus Project::getStatus() const { return status; }
// Возвращает набор сервисов, выполняющих расчёты и анализ.
const ServiceList& Project::getServices() const { return services; }

// Изменяет имя или название объекта после проверки введённого значения.
void Project::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Project name cannot be empty");
    name = nameTemp;
}
// Обновляет описание объекта.
void Project::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }
// Устанавливает или изменяет значение: details.
void Project::setDetails(std::string_view nameTemp, std::string_view descriptionTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Project name cannot be empty");

    // Сначала выделяет память для обоих значений и только затем фиксирует изменения.
    std::string newName(nameTemp);
    std::string newDescription(descriptionTemp);
    name.swap(newName);
    description.swap(newDescription);
}
// Изменяет дату начала объекта с проверкой допустимости периода.
void Project::setStartDate(const Date& startDateTemp)
{
    if (startDateTemp > plannedEndDate)
        throw ValidationException("Start date cannot be later than planned end date");
    if (actualEndDate && *actualEndDate < startDateTemp)
        throw ValidationException("Start date cannot be later than actual end date");

    startDate = startDateTemp;
}
// Устанавливает или изменяет значение: плановый окончание дата.
void Project::setPlannedEndDate(const Date& plannedEndDateTemp)
{
    if (plannedEndDateTemp < startDate)
        throw ValidationException("Planned end date cannot be earlier than start date");

    plannedEndDate = plannedEndDateTemp;
}
// Устанавливает или изменяет значение: фактический окончание дата.
void Project::setActualEndDate(std::optional<Date> actualEndDateTemp)
{
    if (actualEndDateTemp && !isCompleted())
        throw ValidationException("Use complete() to set the actual end date of an unfinished project");
    if (!actualEndDateTemp && isCompleted())
        throw ValidationException("Change the project status before clearing its actual end date");

    validateActualEndDate(actualEndDateTemp, startDate);
    actualEndDate = std::move(actualEndDateTemp);
}
// Завершает объект, фиксируя его фактическую дату окончания.
void Project::complete(const Date& actualEndDateTemp)
{
    if (isCompleted())
        throw ValidationException("The project is already completed");

    validateActualEndDate(actualEndDateTemp, startDate);
    actualEndDate = actualEndDateTemp;
    status = ProjectStatus::Completed;
}
// Изменяет статус объекта после проверки допустимого значения.
void Project::setStatus(ProjectStatus statusTemp)
{
    if (!isValidProjectStatus(statusTemp))
        throw ValidationException("Invalid project status");
    if (statusTemp == ProjectStatus::Completed && !actualEndDate)
        throw ValidationException("A completed project must have an actual end date");

    // При выходе из состояния «Завершён» фактическая дата завершения сбрасывается атомарно.
    if (statusTemp != ProjectStatus::Completed && isCompleted())
        actualEndDate.reset();

    status = statusTemp;
}

// Добавляет услугу в проект после проверки её данных и идентификатора.
void Project::addService(ServicePtr service)
{
    if (!service)
        throw ValidationException("Service cannot be null");

    int serviceId = service->getId();

    if (auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
    {  return existingService->getId() == serviceId; })
    ; it != services.end())
        throw DuplicateEntityException("Service already exists in project");

    services.push_back(std::move(service));
}
// Удаляет услугу из проекта после проверки связанных задач.
bool Project::removeService(int serviceId)
{
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end()) return false;

    services.erase(it);
    return true;
}
// Заменяет существующую услугу новой версией с сохранением связи с проектом.
bool Project::replaceService(ServicePtr service)
{
    if (!service)
        throw ValidationException("Service cannot be null");

    const int serviceId = service->getId();
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end())
        return false;

    *it = std::move(service);
    return true;
}

// Находит услугу внутри проекта по её идентификатору.
Service* Project::findServiceById(int serviceId)
{
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end())
        return nullptr;

    return it->get();
}
// Находит услугу внутри проекта по её идентификатору.
const Service* Project::findServiceById(int serviceId) const
{
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end())
        return nullptr;

    return it->get();
}

// Проверяет, истёк ли срок выполнения объекта относительно текущей даты.
bool Project::isOverdue(const Date& currentDate) const
{
    return (currentDate > plannedEndDate) && !isCompleted();
}
// Проверяет, находится ли объект в завершённом состоянии.
bool Project::isCompleted() const
{
    return status == ProjectStatus::Completed;
}

// Рассчитывает общую стоимость проекта как сумму стоимости всех входящих услуг.
double Project::calculateTotalCost() const
{
    double totalCost{};

    for(const auto& service: services)
    {
        totalCost += service->calculateCost();
    }

    return totalCost;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Project::save(std::ostream& os) const
{
    if (actualEndDate.has_value() != isCompleted())
        throw ValidationException("Project completion status and actual end date are inconsistent");
    validateActualEndDate(actualEndDate, startDate);

    os << "PROJECT#";
    os << id << "#";
    os << campaignId << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(description) << "#";
    startDate.save(os);
    os << "#";
    plannedEndDate.save(os);
    os << "#";

    os << (actualEndDate.has_value() ? 1 : 0);
    if (actualEndDate.has_value())
    {
        os << "#";
        actualEndDate->save(os);
    }

    os << "#" << std::to_underlying(status);

    os << "#" << services.size();
    for (const auto& service : services)
    {
        os << "#";
        service->save(os);
    }
}
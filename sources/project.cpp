#include "../headers/project.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/dateTimeException.h"

#include <utility>
#include <ranges>
#include <algorithm>
#include <chrono>
#include <string>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace
{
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

Date currentLocalDate()
{
#if defined(_WIN32)
    // Windows already exposes the current local calendar date without requiring
    // a separately installed C++ time-zone database (which MinGW may not ship).
    SYSTEMTIME localTime{};
    ::GetLocalTime(&localTime);
    return Date(static_cast<int>(localTime.wDay),
                static_cast<int>(localTime.wMonth),
                static_cast<int>(localTime.wYear));
#else
    try
    {
        const auto localNow = std::chrono::zoned_time{
            std::chrono::current_zone(), std::chrono::system_clock::now()
        }.get_local_time();
        const std::chrono::year_month_day localDate{
            std::chrono::floor<std::chrono::days>(localNow)
        };
        if (!localDate.ok())
            throw DateTimeException("The system clock returned an invalid local date");

        return Date(static_cast<int>(unsigned{localDate.day()}),
                    static_cast<int>(unsigned{localDate.month()}),
                    static_cast<int>(localDate.year()));
    }
    catch (const DateTimeException&)
    {
        throw;
    }
    catch (const std::exception& error) // NOSONAR -- convert time-zone/library failures to the project domain exception.
    {
        throw DateTimeException(std::string("Could not determine the current local date: ") + error.what());
    }
#endif
}

void validateProjectIdentity(int campaignId, std::string_view name, ProjectStatus status)
{
    if (campaignId <= 0)
        throw ValidationException("Invalid project campaign ID");
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Project name cannot be empty");
    if (!isValidProjectStatus(status))
        throw ValidationException("Invalid project status");
}

void validateActualEndDate(const std::optional<Date>& actualEndDate, const Date& startDate)
{
    if (!actualEndDate)
        return;

    if (*actualEndDate < startDate)
        throw ValidationException("Actual end date cannot be earlier than start date");
    if (*actualEndDate > currentLocalDate())
        throw ValidationException("Actual end date cannot be in the future");
}
} // namespace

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

int Project::getId() const {return id;}
int Project::getCampaignId() const { return campaignId; }
std::string_view Project::getName() const { return name; }
std::string_view Project::getDescription() const { return description; }
const Date& Project::getStartDate() const { return startDate; }
const Date& Project::getPlannedEndDate() const { return plannedEndDate; }
const std::optional<Date>& Project::getActualEndDate() const { return actualEndDate; }
ProjectStatus Project::getStatus() const { return status; }
const ServiceList& Project::getServices() const { return services; }

void Project::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Project name cannot be empty");
    name = nameTemp;
}
void Project::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }
void Project::setDetails(std::string_view nameTemp, std::string_view descriptionTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Project name cannot be empty");

    // Allocate both values before committing either one.
    std::string newName(nameTemp);
    std::string newDescription(descriptionTemp);
    name.swap(newName);
    description.swap(newDescription);
}
void Project::setStartDate(const Date& startDateTemp)
{
    if (startDateTemp > plannedEndDate)
        throw ValidationException("Start date cannot be later than planned end date");
    if (actualEndDate && *actualEndDate < startDateTemp)
        throw ValidationException("Start date cannot be later than actual end date");

    startDate = startDateTemp;
}
void Project::setPlannedEndDate(const Date& plannedEndDateTemp)
{
    if (plannedEndDateTemp < startDate)
        throw ValidationException("Planned end date cannot be earlier than start date");

    plannedEndDate = plannedEndDateTemp;
}
void Project::setActualEndDate(std::optional<Date> actualEndDateTemp)
{
    if (!actualEndDateTemp && isCompleted())
        throw ValidationException("Change the project status before clearing its actual end date");

    validateActualEndDate(actualEndDateTemp, startDate);
    actualEndDate = std::move(actualEndDateTemp);
}
void Project::setStatus(ProjectStatus statusTemp)
{
    if (!isValidProjectStatus(statusTemp))
        throw ValidationException("Invalid project status");
    if (statusTemp == ProjectStatus::Completed && !actualEndDate)
        throw ValidationException("A completed project must have an actual end date");

    // Leaving the completed state clears its actual completion date atomically.
    if (statusTemp != ProjectStatus::Completed && isCompleted())
        actualEndDate.reset();

    status = statusTemp;
}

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
bool Project::removeService(int serviceId)
{
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end()) return false;

    services.erase(it);
    return true;
}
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

Service* Project::findServiceById(int serviceId)
{
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end())
        return nullptr;

    return it->get();
}
const Service* Project::findServiceById(int serviceId) const
{
    auto it = std::ranges::find_if(services, [serviceId](const auto& existingService)
        { return existingService->getId() == serviceId; });

    if (it == services.end())
        return nullptr;

    return it->get();
}

bool Project::isOverdue(const Date& currentDate) const
{
    return (currentDate > plannedEndDate) && !isCompleted();
}
bool Project::isCompleted() const
{
    return status == ProjectStatus::Completed;
}

double Project::calculateTotalCost() const
{
    double totalCost{};

    for(const auto& service: services)
    {
        totalCost += service->calculateCost();
    }

    return totalCost;
}

void Project::save(std::ostream& os) const
{
    if (actualEndDate.has_value() != isCompleted())
        throw ValidationException("Project completion status and actual end date are inconsistent");
    validateActualEndDate(actualEndDate, startDate);

    os << id << "#";
    os << campaignId << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(description) << "#";
    startDate.save(os);
    plannedEndDate.save(os);

    os << (actualEndDate.has_value() ? 1 : 0) << '#';
    if (actualEndDate.has_value()) actualEndDate->save(os);

    os << std::to_underlying(status)<< "#";

    os << services.size() << '#';
    for (const auto& service : services)
        service->save(os);
}
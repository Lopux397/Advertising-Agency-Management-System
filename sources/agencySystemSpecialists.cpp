#include "../headers/agencySystem.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <algorithm>
#include <format>
#include <ranges>
#include <utility>

int AgencySystem::addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email)
{
    Specialist specialist(name, specialization, phone, email);
    int specialistId = specialist.getId();

    if (!specialists.add(std::move(specialist)))
        throw DuplicateEntityException("Specialist already exists");

    logger.log(LogLevel::INFO, std::format("Specialist created: ID = {}", specialistId));
    return specialistId;
}

void AgencySystem::updateSpecialist(int specialistId, std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email)
{
    Specialist* specialist = specialists.findById(specialistId);

    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");

    specialist->setName(name);
    specialist->setSpecialization(specialization);
    specialist->setPhone(phone);
    specialist->setEmail(email);

    logger.log(LogLevel::INFO, std::format("Specialist updated: ID = {}", specialistId));
}

void AgencySystem::removeSpecialist(int specialistId)
{
    if (specialists.findById(specialistId) == nullptr)
        throw EntityNotFoundException("Specialist not found");

    for (const auto& project : projects)
    {
        for (const auto& service : project.getServices())
        {
            if (std::ranges::find(service->getSpecialistIds(), specialistId) != service->getSpecialistIds().end())
                throw ValidationException("Cannot delete specialist assigned to a service");
        }
    }

    specialists.removeById(specialistId);
    logger.log(LogLevel::INFO, std::format("Specialist removed: ID = {}", specialistId));
}

const Specialist* AgencySystem::findSpecialistById(int specialistId) const
{
    return specialists.findById(specialistId);
}

const Collection<Specialist>& AgencySystem::getSpecialists() const
{
    return specialists;
}

std::vector<const Specialist*> AgencySystem::findSpecialistsByType(SpecialistType specialization) const
{
    return specialists.findIf([specialization](const Specialist& specialist)
    {
        return specialist.getSpecialization() == specialization;
    });
}

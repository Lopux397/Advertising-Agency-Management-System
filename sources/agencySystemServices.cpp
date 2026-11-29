#include "../headers/agencySystem.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <ranges>
#include <utility>

void AgencySystem::addService(int projectId, ServicePtr service)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!service)
        throw ValidationException("Service cannot be null");

    int serviceId = service->getId();

    for (const auto& specialistId : service->getSpecialistIds())
    {
        if (specialists.findById(specialistId) == nullptr)
            throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
    }

    for (const auto& currentProject : projects)
    {
        if (currentProject.findServiceById(serviceId) != nullptr)
            throw DuplicateEntityException("Service already exists in the system");
    }

    project->addService(std::move(service));
    logger.log(LogLevel::INFO, std::format("Service added: project ID = {}, service ID = {}", projectId, serviceId));
}

void AgencySystem::removeService(int projectId, int serviceId)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!project->removeService(serviceId))
        throw EntityNotFoundException("Service not found");

    logger.log(LogLevel::INFO, std::format("Service removed: project ID = {}, service ID = {}", projectId, serviceId));
}

const Service* AgencySystem::findServiceById(int projectId, int serviceId) const
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    const Service* service = project->findServiceById(serviceId);

    if (service == nullptr)
        throw EntityNotFoundException("Service not found");

    return service;
}

void AgencySystem::assignSpecialist(int projectId, int serviceId, int specialistId)
{
    if (specialists.findById(specialistId) == nullptr)
        throw EntityNotFoundException("Specialist not found");

    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    Service* service = project->findServiceById(serviceId);

    if (service == nullptr)
        throw EntityNotFoundException("Service not found");
    if (!service->assignSpecialist(specialistId))
        throw DuplicateEntityException("Specialist is already assigned to this service");

    logger.log(LogLevel::INFO, std::format("Specialist assigned: project ID = {}, service ID = {}, specialist ID = {}", projectId, serviceId, specialistId));
}

void AgencySystem::removeSpecialistFromService(int projectId, int serviceId, int specialistId)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    Service* service = project->findServiceById(serviceId);

    if (service == nullptr)
        throw EntityNotFoundException("Service not found");
    if (!service->removeSpecialist(specialistId))
        throw EntityNotFoundException("Specialist is not assigned to this service");

    logger.log(LogLevel::INFO, std::format("Specialist removed from service: project ID = {}, service ID = {}, specialist ID = {}", projectId, serviceId, specialistId));
}

double AgencySystem::calculateServiceCost(int projectId, int serviceId) const
{
    const Service* service = findServiceById(projectId, serviceId);
    return service->calculateCost();
}

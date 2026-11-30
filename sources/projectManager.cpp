#include "../headers/projectManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <utility>
#include <ranges>
#include <unordered_set>

int ProjectManager::addProject(Project project)
{
    if (campaigns.findById(project.getCampaignId()) == nullptr)
        throw EntityNotFoundException("Campaign not found");

    for (const auto& service : project.getServices())
    {
        if (!service)
            throw ValidationException("Service cannot be null");

        for (int specialistId : service->getSpecialistIds())
        {
            if (specialists.findById(specialistId) == nullptr)
                throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
        }
    }

    int projectId = project.getId();

    if (!projects.add(std::move(project)))
        throw DuplicateEntityException("Project already exists");

    logger.log(LogLevel::INFO, std::format("Project created: ID = {}", projectId));
    return projectId;
}

void ProjectManager::updateProject(int projectId, std::string_view name, std::string_view description)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    project->setDetails(name, description);

    logger.log(LogLevel::INFO, std::format("Project updated: ID = {}", projectId));
}

void ProjectManager::replaceProject(Project replacement)
{
    const int projectId = replacement.getId();
    if (projects.findById(projectId) == nullptr)
        throw EntityNotFoundException("Project not found");
    if (campaigns.findById(replacement.getCampaignId()) == nullptr)
        throw EntityNotFoundException("Campaign not found");

    std::unordered_set<int> serviceIds;
    for (const auto& service : replacement.getServices())
    {
        if (!service)
            throw ValidationException("Service cannot be null");
        if (!serviceIds.insert(service->getId()).second)
            throw DuplicateEntityException("A service ID is duplicated in the project");

        for (int specialistId : service->getSpecialistIds())
        {
            if (specialists.findById(specialistId) == nullptr)
                throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
        }

        for (const auto& otherProject : projects)
        {
            if (otherProject.getId() == projectId)
                continue;
            if (otherProject.findServiceById(service->getId()) != nullptr)
                throw DuplicateEntityException("Service already exists in another project");
        }
    }

    if (!projects.replaceById(projectId, std::move(replacement)))
        throw EntityNotFoundException("Project not found");

    logger.log(LogLevel::INFO, std::format("Project updated transactionally: ID = {}", projectId));
}

void ProjectManager::removeProject(int projectId)
{
    if (projects.findById(projectId) == nullptr)
        throw EntityNotFoundException("Project not found");

    projects.removeById(projectId);
    logger.log(LogLevel::INFO, std::format("Project removed: ID = {}", projectId));
}

const Project* ProjectManager::findProjectById(int projectId) const
{
    return projects.findById(projectId);
}

const Collection<Project>& ProjectManager::getProjects() const
{
    return projects;
}

void ProjectManager::setProjectStatus(int projectId, ProjectStatus status)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (status == ProjectStatus::Completed && !project->getActualEndDate())
        throw ValidationException("Completed project must have an actual end date");

    project->setStatus(status);
    logger.log(LogLevel::INFO, std::format("Project status changed: ID = {}", projectId));
}

void ProjectManager::setProjectPeriod(int projectId, const Date& startDate, const Date& plannedEndDate)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (plannedEndDate < startDate)
        throw ValidationException("Planned end date cannot be earlier than start date");
    if (project->getActualEndDate() && *project->getActualEndDate() < startDate)
        throw ValidationException("Actual end date cannot be earlier than start date");

    if (startDate > project->getPlannedEndDate())
    {
        project->setPlannedEndDate(plannedEndDate);
        project->setStartDate(startDate);
    }
    else
    {
        project->setStartDate(startDate);
        project->setPlannedEndDate(plannedEndDate);
    }

    logger.log(LogLevel::INFO, std::format("Project period changed: ID = {}", projectId));
}

void ProjectManager::setProjectActualEndDate(int projectId, std::optional<Date> actualEndDate)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!actualEndDate && project->getStatus() == ProjectStatus::Completed)
        throw ValidationException("Completed project must have an actual end date");

    project->setActualEndDate(std::move(actualEndDate));
    logger.log(LogLevel::INFO, std::format("Project actual end date changed: ID = {}", projectId));
}

double ProjectManager::calculateProjectCost(int projectId) const
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    return project->calculateTotalCost();
}

std::vector<const Project*> ProjectManager::findProjectsByStatus(ProjectStatus status) const
{
    return std::as_const(projects).findIf([status](const Project& project)
    {
        return project.getStatus() == status;
    });
}

std::vector<const Project*> ProjectManager::findProjectsByCampaign(int campaignId) const
{
    return std::as_const(projects).findIf([campaignId](const Project& project)
    {
        return project.getCampaignId() == campaignId;
    });
}

void ProjectManager::sortProjectsByDeadline()
{
    projects.sort([](const Project& first, const Project& second)
    {
        return first.getPlannedEndDate() < second.getPlannedEndDate();
    });

    logger.log(LogLevel::INFO, "Projects sorted by planned end date");
}

void ProjectManager::addService(int projectId, ServicePtr service)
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

void ProjectManager::updateService(int projectId, ServicePtr service)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!service)
        throw ValidationException("Service cannot be null");

    const int serviceId = service->getId();
    if (project->findServiceById(serviceId) == nullptr)
        throw EntityNotFoundException("Service not found");

    for (const auto& currentProject : projects)
    {
        if (currentProject.getId() != projectId && currentProject.findServiceById(serviceId) != nullptr)
            throw DuplicateEntityException("Service already exists in another project");
    }

    for (int specialistId : service->getSpecialistIds())
    {
        if (specialists.findById(specialistId) == nullptr)
            throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
    }

    if (!project->replaceService(std::move(service)))
        throw EntityNotFoundException("Service not found");

    logger.log(LogLevel::INFO, std::format("Service updated: project ID = {}, service ID = {}", projectId, serviceId));
}

void ProjectManager::removeService(int projectId, int serviceId)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!project->removeService(serviceId))
        throw EntityNotFoundException("Service not found");

    logger.log(LogLevel::INFO, std::format("Service removed: project ID = {}, service ID = {}", projectId, serviceId));
}

const Service* ProjectManager::findServiceById(int projectId, int serviceId) const
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    const Service* service = project->findServiceById(serviceId);

    if (service == nullptr)
        throw EntityNotFoundException("Service not found");

    return service;
}

void ProjectManager::assignSpecialist(int projectId, int serviceId, int specialistId)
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

void ProjectManager::removeSpecialistFromService(int projectId, int serviceId, int specialistId)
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

double ProjectManager::calculateServiceCost(int projectId, int serviceId) const
{
    const Service* service = findServiceById(projectId, serviceId);
    return service->calculateCost();
}

std::vector<std::string> ProjectManager::checkProjectReadiness(int projectId)
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    readinessChecker.checkProject(*project, campaigns, projects, specialists);
    std::vector<std::string> issues = readinessChecker.getIssues();

    if (issues.empty())
        logger.log(LogLevel::INFO, std::format("Project readiness check passed: ID = {}", projectId));
    else
        logger.log(LogLevel::WARNING, std::format("Project readiness check found {} issues: ID = {}", issues.size(), projectId));

    return issues;
}

bool ProjectManager::isProjectReady(int projectId)
{
    return checkProjectReadiness(projectId).empty();
}

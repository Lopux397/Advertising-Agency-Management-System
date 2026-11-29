#include "../headers/agencySystem.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <utility>

int AgencySystem::addProject(Project project)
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

void AgencySystem::updateProject(int projectId, std::string_view name, std::string_view description)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    project->setName(name);
    project->setDescription(description);

    logger.log(LogLevel::INFO, std::format("Project updated: ID = {}", projectId));
}

void AgencySystem::removeProject(int projectId)
{
    if (projects.findById(projectId) == nullptr)
        throw EntityNotFoundException("Project not found");

    projects.removeById(projectId);
    logger.log(LogLevel::INFO, std::format("Project removed: ID = {}", projectId));
}

const Project* AgencySystem::findProjectById(int projectId) const
{
    return projects.findById(projectId);
}

const Collection<Project>& AgencySystem::getProjects() const
{
    return projects;
}

void AgencySystem::setProjectStatus(int projectId, ProjectStatus status)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (status == ProjectStatus::Completed && !project->getActualEndDate())
        throw ValidationException("Completed project must have an actual end date");

    project->setStatus(status);
    logger.log(LogLevel::INFO, std::format("Project status changed: ID = {}", projectId));
}

void AgencySystem::setProjectPeriod(int projectId, const Date& startDate, const Date& plannedEndDate)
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

void AgencySystem::setProjectActualEndDate(int projectId, std::optional<Date> actualEndDate)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!actualEndDate && project->getStatus() == ProjectStatus::Completed)
        throw ValidationException("Completed project must have an actual end date");

    project->setActualEndDate(std::move(actualEndDate));
    logger.log(LogLevel::INFO, std::format("Project actual end date changed: ID = {}", projectId));
}

double AgencySystem::calculateProjectCost(int projectId) const
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    return project->calculateTotalCost();
}

std::vector<const Project*> AgencySystem::findProjectsByStatus(ProjectStatus status) const
{
    return projects.findIf([status](const Project& project)
    {
        return project.getStatus() == status;
    });
}

std::vector<const Project*> AgencySystem::findProjectsByCampaign(int campaignId) const
{
    return projects.findIf([campaignId](const Project& project)
    {
        return project.getCampaignId() == campaignId;
    });
}

void AgencySystem::sortProjectsByDeadline()
{
    projects.sort([](const Project& first, const Project& second)
    {
        return first.getPlannedEndDate() < second.getPlannedEndDate();
    });

    logger.log(LogLevel::INFO, "Projects sorted by planned end date");
}

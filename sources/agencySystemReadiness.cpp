#include "../headers/agencySystem.h"
#include "../exceptions/entityNotFoundException.h"
#include <format>

std::vector<std::string> AgencySystem::checkProjectReadiness(int projectId)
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

bool AgencySystem::isProjectReady(int projectId)
{
    return checkProjectReadiness(projectId).empty();
}

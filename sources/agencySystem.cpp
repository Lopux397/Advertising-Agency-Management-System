#include "../headers/agencySystem.h"

AgencySystem::AgencySystem()
    : fileManager("data/clients.txt", "data/specialists.txt", "data/campaigns.txt", "data/projects.txt"), logger("logs/agency.log")
{
}

void AgencySystem::saveAll() const
{
    fileManager.saveAll(clients, specialists, campaigns, projects);
    logger.log(LogLevel::INFO, "All agency data saved successfully");
}

void AgencySystem::loadAll()
{
    fileManager.loadAll(clients, specialists, campaigns, projects);
    logger.log(LogLevel::INFO, "All agency data loaded successfully");
}

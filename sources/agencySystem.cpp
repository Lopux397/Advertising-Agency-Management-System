#include "../headers/agencySystem.h"

void AgencySystem::saveAll() const
{
    fileManager.saveAll(clients, specialists, campaigns, projects);
    logger.log(LogLevel::Info, "All agency data saved successfully");
}

void AgencySystem::loadAll()
{
    fileManager.loadAll(clients, specialists, campaigns, projects);
    logger.log(LogLevel::Info, "All agency data loaded successfully");
}

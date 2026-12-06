#include "../headers/agencySystem.h"

void AgencySystem::saveAll() const
{
    fileManager.save(clients, specialists, campaigns, projects);
    logger.log(LogLevel::Info, "All agency data saved successfully");
}

void AgencySystem::loadAll()
{
    if (fileManager.load(clients, specialists, campaigns, projects))
        logger.log(LogLevel::Info, "All agency data loaded successfully");
    else
        logger.log(LogLevel::Info, "No saved data found, starting with empty collections");
}

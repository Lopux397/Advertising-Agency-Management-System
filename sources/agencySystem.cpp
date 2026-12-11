#include "../headers/agencySystem.h"

#include <utility>

void AgencySystem::saveAll() const
{
    fileManager.save({data.clients, data.specialists, data.campaigns, data.projects, data.users,
                      data.clientInteractions, data.campaignExpenses, data.tasks, data.taskComments,
                      data.timeEntries, data.notifications});
    logger.log(LogLevel::Info, "All agency data saved successfully");
}

void AgencySystem::loadAll()
{
    if (fileManager.load({data.clients, data.specialists, data.campaigns, data.projects, data.users,
                          data.clientInteractions, data.campaignExpenses, data.tasks, data.taskComments,
                          data.timeEntries, data.notifications}))
        logger.log(LogLevel::Info, "All agency data loaded successfully");
    else
        logger.log(LogLevel::Info, "No saved data found, starting with empty collections");
}

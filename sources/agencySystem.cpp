#include "../headers/agencySystem.h"

#include <limits>
#include <utility>

// Сохраняет все коллекции и связанные данные системы.
void AgencySystem::saveAll() const
{
    fileManager.save({data.clients, data.specialists, data.campaigns, data.projects, data.users,
                      data.clientInteractions, data.campaignExpenses, data.tasks, data.taskComments,
                      data.timeEntries, data.notifications});
    logger.log(LogLevel::Info, "All agency data saved successfully");
}

// Загружает данные системы из основного файла при запуске приложения.
void AgencySystem::loadAll()
{
    if (fileManager.load({data.clients, data.specialists, data.campaigns, data.projects, data.users,
                          data.clientInteractions, data.campaignExpenses, data.tasks, data.taskComments,
                          data.timeEntries, data.notifications}))
        logger.log(LogLevel::Info, "All agency data loaded successfully");
    else
        logger.log(LogLevel::Info, "No saved data found, starting with empty collections");

    if (const int highestDeletedUserId = auditManager.getHighestDeletedUserId();
        highestDeletedUserId < std::numeric_limits<int>::max())
        User::reserveNextId(highestDeletedUserId + 1);

    if (const int highestDeletedSpecialistId = auditManager.getHighestDeletedSpecialistId();
        highestDeletedSpecialistId < std::numeric_limits<int>::max())
        Specialist::reserveNextId(highestDeletedSpecialistId + 1);
}

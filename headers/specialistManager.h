#pragma once

#include "../headers/collection.h"
#include "../headers/specialist.h"
#include "../headers/project.h"
#include "../headers/task.h"
#include "../headers/timeEntry.h"
#include "../headers/user.h"
#include "../headers/auditManager.h"
#include "../headers/logger.h"

#include <vector>

struct SpecialistHistoryCollections
{
    const Collection<Project>& projects;
    const Collection<Task>& tasks;
    const Collection<TimeEntry>& timeEntries;
    const Collection<User>& users;
    const AuditManager& auditManager;
};

class SpecialistManager
{
private:
    Collection<Specialist>& specialists;
    SpecialistHistoryCollections history;
    Logger& logger;
public:
    // Сохраняет ссылки на специалистов и историю их связей с другими объектами.
    SpecialistManager(Collection<Specialist>& specialistsTemp,
                      const SpecialistHistoryCollections& historyTemp, Logger& loggerTemp)
        : specialists(specialistsTemp), history(historyTemp), logger(loggerTemp) {}

    int addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone,
                      std::string_view email, int weeklyCapacityMinutes = 2400, bool active = true);
    void updateSpecialist(int specialistId, std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email, int weeklyCapacityMinutes = 2400, bool active = true);
    void deactivateSpecialist(int specialistId);
    void deleteSpecialist(int specialistId, const User& actor);
    const Specialist* findSpecialistById(int specialistId) const;
    const Collection<Specialist>& getSpecialists() const;
    std::vector<const Specialist*> findSpecialistsByType(SpecialistType specialization) const;
};

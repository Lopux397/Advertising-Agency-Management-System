#pragma once

#include "../headers/collection.h"
#include "../headers/specialist.h"
#include "../headers/project.h"
#include "../headers/logger.h"

#include <vector>

class SpecialistManager
{
private:
    Collection<Specialist>& specialists;
    const Collection<Project>& projects;
    Logger& logger;
public:
    SpecialistManager(Collection<Specialist>& specialistsTemp, const Collection<Project>& projectsTemp, Logger& loggerTemp)
        : specialists(specialistsTemp), projects(projectsTemp), logger(loggerTemp) {}

    int addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email, int weeklyCapacityMinutes = 2400);
    void updateSpecialist(int specialistId, std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email, int weeklyCapacityMinutes = 2400, bool active = true);
    void removeSpecialist(int specialistId);
    const Specialist* findSpecialistById(int specialistId) const;
    const Collection<Specialist>& getSpecialists() const;
    std::vector<const Specialist*> findSpecialistsByType(SpecialistType specialization) const;
};

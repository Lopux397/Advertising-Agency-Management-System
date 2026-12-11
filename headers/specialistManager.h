#pragma once

#include "../headers/collection.h"
#include "../headers/specialist.h"
#include "../headers/logger.h"

#include <vector>

class SpecialistManager
{
private:
    Collection<Specialist>& specialists;
    Logger& logger;
public:
    SpecialistManager(Collection<Specialist>& specialistsTemp, Logger& loggerTemp)
        : specialists(specialistsTemp), logger(loggerTemp) {}

    int addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email, int weeklyCapacityMinutes = 2400);
    void updateSpecialist(int specialistId, std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email, int weeklyCapacityMinutes = 2400, bool active = true);
    void removeSpecialist(int specialistId);
    const Specialist* findSpecialistById(int specialistId) const;
    const Collection<Specialist>& getSpecialists() const;
    std::vector<const Specialist*> findSpecialistsByType(SpecialistType specialization) const;
};

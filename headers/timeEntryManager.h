#pragma once

#include "../headers/collection.h"
#include "../headers/timeEntry.h"
#include "../headers/task.h"
#include "../headers/specialist.h"
#include "../headers/user.h"
#include "../headers/logger.h"

class TimeEntryManager
{
private:
    Collection<TimeEntry>& entries;
    const Collection<Task>& tasks;
    const Collection<Specialist>& specialists;
    const Collection<User>& users;
    Logger& logger;
public:
    TimeEntryManager(Collection<TimeEntry>& entriesTemp, const Collection<Task>& tasksTemp,
                     const Collection<Specialist>& specialistsTemp, const Collection<User>& usersTemp,
                     Logger& loggerTemp)
        : entries(entriesTemp), tasks(tasksTemp), specialists(specialistsTemp), users(usersTemp), logger(loggerTemp) {}

    int addEntry(int taskId, const User& actor, const Date& date, int durationMinutes,
                 std::string_view description);
    int getTaskRecordedMinutes(int taskId) const;
    int getSpecialistRecordedMinutes(int specialistId) const;
    const Collection<TimeEntry>& getEntries() const;
};

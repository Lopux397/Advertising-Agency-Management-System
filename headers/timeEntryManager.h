#pragma once

#include "../headers/collection.h"
#include "../headers/timeEntry.h"
#include "../headers/task.h"
#include "../headers/project.h"

#include <cstdint>
#include "../headers/specialist.h"
#include "../headers/user.h"
#include "../headers/logger.h"

class TimeEntryManager
{
private:
    Collection<TimeEntry>& entries;
    const Collection<Task>& tasks;
    const Collection<Project>& projects;
    const Collection<Specialist>& specialists;
    const Collection<User>& users;
    Logger& logger;
public:
    // Сохраняет ссылки на записи времени и связанные задачи, проекты, специалистов и пользователей.
    TimeEntryManager(Collection<TimeEntry>& entriesTemp, const Collection<Task>& tasksTemp,
                     const Collection<Project>& projectsTemp, const Collection<Specialist>& specialistsTemp,
                     const Collection<User>& usersTemp, Logger& loggerTemp)
        : entries(entriesTemp), tasks(tasksTemp), projects(projectsTemp),
          specialists(specialistsTemp), users(usersTemp), logger(loggerTemp) {}

    int addEntry(int taskId, const User& actor, const Date& date, int durationMinutes,
                 std::string_view description);
    std::int64_t getTaskRecordedMinutes(int taskId) const;
    std::int64_t getSpecialistRecordedMinutes(int specialistId) const;
    const Collection<TimeEntry>& getEntries() const;
};

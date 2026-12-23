#pragma once

#include "../headers/collection.h"
#include "../headers/task.h"
#include "../headers/timeEntry.h"
#include "../headers/specialist.h"

#include <cstdint>

struct SpecialistWorkload
{
    int specialistId{};
    int activeTaskCount{};
    int completedTaskCount{};
    int overdueTaskCount{};
    std::int64_t estimatedMinutes{};
    std::int64_t recordedMinutes{};
    std::int64_t availableMinutes{};
    double utilizationPercent{};
};

class WorkloadService
{
private:
    const Collection<Task>& tasks;
    const Collection<TimeEntry>& timeEntries;
    const Collection<Specialist>& specialists;
public:
    // Сохраняет ссылки на задачи, записи рабочего времени и специалистов для расчёта загрузки.
    WorkloadService(const Collection<Task>& tasksTemp, const Collection<TimeEntry>& entriesTemp,
                    const Collection<Specialist>& specialistsTemp)
        : tasks(tasksTemp), timeEntries(entriesTemp), specialists(specialistsTemp) {}

    SpecialistWorkload calculateWorkload(int specialistId, const Date& periodStart,
                                         const Date& periodEnd, const Date& currentDate) const;
};

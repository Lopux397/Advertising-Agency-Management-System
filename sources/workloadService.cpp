#include "../headers/workloadService.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace
{
std::int64_t daysFromDate(const Date& date) noexcept
{
    int year = date.getYear();
    const auto month = static_cast<unsigned int>(date.getMonth());
    const auto day = static_cast<unsigned int>(date.getDay());

    if (month <= 2)
        --year;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const auto yearOfEra = static_cast<unsigned int>(year - era * 400);
    const unsigned int adjustedMonth = month > 2 ? month - 3U : month + 9U;
    const unsigned int dayOfYear = (153U * adjustedMonth + 2U) / 5U + day - 1U;
    const unsigned int dayOfEra = yearOfEra * 365U + yearOfEra / 4U - yearOfEra / 100U + dayOfYear;

    return static_cast<std::int64_t>(era) * 146097 + static_cast<std::int64_t>(dayOfEra) - 719468;
}

std::int64_t calculateAvailableMinutes(int weeklyCapacity, std::int64_t periodDays)
{
    const std::int64_t capacity = weeklyCapacity;
    if (periodDays > std::numeric_limits<std::int64_t>::max() / capacity)
        return std::numeric_limits<std::int64_t>::max();

    const std::int64_t periodCapacity = capacity * periodDays;
    return periodCapacity / 7 + (periodCapacity % 7 == 0 ? 0 : 1);
}

std::int64_t estimateMinutesInPeriod(int estimatedMinutes, std::int64_t overlapDays,
                                     std::int64_t taskDurationDays)
{
    const long double estimate = static_cast<long double>(estimatedMinutes) *
                                 static_cast<long double>(overlapDays) /
                                 static_cast<long double>(taskDurationDays);
    if (estimate >= static_cast<long double>(std::numeric_limits<std::int64_t>::max()))
        return std::numeric_limits<std::int64_t>::max();
    return static_cast<std::int64_t>(std::ceil(estimate));
}

void addMinutes(std::int64_t& total, std::int64_t minutes)
{
    if (minutes > 0 && total > std::numeric_limits<std::int64_t>::max() - minutes)
        throw std::overflow_error("Workload minutes exceed the supported range");
    total += minutes;
}
} // анонимное пространство имён

SpecialistWorkload WorkloadService::calculateWorkload(int specialistId, const Date& periodStart,
                                                       const Date& periodEnd, const Date& currentDate) const
{
    const Specialist* specialist = specialists.findById(specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");
    if (periodEnd < periodStart)
        throw ValidationException("Workload period end cannot be earlier than its start");

    SpecialistWorkload result;
    result.specialistId = specialistId;
    const std::int64_t periodStartDay = daysFromDate(periodStart);
    const std::int64_t periodEndDay = daysFromDate(periodEnd);
    const std::int64_t periodDays = periodEndDay - periodStartDay + 1;
    result.availableMinutes = calculateAvailableMinutes(specialist->getWeeklyCapacityMinutes(), periodDays);

    for (const auto& task : tasks)
    {
        if (task.getAssignedSpecialistId() != specialistId ||
            task.getDueDate() < periodStart || task.getStartDate() > periodEnd)
            continue;

        if (task.getStatus() == TaskStatus::Completed)
            ++result.completedTaskCount;
        else if (task.getStatus() != TaskStatus::Cancelled)
        {
            ++result.activeTaskCount;
            const std::int64_t taskStartDay = daysFromDate(task.getStartDate());
            const std::int64_t taskEndDay = daysFromDate(task.getDueDate());
            const std::int64_t taskDurationDays = taskEndDay - taskStartDay + 1;
            const std::int64_t overlapStart = std::max(taskStartDay, periodStartDay);
            const std::int64_t overlapEnd = std::min(taskEndDay, periodEndDay);
            const std::int64_t overlapDays = overlapEnd - overlapStart + 1;
            addMinutes(result.estimatedMinutes, estimateMinutesInPeriod(
                task.getEstimatedMinutes(), overlapDays, taskDurationDays));
            if (task.isOverdue(currentDate))
                ++result.overdueTaskCount;
        }
    }

    for (const auto& entry : timeEntries)
    {
        if (entry.getSpecialistId() == specialistId &&
            !(entry.getWorkDate() < periodStart) && !(entry.getWorkDate() > periodEnd))
            addMinutes(result.recordedMinutes, entry.getDurationMinutes());
    }

    if (result.availableMinutes > 0)
        result.utilizationPercent = 100.0 * static_cast<double>(result.estimatedMinutes) /
                                    static_cast<double>(result.availableMinutes);
    return result;
}

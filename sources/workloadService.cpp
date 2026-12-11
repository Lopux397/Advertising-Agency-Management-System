#include "../headers/workloadService.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"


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
    result.availableMinutes = specialist->getWeeklyCapacityMinutes();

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
            result.estimatedMinutes += task.getEstimatedMinutes();
            if (task.isOverdue(currentDate))
                ++result.overdueTaskCount;
        }
    }

    for (const auto& entry : timeEntries)
    {
        if (entry.getSpecialistId() == specialistId &&
            !(entry.getWorkDate() < periodStart) && !(entry.getWorkDate() > periodEnd))
            result.recordedMinutes += entry.getDurationMinutes();
    }

    if (result.availableMinutes > 0)
        result.utilizationPercent = 100.0 * result.estimatedMinutes / result.availableMinutes;
    return result;
}

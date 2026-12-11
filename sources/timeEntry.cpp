#include "../headers/timeEntry.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/validationException.h"

TimeEntry::TimeEntry(int taskIdTemp, int specialistIdTemp, const Date& dateTemp,
                     int durationMinutesTemp, std::string_view descriptionTemp)
    : TimeEntry(nextId++, taskIdTemp, specialistIdTemp, dateTemp, durationMinutesTemp, descriptionTemp) {}

TimeEntry::TimeEntry(int idTemp, int taskIdTemp, int specialistIdTemp, const Date& dateTemp,
                     int durationMinutesTemp, std::string_view descriptionTemp)
    : id(idTemp), taskId(taskIdTemp), specialistId(specialistIdTemp), workDate(dateTemp),
      durationMinutes(durationMinutesTemp), description(descriptionTemp)
{
    if (id <= 0 || taskId <= 0 || specialistId <= 0 || durationMinutes <= 0)
        throw ValidationException("Invalid time entry data");
    if (id >= nextId) nextId = id + 1;
}
int TimeEntry::getId() const noexcept { return id; }
int TimeEntry::getTaskId() const noexcept { return taskId; }
int TimeEntry::getSpecialistId() const noexcept { return specialistId; }
const Date& TimeEntry::getWorkDate() const noexcept { return workDate; }
int TimeEntry::getDurationMinutes() const noexcept { return durationMinutes; }
std::string_view TimeEntry::getDescription() const noexcept { return description; }
void TimeEntry::save(std::ostream& os) const
{
    os << "TIME_ENTRY#" << id << '#' << taskId << '#' << specialistId << '#';
    workDate.save(os);
    os << '#' << durationMinutes << '#' << TextFieldCodec::encode(description);
}
TimeEntry TimeEntry::restore(int idTemp, int taskIdTemp, int specialistIdTemp,
                             const Date& dateTemp, int durationMinutesTemp,
                             std::string_view descriptionTemp)
{
    return TimeEntry(idTemp, taskIdTemp, specialistIdTemp, dateTemp, durationMinutesTemp, descriptionTemp);
}

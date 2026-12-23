#include "../headers/timeEntry.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/validationException.h"

// Создаёт запись о затраченном времени и связывает её с задачей и специалистом.
TimeEntry::TimeEntry(int taskIdTemp, int specialistIdTemp, const Date& dateTemp,
                     int durationMinutesTemp, std::string_view descriptionTemp)
    : TimeEntry(nextId++, taskIdTemp, specialistIdTemp, dateTemp, durationMinutesTemp, descriptionTemp) {}

// Создаёт запись о затраченном времени и связывает её с задачей и специалистом.
TimeEntry::TimeEntry(int idTemp, int taskIdTemp, int specialistIdTemp, const Date& dateTemp,
                     int durationMinutesTemp, std::string_view descriptionTemp)
    : id(idTemp), taskId(taskIdTemp), specialistId(specialistIdTemp), workDate(dateTemp),
      durationMinutes(durationMinutesTemp), description(descriptionTemp)
{
    if (id <= 0 || taskId <= 0 || specialistId <= 0 || durationMinutes <= 0)
        throw ValidationException("Invalid time entry data");
    if (id >= nextId) nextId = id + 1;
}
// Возвращает идентификатор объекта.
int TimeEntry::getId() const noexcept { return id; }
// Возвращает идентификатор задачи, с которой связана запись.
int TimeEntry::getTaskId() const noexcept { return taskId; }
// Возвращает идентификатор специалиста, связанного с записью или учётной записью.
int TimeEntry::getSpecialistId() const noexcept { return specialistId; }
// Возвращает дату выполнения работы, указанную в записи времени.
const Date& TimeEntry::getWorkDate() const noexcept { return workDate; }
// Возвращает продолжительность работы в минутах.
int TimeEntry::getDurationMinutes() const noexcept { return durationMinutes; }
// Возвращает описание объекта.
std::string_view TimeEntry::getDescription() const noexcept { return description; }
// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void TimeEntry::save(std::ostream& os) const
{
    os << "TIME_ENTRY#" << id << '#' << taskId << '#' << specialistId << '#';
    workDate.save(os);
    os << '#' << durationMinutes << '#' << TextFieldCodec::encode(description);
}
// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
TimeEntry TimeEntry::restore(int idTemp, int taskIdTemp, int specialistIdTemp,
                             const Date& dateTemp, int durationMinutesTemp,
                             std::string_view descriptionTemp)
{
    return TimeEntry(idTemp, taskIdTemp, specialistIdTemp, dateTemp, durationMinutesTemp, descriptionTemp);
}

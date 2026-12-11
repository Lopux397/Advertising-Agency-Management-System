#pragma once

#include "../headers/date.h"

#include <ostream>
#include <string>
#include <string_view>

class TimeEntry
{
private:
    int id{};
    inline static int nextId{1};
    int taskId{};
    int specialistId{};
    Date workDate;
    int durationMinutes{};
    std::string description;

    TimeEntry(int idTemp, int taskIdTemp, int specialistIdTemp, const Date& dateTemp,
              int durationMinutesTemp, std::string_view descriptionTemp);
public:
    TimeEntry(int taskIdTemp, int specialistIdTemp, const Date& dateTemp,
              int durationMinutesTemp, std::string_view descriptionTemp);

    int getId() const noexcept;
    int getTaskId() const noexcept;
    int getSpecialistId() const noexcept;
    const Date& getWorkDate() const noexcept;
    int getDurationMinutes() const noexcept;
    std::string_view getDescription() const noexcept;
    void save(std::ostream& os) const;
    static TimeEntry restore(int idTemp, int taskIdTemp, int specialistIdTemp,
                             const Date& dateTemp, int durationMinutesTemp,
                             std::string_view descriptionTemp);
};

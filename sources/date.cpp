#include "../headers/date.h"

#include "../exceptions/validationException.h"
#include <array>
#include <cstddef>

// Создаёт календарную дату и проверяет корректность переданных компонентов.
Date::Date(int dayTemp, int monthTemp, int yearTemp) : year(yearTemp), month(monthTemp), day(dayTemp)
{
    if (!isValidDate(day, month, year))
        throw ValidationException("Invalid date");
}

// Возвращает год календарной даты.
int Date::getYear() const { return year; }
// Возвращает месяц календарной даты.
int Date::getMonth() const { return month; }
// Возвращает день месяца календарной даты.
int Date::getDay() const{ return day; }

// Устанавливает год календарной даты и проверяет получившееся значение.
void Date::setYear(int yearTemp)
{
    if (!isValidDate(day, month, yearTemp))
        throw ValidationException("Invalid year for current date");

    year = yearTemp;
}
// Устанавливает месяц календарной даты и проверяет получившееся значение.
void Date::setMonth(int monthTemp)
{
    if (!isValidDate(day, monthTemp, year))
        throw ValidationException("Invalid month for current date");

    month = monthTemp;
}
// Устанавливает день месяца и проверяет его допустимость для текущего месяца.
void Date::setDay(int dayTemp)
{
    if (!isValidDate(dayTemp, month, year))
        throw ValidationException("Invalid day for current date");

    day = dayTemp;
}
// Изменяет календарную дату с проверкой её корректности.
void Date::setDate(int dayTemp, int monthTemp, int yearTemp)
{
    if (!isValidDate(dayTemp, monthTemp, yearTemp))
        throw ValidationException("Invalid date");

    day = dayTemp;
    month = monthTemp;
    year = yearTemp;
}

// Проверяет существование даты с учётом количества дней в месяце и високосных лет.
bool Date::isValidDate(int dayTemp, int monthTemp, int yearTemp) const
{
    if ((monthTemp < 1) || (monthTemp > 12) ||( yearTemp < 1)) return false;

    const std::array<int, 12> daysInMonth = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int maxDays = daysInMonth[static_cast<std::size_t>(monthTemp - 1)];

    if (bool leapYear = (yearTemp % 400 == 0) || (yearTemp % 4 == 0 && yearTemp % 100 != 0); monthTemp == 2 && leapYear)
        maxDays = 29;

    return dayTemp >= 1 && dayTemp <= maxDays;
}

// Преобразует календарную дату в количество дней, прошедших с 1 января 1970 года.
std::int64_t Date::daysSinceEpoch() const noexcept
{
    int adjustedYear = year;
    const auto monthValue = static_cast<unsigned int>(month);
    const auto dayValue = static_cast<unsigned int>(day);

    if (monthValue <= 2)
        --adjustedYear;

    const int era = (adjustedYear >= 0 ? adjustedYear : adjustedYear - 399) / 400;
    const auto yearOfEra = static_cast<unsigned int>(adjustedYear - era * 400);
    const unsigned int adjustedMonth = monthValue > 2 ? monthValue - 3U : monthValue + 9U;
    const unsigned int dayOfYear = (153U * adjustedMonth + 2U) / 5U + dayValue - 1U;
    const unsigned int dayOfEra = yearOfEra * 365U + yearOfEra / 4U - yearOfEra / 100U + dayOfYear;

    return static_cast<std::int64_t>(era) * 146097 + static_cast<std::int64_t>(dayOfEra) - 719468;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Date::save(std::ostream& os) const
{
    os << day << "#";
    os << month << "#";
    os << year;
}
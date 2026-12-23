#pragma once

#include <compare>
#include <cstdint>
#include <iostream>

class Date
{
private:
    int year{};
    int month{};
    int day{};
public:
    Date(int dayTemp, int monthTemp, int yearTemp);

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    void setYear(int yearTemp);
    void setMonth(int monthTemp);
    void setDay(int dayTemp);
    void setDate(int dayTemp, int monthTemp, int yearTemp);

    bool isValidDate(int dayTemp, int monthTemp, int yearTemp) const;
    std::int64_t daysSinceEpoch() const noexcept;

    void save(std::ostream& os) const;

    auto operator<=>(const Date& date) const = default;

    // Записывает дату в поток вывода в согласованном текстовом формате.
    friend std::ostream& operator<< (std::ostream& os, const Date& date)
    {
        os << date.day << "." << date.month << "." << date.year << std::endl;
        return os;
    }
};
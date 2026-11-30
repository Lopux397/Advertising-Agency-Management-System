#pragma once

#include "../exceptions/dateTimeException.h"

#include <QDateTime>

#include <chrono>

namespace LocalTime
{
// Convert a standard system_clock time point through Qt's timezone-aware
// date/time type. QDateTime owns the converted value, so there is no shared
// static tm buffer and no platform-specific localtime API.
inline QDateTime current()
{
    const auto now = std::chrono::floor<std::chrono::milliseconds>(
        std::chrono::system_clock::now());

    const QDateTime localDateTime = QDateTime::fromStdTimePoint(now).toLocalTime();
    if (!localDateTime.isValid())
        throw DateTimeException("Could not convert the system clock to local date and time");

    return localDateTime;
}
} // namespace LocalTime

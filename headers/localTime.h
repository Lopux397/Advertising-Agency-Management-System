#pragma once

#include "../exceptions/dateTimeException.h"

#include <QDateTime>

#include <chrono>

namespace LocalTime
{
// Преобразует момент времени system_clock с помощью типа Qt, учитывающего часовой пояс.
// QDateTime владеет преобразованным значением, поэтому общий буфер не используется.
// Статический буфер tm и платформозависимая функция localtime не требуются.
// Возвращает текущее локальное время в формате Qt.
inline QDateTime current()
{
    const auto now = std::chrono::floor<std::chrono::milliseconds>(
        std::chrono::system_clock::now());

    const QDateTime localDateTime = QDateTime::fromStdTimePoint(now).toLocalTime();
    if (!localDateTime.isValid())
        throw DateTimeException("Could not convert the system clock to local date and time");

    return localDateTime;
}
} // пространство имён LocalTime

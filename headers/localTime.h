#pragma once

#include <ctime>
#include <mutex>
#include <stdexcept>

namespace LocalTime
{
// std::localtime uses shared storage. Serialize calls made by this application
// and copy the result before releasing the lock.
inline std::tm current()
{
    const std::time_t now = std::time(nullptr);
    if (now == static_cast<std::time_t>(-1))
        throw std::runtime_error("Could not read the system clock");

    static std::mutex mutex;
    const std::lock_guard lock(mutex);
    const std::tm* local = std::localtime(&now);
    if (local == nullptr)
        throw std::runtime_error("Could not convert the system time to local time");

    return *local;
}
} // namespace LocalTime

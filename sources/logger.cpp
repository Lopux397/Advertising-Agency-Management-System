#include "../headers/logger.h"
#include "../headers/localTime.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>
#include <format>
#include <iostream>
#include <cstdio>
#include <mutex>
#include <string>
#include <system_error>
#include <utility>

namespace
{
std::mutex& logMutex()
{
    static std::mutex mutex;
    return mutex;
}

std::string safeTimestamp() noexcept
{
    try
    {
        const std::tm localTime = LocalTime::current();
        return std::format("{:04}-{:02}-{:02} {:02}:{:02}:{:02}",
                           localTime.tm_year + 1900, localTime.tm_mon + 1,
                           localTime.tm_mday, localTime.tm_hour,
                           localTime.tm_min, localTime.tm_sec);
    }
    catch (...) // NOSONAR -- the logger timestamp is a noexcept boundary and has a fixed fallback.
    {
        return "time-unavailable";
    }
}

std::string_view levelName(LogLevel level) noexcept
{
    using enum LogLevel;
    switch (level)
    {
    case Info: return "INFO";
    case Warning: return "WARNING";
    case Error: return "ERROR";
    }
    return "UNKNOWN";
}

void writeEmergencyLine(LogLevel level, std::string_view message) noexcept
{
    try
    {
        std::lock_guard lock(logMutex());
        std::error_code error;
        std::filesystem::create_directories("logs", error);
        if (std::ofstream out("logs/agency.log", std::ios::out | std::ios::app); out.is_open())
        {
            out << '[' << safeTimestamp() << "] [" << levelName(level) << "] "
                << message << '\n';
            out.flush();
        }
        std::cerr << '[' << levelName(level) << "] " << message << '\n';
    }
    catch (...) // NOSONAR -- the emergency logger must never propagate a second exception.
    {
        // Last-resort reporting must remain usable while another exception is active.
        std::fputs("[ERROR] Failed to write the application log.\n", stderr);
        std::fflush(stderr);
    }
}
} // namespace

Logger::Logger(const std::filesystem::path& filePathTemp) : filePath(filePathTemp)
{
    if (filePath.empty())
        throw FileOperationException("Log file path cannot be empty");

    const std::filesystem::path directory = filePath.parent_path();
    if (!directory.empty())
    {
        std::error_code error;
        std::filesystem::create_directories(directory, error);
        if (error)
            throw FileOperationException(std::format("Cannot create log directory '{}': {}", directory.string(), error.message()));
    }
}

std::string Logger::curTimeStr() const
{
    return safeTimestamp();
}

std::string_view Logger::levelToString(LogLevel level) const noexcept
{
    return levelName(level);
}

void Logger::log(LogLevel level, std::string_view message) const noexcept
{
    try
    {
        std::lock_guard lock(logMutex());
        std::ofstream out(filePath, std::ios::out | std::ios::app);
        if (!out.is_open())
        {
            std::cerr << "[ERROR] Cannot open log file '" << filePath.string() << "'. " << message << '\n';
            return;
        }

        out << '[' << curTimeStr() << "] [" << levelToString(level) << "] " << message << '\n';
        out.flush();
        if (!out)
            std::cerr << "[ERROR] Failed to write to log file '" << filePath.string() << "'.\n";
    }
    catch (...) // NOSONAR -- log() is a noexcept error boundary with stderr as its fallback.
    {
        std::fputs("[ERROR] Unexpected failure while writing to the application log.\n", stderr);
        std::fflush(stderr);
    }
}

void Logger::logEmergency(LogLevel level, std::string_view message) noexcept
{
    writeEmergencyLine(level, message);
}

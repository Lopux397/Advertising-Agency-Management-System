#include "../headers/logger.h"
#include "../exceptions/fileOperationException.h"

#include <chrono>
#include <fstream>
#include <format>
#include <iostream>
#include <cstdio>
#include <mutex>
#include <string>
#include <system_error>
#include <utility>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace
{
std::mutex& logMutex()
{
    static std::mutex mutex;
    return mutex;
}

std::string safeTimestamp() noexcept
{
#if defined(_WIN32)
    SYSTEMTIME localTime{};
    ::GetLocalTime(&localTime);
    return std::format("{:04}-{:02}-{:02} {:02}:{:02}:{:02}",
                       localTime.wYear, localTime.wMonth, localTime.wDay,
                       localTime.wHour, localTime.wMinute, localTime.wSecond);
#else
    try
    {
        using namespace std::chrono;
        return std::format("{:%Y-%m-%d %H:%M:%S}",
            zoned_time{ current_zone(), floor<seconds>(system_clock::now()) });
    }
    catch (...) // NOSONAR -- provide a deterministic timestamp fallback if the time-zone database is unavailable.
    {
        return "time-unavailable";
    }
#endif
}

std::string_view levelName(LogLevel level) noexcept
{
    switch (level)
    {
    case LogLevel::Info: return "INFO";
    case LogLevel::Warning: return "WARNING";
    case LogLevel::Error: return "ERROR";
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

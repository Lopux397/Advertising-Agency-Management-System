#include "../headers/logger.h"
#include "../exceptions/fileOperationException.h"

#include <chrono>
#include <fstream>
#include <format>
#include <iostream>
#include <mutex>
#include <string>
#include <system_error>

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
        using namespace std::chrono;
        return std::format("{:%Y-%m-%d %H:%M:%S}",
            zoned_time{ current_zone(), floor<seconds>(system_clock::now()) });
    }
    catch (...)
    {
        return "time-unavailable";
    }
}

std::string_view levelName(LogLevel level) noexcept
{
    switch (level)
    {
    case LogLevel::INFO: return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR: return "ERROR";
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
        std::ofstream out("logs/agency.log", std::ios::out | std::ios::app);
        if (out.is_open())
        {
            out << '[' << safeTimestamp() << "] [" << levelName(level) << "] "
                << message << '\n';
            out.flush();
        }
        std::cerr << '[' << levelName(level) << "] " << message << '\n';
    }
    catch (...)
    {
        // Last-resort reporting must not throw, including during stack unwinding.
        try { std::cerr << "[ERROR] Failed to write the application log.\n"; }
        catch (...) {}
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
    catch (...)
    {
        try { std::cerr << "[ERROR] Unexpected failure while writing to the application log.\n"; }
        catch (...) {}
    }
}

void Logger::logEmergency(LogLevel level, std::string_view message) noexcept
{
    writeEmergencyLine(level, message);
}

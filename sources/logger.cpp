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
        return LocalTime::current()
            .toString(QStringLiteral("yyyy-MM-dd hh:mm:ss"))
            .toStdString();
    }
    catch (...) // Граница noexcept: при ошибке используется заранее определённое резервное значение времени.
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
    catch (...) // Экстренный регистратор не должен передавать наружу повторное исключение.
    {
        // Резервный вывод должен работать даже во время обработки другого исключения.
        std::fputs("[ERROR] Failed to write the application log.\n", stderr);
        std::fflush(stderr);
    }
}
} // анонимное пространство имён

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
    catch (...) // Метод log() не выбрасывает исключения; при сбое используется stderr.
    {
        std::fputs("[ERROR] Unexpected failure while writing to the application log.\n", stderr);
        std::fflush(stderr);
    }
}

void Logger::logEmergency(LogLevel level, std::string_view message) noexcept
{
    writeEmergencyLine(level, message);
}

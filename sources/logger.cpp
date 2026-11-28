#include "../headers/logger.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>
#include <system_error>
#include <format>
#include <chrono>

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
    using namespace std::chrono;

    return std::format("{:%Y-%m-%d %H:%M:%S}",
        zoned_time{ current_zone(), floor<seconds>(system_clock::now())});
}

std::string_view Logger::levelToString(LogLevel level) const
{
    using enum LogLevel;

    switch (level)
    {
        case INFO:
            return "INFO";
        case WARNING:
            return "WARNING";
        case ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}

void Logger::log(LogLevel level, std::string_view message) const
{
    std::ofstream out(filePath, std::ios::out | std::ios::app);

    if (!out.is_open())
        throw FileOperationException(std::format("The log file '{}' could not be opened", filePath.string()));

    out << "[" << curTimeStr() << "] " << " [" << levelToString(level) << "] "<< std::string(message) << std::endl;

    if (!out)
        throw FileOperationException(std::format("Failed to write to log file '{}'", filePath.string()));

    out.close();

    if (out.fail())
        throw FileOperationException(std::format("Failed to close log file '{}'", filePath.string()));
}

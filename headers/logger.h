#pragma once

#include <filesystem>
#include <string_view>


enum class LogLevel
{
    Info,
    Warning,
    Error
};

class Logger
{
private:
    std::filesystem::path filePath;

    std::string curTimeStr() const;
    std::string_view levelToString(LogLevel level) const noexcept;
public:
    explicit Logger(const std::filesystem::path& filePathTemp = "logs/agency.log");

    // Logging must never replace or hide the original application exception.
    void log(LogLevel level, std::string_view message) const noexcept;

    // Used before the application-level logger has been constructed (for example,
    // if MainWindow construction fails). Writes to the default log and stderr.
    static void logEmergency(LogLevel level, std::string_view message) noexcept;
};

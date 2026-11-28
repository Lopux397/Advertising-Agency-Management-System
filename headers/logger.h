#pragma once

#include <filesystem>
#include <string>
#include <string_view>


enum class LogLevel
{
    INFO,
    WARNING,
    ERROR
};

class Logger
{
private:
    std::filesystem::path filePath;

    std::string curTimeStr() const;
    std::string_view levelToString(LogLevel level) const;
public:
    explicit Logger(const std::filesystem::path& filePathTemp = "logs/agency.log");

    void log(LogLevel level, std::string_view message) const;
};

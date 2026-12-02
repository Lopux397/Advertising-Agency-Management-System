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

    // Ошибка журналирования не должна подменять или скрывать исходное исключение приложения.
    void log(LogLevel level, std::string_view message) const noexcept;

    // Используется до создания основного регистратора приложения (например,
    // если не удалось создать MainWindow). Записывает сообщение в стандартный журнал и stderr.
    static void logEmergency(LogLevel level, std::string_view message) noexcept;
};

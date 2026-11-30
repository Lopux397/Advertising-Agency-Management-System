#include "../headers/mainwindow.h"
#include "../headers/logger.h"

#include <QApplication>
#include <QCoreApplication>
#include <QMessageBox>

#include <array>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace
{
bool hasAnyDataFile(const std::filesystem::path& directory)
{
    static constexpr std::array<std::string_view, 4> fileNames{
        "clients.txt", "specialists.txt", "campaigns.txt", "projects.txt"
    };

    for (const std::string_view fileName : fileNames)
    {
        std::error_code error;
        if (std::filesystem::is_regular_file(directory / "data" / fileName, error) && !error)
            return true;
    }
    return false;
}

void showFatalStartupError(const std::exception* error) noexcept
{
    try
    {
        if (error)
        {
            QMessageBox::critical(nullptr, QStringLiteral("Критическая ошибка"),
                                  QStringLiteral("Приложение не удалось запустить или продолжить работу:\n%1\n\nПодробности: logs/agency.log")
                                      .arg(QString::fromUtf8(error->what())));
        }
        else
        {
            QMessageBox::critical(nullptr, QStringLiteral("Критическая ошибка"),
                                  QStringLiteral("Произошла неизвестная критическая ошибка. Подробности: logs/agency.log"));
        }
    }
    catch (...) // NOSONAR -- the fatal-error reporter must not throw while handling a startup failure.
    {
        std::fputs("[FATAL] The application could not display the startup error dialog. See logs/agency.log.\n", stderr);
        std::fflush(stderr);
    }
}

void locateDataDirectory()
{
    std::error_code error;
    const auto currentDirectory = std::filesystem::current_path(error);
    if (error)
        throw std::filesystem::filesystem_error("Cannot determine the current working directory", error);

    // Qt Creator often launches an executable from a nested build directory.
    // Search upwards from both the current directory and the executable folder
    // for the project root containing at least one data file. This also lets
    // FileManager report an incomplete data set instead of silently creating a
    // new empty one in the build directory.
    // On Windows, construct from a wide string to preserve non-ASCII paths
    // and avoid the deprecated std::filesystem::u8path overload (C++20+).
    const auto applicationDirectory = std::filesystem::path(
        QCoreApplication::applicationDirPath().toStdWString());

    const std::vector<std::filesystem::path> starts = { currentDirectory, applicationDirectory };
    for (const auto& startDirectory : starts)
    {
        auto directory = startDirectory;
        while (!directory.empty())
        {
            if (hasAnyDataFile(directory))
            {
                std::filesystem::current_path(directory);
                return;
            }

            const auto parent = directory.parent_path();
            if (parent.empty() || parent == directory)
                break;
            directory = parent;
        }
    }
    // No existing data set was found. Keep the current directory so the app
    // can still start with an empty workspace and create the data folder later.
}
} // namespace

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    try
    {
        locateDataDirectory();

        MainWindow window;
        window.show();
        return QApplication::exec();
    }
    catch (const std::exception& error) // NOSONAR -- the top-level boundary translates and reports startup/runtime exceptions.
    {
        Logger::logEmergency(LogLevel::Error, "Fatal application startup/runtime error:");
        Logger::logEmergency(LogLevel::Error, error.what());
        showFatalStartupError(&error);
        return 1;
    }
    catch (...) // NOSONAR -- the top-level application boundary must also contain non-standard exceptions.
    {
        Logger::logEmergency(LogLevel::Error, "Fatal application error: unknown non-standard exception");
        showFatalStartupError(nullptr);
        return 2;
    }
}

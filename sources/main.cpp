#include "../headers/mainwindow.h"
#include "../headers/logger.h"

#include <QApplication>
#include <QCoreApplication>
#include <QMessageBox>

#include <exception>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace
{
bool hasAnyDataFile(const std::filesystem::path& directory)
{
    static constexpr const char* fileNames[] = {
        "clients.txt", "specialists.txt", "campaigns.txt", "projects.txt"
    };

    for (const char* fileName : fileNames)
    {
        std::error_code error;
        if (std::filesystem::is_regular_file(directory / "data" / fileName, error) && !error)
            return true;
    }
    return false;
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
    for (auto directory : starts)
    {
        for (int depth = 0; depth < 8 && !directory.empty(); ++depth)
        {
            if (hasAnyDataFile(directory))
            {
                std::filesystem::current_path(directory);
                return;
            }

            const auto parent = directory.parent_path();
            if (parent == directory)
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
        return app.exec();
    }
    catch (const std::exception& error)
    {
        Logger::logEmergency(LogLevel::ERROR, std::string("Fatal application error: ") + error.what());
        QMessageBox::critical(nullptr, QStringLiteral("Критическая ошибка"),
                              QStringLiteral("Приложение не удалось запустить или продолжить работу:\n%1\n\nПодробности: logs/agency.log")
                                  .arg(QString::fromUtf8(error.what())));
        return 1;
    }
    catch (...)
    {
        Logger::logEmergency(LogLevel::ERROR, "Fatal application error: unknown non-standard exception");
        QMessageBox::critical(nullptr, QStringLiteral("Критическая ошибка"),
                              QStringLiteral("Произошла неизвестная критическая ошибка. Подробности: logs/agency.log"));
        return 2;
    }
}

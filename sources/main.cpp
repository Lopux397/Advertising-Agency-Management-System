#include "../headers/mainwindow.h"
#include "../headers/logger.h"
#include "../headers/projectPaths.h"

#include <QApplication>
#include <QCoreApplication>
#include <QMessageBox>

#include <cstdio>
#include <exception>
#include <filesystem>
#include <string>
#include <system_error>

namespace
{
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
    // Resolve the source root when running from a checkout; otherwise use the
    // nearest existing data/ folder of a deployed application.
    const auto applicationDirectory = std::filesystem::path(
        QCoreApplication::applicationDirPath().toStdWString());

    if (const auto projectRoot = ProjectPaths::findProjectRoot(currentDirectory, applicationDirectory))
        std::filesystem::current_path(*projectRoot);
    else
        std::filesystem::current_path(applicationDirectory);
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

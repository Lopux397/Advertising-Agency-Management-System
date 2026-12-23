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
// Показывает критическую ошибку запуска и информирует пользователя о невозможности продолжить работу.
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
    catch (...) // Обработчик критической ошибки не должен выбрасывать исключения при сбое запуска.
    {
        std::fputs("[FATAL] The application could not display the startup error dialog. See logs/agency.log.\n", stderr);
        std::fflush(stderr);
    }
}

// Определяет каталог, в котором приложение должно хранить рабочие данные.
void locateDataDirectory()
{
    std::error_code error;
    const auto currentDirectory = std::filesystem::current_path(error);
    if (error)
        throw std::filesystem::filesystem_error("Cannot determine the current working directory", error);

    // Qt Creator часто запускает исполняемый файл из вложенного каталога сборки.
    // При запуске из рабочего дерева определяется корень исходного проекта; в остальных случаях
    // используется ближайший существующий каталог data/ установленного приложения.
    const auto applicationDirectory = std::filesystem::path(
        QCoreApplication::applicationDirPath().toStdWString());

    const auto projectRoot = ProjectPaths::findProjectRoot(currentDirectory, applicationDirectory);
    std::filesystem::current_path(projectRoot.value_or(applicationDirectory));
}
} // анонимное пространство имён

// Запускает приложение: создаёт объект Qt, настраивает рабочую директорию и открывает главное окно.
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
    catch (const std::exception& error) // Верхний уровень перехватывает и регистрирует ошибки запуска и выполнения.
    {
        Logger::logEmergency(LogLevel::Error, "Fatal application startup/runtime error:");
        Logger::logEmergency(LogLevel::Error, error.what());
        showFatalStartupError(&error);
        return 1;
    }
    catch (...) // Верхний уровень приложения также перехватывает исключения нестандартных типов.
    {
        Logger::logEmergency(LogLevel::Error, "Fatal application error: unknown non-standard exception");
        showFatalStartupError(nullptr);
        return 2;
    }
}

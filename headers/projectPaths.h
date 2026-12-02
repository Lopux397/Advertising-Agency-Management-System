#pragma once

#include <filesystem>
#include <optional>
#include <system_error>
#include <vector>

namespace ProjectPaths
{
inline bool isRegularFile(const std::filesystem::path& filePath)
{
    std::error_code error;
    const bool isRegular = std::filesystem::is_regular_file(filePath, error);
    return isRegular && !error;
}

inline bool hasProjectFiles(const std::filesystem::path& directory)
{
    return isRegularFile(directory / "CMakeLists.txt") &&
           isRegularFile(directory / "forms" / "mainwindow.ui");
}

inline bool hasDataDirectory(const std::filesystem::path& directory)
{
    std::error_code error;
    return std::filesystem::is_directory(directory / "data", error) && !error;
}

inline std::optional<std::filesystem::path> findProjectRoot(
    const std::filesystem::path& currentDirectory,
    const std::filesystem::path& applicationDirectory)
{
    const std::vector<std::filesystem::path> starts{
        currentDirectory,
        applicationDirectory
    };

    // Предпочитает признак корня исходного проекта, чтобы устаревшая папка build/data
    // не оказалась приоритетнее настоящей папки с данными проекта.
    for (const auto& startDirectory : starts)
    {
        auto directory = startDirectory;
        while (!directory.empty())
        {
            if (hasProjectFiles(directory))
                return directory;

            const auto parent = directory.parent_path();
            if (parent.empty() || parent == directory)
                break;
            directory = parent;
        }
    }

    // В установленной версии приложения исходного дерева проекта может не быть.
    // В таком случае используется ближайшая родительская папка, содержащая каталог data/.
    for (const auto& startDirectory : starts)
    {
        auto directory = startDirectory;
        while (!directory.empty())
        {
            if (hasDataDirectory(directory))
                return directory;

            const auto parent = directory.parent_path();
            if (parent.empty() || parent == directory)
                break;
            directory = parent;
        }
    }

    return std::nullopt;
}
} // пространство имён ProjectPaths

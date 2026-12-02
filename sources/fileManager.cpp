#include "../headers/fileManager.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/fileOperationException.h"

#include <format>
#include <cmath>
#include <filesystem>
#include <array>
#include <vector>
#include <utility>
#include <system_error>

namespace
{
class TemporaryFilesCleanup
{
private:
    const std::array<std::filesystem::path, 4>& paths;

public:
    explicit TemporaryFilesCleanup(const std::array<std::filesystem::path, 4>& pathsTemp) noexcept
        : paths(pathsTemp)
    {
    }

    TemporaryFilesCleanup(const TemporaryFilesCleanup&) = delete;
    TemporaryFilesCleanup& operator=(const TemporaryFilesCleanup&) = delete;

    ~TemporaryFilesCleanup() noexcept
    {
        for (const auto& path : paths)
        {
            std::error_code error;
            std::filesystem::remove(path, error);
        }
    }
};
} // анонимное пространство имён

FileManager::FileManager(const std::filesystem::path& pathClientsTemp, const std::filesystem::path& pathSpecialistsTemp, const std::filesystem::path& pathCampaignsTemp, const std::filesystem::path& pathProjectsTemp)
    : pathClients(pathClientsTemp), pathSpecialists(pathSpecialistsTemp), pathCampaigns(pathCampaignsTemp), pathProjects(pathProjectsTemp)
{
    const std::array<std::filesystem::path, 4> paths = { pathClients, pathSpecialists, pathCampaigns, pathProjects };

    for (const auto& path : paths)
    {
        if (path.empty())
            throw FileOperationException("File path cannot be empty");

        std::filesystem::path filePath(path);
        std::filesystem::path directory = filePath.parent_path();

        if (!directory.empty())
        {
            std::error_code error;
            std::filesystem::create_directories(directory, error);

            if (error)
                throw FileOperationException(std::format("Cannot create directory '{}': {}", directory.string(), error.message()));
        }
    }
}

void FileManager::saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    const std::array<std::filesystem::path, 4> paths = { pathClients, pathSpecialists, pathCampaigns, pathProjects };
    std::array<std::filesystem::path, 4> tempPaths;

    for (std::size_t i = 0; i < paths.size(); ++i)
    {
        tempPaths[i] = paths[i];
        tempPaths[i] += ".tmp";
    }

    // Временные файлы удаляются при любом выходе из функции, в том числе при непредвиденных исключениях.
    const TemporaryFilesCleanup cleanupTemporaryFiles(tempPaths);

    saveClients(clients, tempPaths[0]);
    saveSpecialists(specialists, tempPaths[1]);
    saveCampaigns(campaigns, tempPaths[2]);
    saveProjects(projects, tempPaths[3]);

    std::vector<std::pair<std::filesystem::path, std::filesystem::path>> backups;
    std::vector<std::filesystem::path> installed;

    try
    {
        for (const auto& path : paths)
        {
            std::error_code error;
            bool exists = std::filesystem::exists(path, error);

            if (error)
                throw std::filesystem::filesystem_error("Cannot check data file", path, error);

            if (exists)
            {
                std::filesystem::path backupPath = path;
                backupPath += ".bak";
                std::filesystem::remove(backupPath, error);

                if (error)
                    throw std::filesystem::filesystem_error("Cannot remove old backup", backupPath, error);

                std::filesystem::rename(path, backupPath);
                backups.emplace_back(path, backupPath);
            }
        }

        for (std::size_t i = 0; i < paths.size(); ++i)
        {
            std::filesystem::rename(tempPaths[i], paths[i]);
            installed.push_back(paths[i]);
        }
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        for (const auto& path : installed)
        {
            std::error_code error;
            std::filesystem::remove(path, error);
        }

        for (auto it = backups.rbegin(); it != backups.rend(); ++it)
        {
            std::error_code error;
            std::filesystem::remove(it->first, error);
            error.clear();
            std::filesystem::rename(it->second, it->first, error);
        }

        for (const auto& path : tempPaths)
        {
            std::error_code error;
            std::filesystem::remove(path, error);
        }

        throw FileOperationException(std::format("Failed to replace saved data files: {}", e.what()));
    }

    for (const auto& [originalPath, backupPath] : backups)
    {
        std::error_code error;

        if (std::filesystem::exists(originalPath, error) && !error)
            std::filesystem::remove(backupPath, error);
    }
}

void FileManager::loadAll(Collection<Client>& clients, Collection<Specialist>& specialists, Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const
{
    const std::array<std::filesystem::path, 4> paths = { pathClients, pathSpecialists, pathCampaigns, pathProjects };
    std::size_t existingFiles{};

    for (const auto& path : paths)
    {
        std::error_code error;
        bool exists = std::filesystem::exists(path, error);

        if (error)
            throw FileOperationException(std::format("Cannot check data file '{}': {}", path.string(), error.message()));

        if (exists)
            ++existingFiles;
    }

    if (existingFiles == 0)
    {
        clients.clear();
        specialists.clear();
        campaigns.clear();
        projects.clear();
        return;
    }

    if (existingFiles != paths.size())
        throw FileOperationException("Some data files are missing. The saved data set is incomplete");

    Collection<Client> loadedClients;
    Collection<Specialist> loadedSpecialists;
    Collection<AdvertisingCampaign> loadedCampaigns;
    Collection<Project> loadedProjects;

    loadClients(loadedClients);
    loadSpecialists(loadedSpecialists);
    loadCampaigns(loadedCampaigns);
    loadProjects(loadedProjects);

    for (const auto& campaign : loadedCampaigns)
    {
        if (loadedClients.findById(campaign.getClientId()) == nullptr)
            throw FileOperationException(std::format("Client with ID {} for campaign {} was not found", campaign.getClientId(), campaign.getId()));
    }

    for (const auto& project : loadedProjects)
    {
        if (loadedCampaigns.findById(project.getCampaignId()) == nullptr)
            throw FileOperationException(std::format("Campaign with ID {} for project {} was not found", project.getCampaignId(), project.getId()));

        validateProjectSpecialists(project, loadedSpecialists);
    }

    clients = std::move(loadedClients);
    specialists = std::move(loadedSpecialists);
    campaigns = std::move(loadedCampaigns);
    projects = std::move(loadedProjects);
}

void FileManager::validateProjectSpecialists(const Project& project, const Collection<Specialist>& specialists) const
{
    for (const auto& service : project.getServices())
    {
        for (int specialistId : service->getSpecialistIds())
        {
            if (specialists.findById(specialistId) == nullptr)
                throw FileOperationException(std::format("Specialist with ID {} for service {} was not found", specialistId, service->getId()));
        }
    }
}

int FileManager::parseInt(const std::string& text, std::size_t lineNumber) const
{
    std::size_t processed{};
    int value{};

    try
    {
        value = std::stoi(text, &processed);
    }
    catch (const std::invalid_argument&)
    {
        throw FileOperationException(std::format("Invalid integer value at line {}", lineNumber));
    }
    catch (const std::out_of_range&)
    {
        throw FileOperationException(std::format("Integer value is out of range at line {}", lineNumber));
    }

    if (processed != text.size())
        throw FileOperationException(std::format("Invalid integer value at line {}", lineNumber));

    return value;
}

double FileManager::parseDouble(const std::string& text, std::size_t lineNumber) const
{
    std::size_t processed{};
    double value{};

    try
    {
        value = std::stod(text, &processed);
    }
    catch (const std::invalid_argument&)
    {
        throw FileOperationException(std::format("Invalid numeric value at line {}", lineNumber));
    }
    catch (const std::out_of_range&)
    {
        throw FileOperationException(std::format("Numeric value is out of range at line {}", lineNumber));
    }

    if (processed != text.size() || !std::isfinite(value))
        throw FileOperationException(std::format("Invalid numeric value at line {}", lineNumber));

    return value;
}

std::vector<std::string> FileManager::splitFields(const std::string& line)
{
    return TextFieldCodec::split(line);
}

void FileManager::removeCarriageReturn(std::string& line)
{
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
}

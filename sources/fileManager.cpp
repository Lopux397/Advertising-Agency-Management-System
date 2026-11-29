#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"

#include <format>
#include <cmath>

FileManager::FileManager(std::string_view pathClientsTemp, std::string_view pathSpecialistsTemp, std::string_view pathCampaignsTemp, std::string_view pathProjectsTemp)
    : pathClients(pathClientsTemp), pathSpecialists(pathSpecialistsTemp), pathCampaigns(pathCampaignsTemp), pathProjects(pathProjectsTemp)
{

}

void FileManager::saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    saveClients(clients);
    saveSpecialists(specialists);
    saveCampaigns(campaigns);
    saveProjects(projects);
}

void FileManager::loadAll(Collection<Client>& clients, Collection<Specialist>& specialists, Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const
{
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

        for (const auto& service : project.getServices())
        {
            for (int specialistId : service->getSpecialistIds())
            {
                if (loadedSpecialists.findById(specialistId) == nullptr)
                    throw FileOperationException(std::format("Specialist with ID {} for service {} was not found", specialistId, service->getId()));
            }
        }
    }

    clients = std::move(loadedClients);
    specialists = std::move(loadedSpecialists);
    campaigns = std::move(loadedCampaigns);
    projects = std::move(loadedProjects);
}

int FileManager::parseInt(const std::string& text, std::size_t lineNumber) const
{
    std::size_t processed{};
    int value{};

    try
    {
        value = std::stoi(text, &processed);
    }
    catch (const std::exception&)
    {
        throw FileOperationException(std::format("Invalid integer value at line {}", lineNumber));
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
    catch (const std::exception&)
    {
        throw FileOperationException(std::format("Invalid numeric value at line {}", lineNumber));
    }

    if (processed != text.size() || !std::isfinite(value))
        throw FileOperationException(std::format("Invalid numeric value at line {}", lineNumber));

    return value;
}

std::vector<std::string> FileManager::splitFields(const std::string& line)
{
    std::vector<std::string> fields;
    std::size_t start{};

    while (true)
    {
        std::size_t delimiter = line.find('#', start);

        if (delimiter == std::string::npos)
        {
            fields.push_back(line.substr(start));
            break;
        }

        fields.push_back(line.substr(start, delimiter - start));
        start = delimiter + 1;
    }

    return fields;
}
void FileManager::removeCarriageReturn(std::string& line)
{
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
}

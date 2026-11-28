#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>
#include <format>

FileManager::FileManager(std::string_view pathClientsTemp, std::string_view pathSpecialistsTemp, std::string_view pathCampaignsTemp, std::string_view pathProjectsTemp)
    : pathClients(pathClientsTemp), pathSpecialists(pathSpecialistsTemp), pathCampaigns(pathCampaignsTemp), pathProjects(pathProjectsTemp)
{

}

void FileManager::saveClients(const Collection<Client>& clients) const
{
    std::ofstream out(pathClients, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathClients));

    for (const auto& client : clients)
    {
        client.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathClients));

    out.close();
}

void FileManager::saveSpecialists(const Collection<Specialist>& specialists) const
{
    std::ofstream out(pathSpecialists, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathClients));

    for (const auto& specialist : specialists)
    {
        specialist.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathClients));

    out.close();
}

void FileManager::saveCampaigns(const Collection<AdvertisingCampaign>& campaigns) const
{
    std::ofstream out(pathCampaigns, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathClients));

    for (const auto& campaign : campaigns)
    {
        campaign.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathClients));

    out.close();
}

void FileManager::saveProjects(const Collection<Project>& projects) const
{
    std::ofstream out(pathProjects, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathClients));

    for (const auto& project : projects)
    {
        project.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathClients));

    out.close();

}

void FileManager::saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    saveClients(clients);
    saveSpecialists(specialists);
    saveCampaigns(campaigns);
    saveProjects(projects);
}

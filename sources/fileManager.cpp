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

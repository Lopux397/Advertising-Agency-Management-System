#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>
#include <format>
#include <sstream>
#include <vector>
#include <utility>
#include <cstddef>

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
void FileManager::loadClients(Collection<Client>& clients) const
{
    std::ifstream in(pathClients, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathClients));

    Collection<Client> loadedClients;

    std::string line;
    std::size_t lineNumber{};

    while (std::getline(in, line))
    {
        ++lineNumber;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty()) continue;

        std::istringstream ss(line);

        std::vector<std::string> fields;
        std::string field;

        while (std::getline(ss, field, '#'))
            fields.push_back(field);

        if (!line.empty() && line.back() == '#')
            fields.emplace_back();

        if (fields.size() != 5)
            throw FileOperationException(std::format("Invalid client record at line {}", lineNumber));

        int id = parseInt(fields[0], lineNumber);

        Client client = Client::restore(id, fields[1], fields[2], fields[3], fields[4]);

        if (!loadedClients.add(std::move(client)))
            throw FileOperationException(std::format("Duplicate client ID {} at line {}", id, lineNumber));
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathClients));

    clients = std::move(loadedClients);
}

void FileManager::saveSpecialists(const Collection<Specialist>& specialists) const
{
    std::ofstream out(pathSpecialists, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathSpecialists));

    for (const auto& specialist : specialists)
    {
        specialist.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathSpecialists));

    out.close();
}
void FileManager::loadSpecialists(Collection<Specialist>& specialists) const
{
    std::ifstream in(pathSpecialists, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathSpecialists));



    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathSpecialists));
}

void FileManager::saveCampaigns(const Collection<AdvertisingCampaign>& campaigns) const
{
    std::ofstream out(pathCampaigns, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathCampaigns));

    for (const auto& campaign : campaigns)
    {
        campaign.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathCampaigns));

    out.close();
}
void FileManager::loadCampaigns(Collection<AdvertisingCampaign>& campaigns) const
{
    std::ifstream in(pathCampaigns, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathCampaigns));



    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathCampaigns));
}

void FileManager::saveProjects(const Collection<Project>& projects) const
{
    std::ofstream out(pathProjects, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathProjects));

    for (const auto& project : projects)
    {
        project.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathProjects));

    out.close();
}
void FileManager::loadProjects(Collection<Project>& projects) const
{
    std::ifstream in(pathProjects, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathProjects));



    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathProjects));
}

void FileManager::saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    saveClients(clients);
    saveSpecialists(specialists);
    saveCampaigns(campaigns);
    saveProjects(projects);
}

int FileManager::parseInt(const std::string& text, std::size_t lineNumber) const
{
    std::size_t processed{};
    int id{};

    try
    {
        id = std::stoi(text, &processed);
    }
    catch (const std::exception&)
    {
        throw FileOperationException(std::format("Invalid client ID at line {}", lineNumber));
    }

    if (processed != text.size() || id <= 0)
        throw FileOperationException(std::format("Invalid client ID at line {}", lineNumber));

    return id;
}

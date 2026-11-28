#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"

#include <string>
#include <string_view>

class FileManager
{
private:
    std::string pathClients;
    std::string pathSpecialists;
    std::string pathCampaigns;
    std::string pathProjects;

    void saveClients(const Collection<Client>& clients) const;
public:
    explicit FileManager(std::string_view pathClientsTemp, std::string_view pathSpecialistsTemp, std::string_view pathCampaignsTemp, std::string_view pathProjectsTemp);


};
#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"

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
    void saveSpecialists(const Collection<Specialist>& specialists) const;
    void saveCampaigns(const Collection<AdvertisingCampaign>& campaigns) const;
    void saveProjects(const Collection<Project>& projects) const;
public:
    explicit FileManager(std::string_view pathClientsTemp, std::string_view pathSpecialistsTemp, std::string_view pathCampaignsTemp, std::string_view pathProjectsTemp);

    void saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const;
};
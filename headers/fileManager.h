#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"

#include <string>
#include <string_view>
#include <cstddef>
#include <vector>

class FileManager
{
private:
    std::string pathClients;
    std::string pathSpecialists;
    std::string pathCampaigns;
    std::string pathProjects;

    void saveClients(const Collection<Client>& clients, const std::string& path) const;
    void saveSpecialists(const Collection<Specialist>& specialists, const std::string& path) const;
    void saveCampaigns(const Collection<AdvertisingCampaign>& campaigns, const std::string& path) const;
    void saveProjects(const Collection<Project>& projects, const std::string& path) const;

    void loadClients(Collection<Client>& clients) const;
    void loadSpecialists(Collection<Specialist>& specialists) const;
    void loadCampaigns(Collection<AdvertisingCampaign>& campaigns) const;
    void loadProjects(Collection<Project>& projects) const;

    static std::vector<std::string> splitFields(const std::string& line);
    static void removeCarriageReturn(std::string& line);
    int parseInt(const std::string& text, std::size_t lineNumber) const;
    double parseDouble(const std::string& text, std::size_t lineNumber) const;
public:
    explicit FileManager(std::string_view pathClientsTemp, std::string_view pathSpecialistsTemp, std::string_view pathCampaignsTemp, std::string_view pathProjectsTemp);

    void saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const;
    void loadAll(Collection<Client>& clients, Collection<Specialist>& specialists, Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const;
};
#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"

#include <string>
#include <filesystem>
#include <unordered_set>
#include <string_view>
#include <cstddef>
#include <vector>

class FileManager
{
private:
    std::filesystem::path pathClients;
    std::filesystem::path pathSpecialists;
    std::filesystem::path pathCampaigns;
    std::filesystem::path pathProjects;

    void saveClients(const Collection<Client>& clients, const std::filesystem::path& path) const;
    void saveSpecialists(const Collection<Specialist>& specialists, const std::filesystem::path& path) const;
    void saveCampaigns(const Collection<AdvertisingCampaign>& campaigns, const std::filesystem::path& path) const;
    void saveProjects(const Collection<Project>& projects, const std::filesystem::path& path) const;

    void loadClients(Collection<Client>& clients) const;
    void loadSpecialists(Collection<Specialist>& specialists) const;
    void loadCampaigns(Collection<AdvertisingCampaign>& campaigns) const;
    void loadProjects(Collection<Project>& projects) const;

    static std::vector<std::string> splitFields(const std::string& line);
    static void removeCarriageReturn(std::string& line);
    int parseInt(const std::string& text, std::size_t lineNumber) const;
    double parseDouble(const std::string& text, std::size_t lineNumber) const;
    ServicePtr loadService(const std::vector<std::string>& fields, std::size_t& position, std::size_t lineNumber, std::unordered_set<int>& serviceIds) const;
    Project loadProjectRecord(const std::string& line, std::size_t lineNumber, std::unordered_set<int>& serviceIds) const;
    void validateProjectSpecialists(const Project& project, const Collection<Specialist>& specialists) const;
public:
    explicit FileManager(const std::filesystem::path& pathClientsTemp, const std::filesystem::path& pathSpecialistsTemp, const std::filesystem::path& pathCampaignsTemp, const std::filesystem::path& pathProjectsTemp);

    void saveAll(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const;
    void loadAll(Collection<Client>& clients, Collection<Specialist>& specialists, Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const;
};
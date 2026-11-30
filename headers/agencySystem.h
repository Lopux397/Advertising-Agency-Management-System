#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"
#include "../headers/fileManager.h"
#include "../headers/logger.h"
#include "../headers/clientManager.h"
#include "../headers/specialistManager.h"
#include "../headers/campaignManager.h"
#include "../headers/projectManager.h"

class AgencySystem
{
private:
    Collection<Client> clients;
    Collection<Specialist> specialists;
    Collection<AdvertisingCampaign> campaigns;
    Collection<Project> projects;

    FileManager fileManager
        {
            "D:/Advertising-Agency-Management-System/data/clients.txt",
            "D:/Advertising-Agency-Management-System/data/specialists.txt",
            "D:/Advertising-Agency-Management-System/data/campaigns.txt",
            "D:/Advertising-Agency-Management-System/data/projects.txt"
        };
    Logger logger{"D:/Advertising-Agency-Management-System/logs/agency.log"};

    ClientManager clientManager{clients, campaigns, logger};
    SpecialistManager specialistManager{specialists, projects, logger};
    CampaignManager campaignManager{campaigns, clients, projects, logger};
    ProjectManager projectManager{projects, campaigns, specialists, logger};
public:
    AgencySystem() = default;
    AgencySystem(const AgencySystem&) = delete;
    AgencySystem& operator=(const AgencySystem&) = delete;
    AgencySystem(AgencySystem&&) = delete;
    AgencySystem& operator=(AgencySystem&&) = delete;

    ClientManager& getClientManager() { return clientManager; }
    const ClientManager& getClientManager() const { return clientManager; }
    SpecialistManager& getSpecialistManager() { return specialistManager; }
    const SpecialistManager& getSpecialistManager() const { return specialistManager; }
    CampaignManager& getCampaignManager() { return campaignManager; }
    const CampaignManager& getCampaignManager() const { return campaignManager; }
    ProjectManager& getProjectManager() { return projectManager; }
    const ProjectManager& getProjectManager() const { return projectManager; }

    void saveAll() const;
    void loadAll();
    void logInfo(std::string_view message) const noexcept { logger.log(LogLevel::INFO, message); }
    void logWarning(std::string_view message) const noexcept { logger.log(LogLevel::WARNING, message); }
    void logError(std::string_view message) const noexcept { logger.log(LogLevel::ERROR, message); }
};

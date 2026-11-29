#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"
#include "../headers/fileManager.h"
#include "../headers/logger.h"
#include "../headers/projectReadinessChecker.h"

class AgencySystem
{
private:
    Collection<Client> clients;
    Collection<Specialist> specialists;
    Collection<AdvertisingCampaign> campaigns;
    Collection<Project> projects;

    FileManager fileManager;
    Logger logger;
    ProjectReadinessChecker readinessChecker;
public:


    int addClient(std::string_view name,std::string_view contactPerson,std::string_view phone,std::string_view email);
    void updateClient(int clientId,std::string_view name,std::string_view contactPerson,std::string_view phone,std::string_view email);
    void removeClient(int clientId);
    const Client* findClientById(int clientId) const;
    const Collection<Client>& getClients() const;


};
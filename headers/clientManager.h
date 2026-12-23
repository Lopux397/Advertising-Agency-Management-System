#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/clientInteraction.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/logger.h"

#include <string_view>
#include <vector>

class ClientManager
{
private:
    Collection<Client>& clients;
    const Collection<AdvertisingCampaign>& campaigns;
    const Collection<ClientInteraction>& interactions;
    Logger& logger;
public:
    // Сохраняет ссылки на коллекции клиентов и связанных объектов, которыми управляет менеджер.
    ClientManager(Collection<Client>& clientsTemp, const Collection<AdvertisingCampaign>& campaignsTemp,
                  const Collection<ClientInteraction>& interactionsTemp, Logger& loggerTemp)
        : clients(clientsTemp), campaigns(campaignsTemp), interactions(interactionsTemp), logger(loggerTemp) {}

    int addClient(std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email);
    void updateClient(int clientId, std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email);
    void removeClient(int clientId);
    const Client* findClientById(int clientId) const;
    const Collection<Client>& getClients() const;
    std::vector<const Client*> findClientsByName(std::string_view name) const;
    void sortClientsByName();
};

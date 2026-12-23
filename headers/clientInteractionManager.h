#pragma once

#include "../headers/collection.h"
#include "../headers/clientInteraction.h"
#include "../headers/client.h"
#include "../headers/user.h"
#include "../headers/logger.h"

#include <optional>
#include <string_view>
#include <vector>

class ClientInteractionManager
{
private:
    Collection<ClientInteraction>& interactions;
    const Collection<Client>& clients;
    const Collection<User>& users;
    Logger& logger;
public:
    // Сохраняет ссылки на историю взаимодействий, клиентов и пользователей.
    ClientInteractionManager(Collection<ClientInteraction>& interactionsTemp,
                             const Collection<Client>& clientsTemp,
                             const Collection<User>& usersTemp, Logger& loggerTemp)
        : interactions(interactionsTemp), clients(clientsTemp), users(usersTemp), logger(loggerTemp) {}

    int addInteraction(int clientId, const User& actor, InteractionType type,
                       const Date& date, std::string_view description,
                       std::optional<Date> nextContactDate = std::nullopt);
    std::vector<const ClientInteraction*> findByClient(int clientId) const;
    const Collection<ClientInteraction>& getInteractions() const;
};

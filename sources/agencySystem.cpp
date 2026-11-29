#include "../headers/agencySystem.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/validationException.h"

#include <format>

int AgencySystem::addClient(std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email)
{
    Client client(name, contactPerson, phone, email);

    int clientId = client.getId();

    if (!clients.add(std::move(client)))
        throw DuplicateEntityException("Client already exists");

    logger.log(LogLevel::INFO, std::format("Client created: ID = {}", std::to_string(clientId)));

    return clientId;
}
void AgencySystem::updateClient(int clientId, std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email)
{
    Client* client = clients.findById(clientId);

    if (client == nullptr)
        throw EntityNotFoundException("Client not found");

    client->setName(name);
    client->setContactPerson(contactPerson);
    client->setPhone(phone);
    client->setEmail(email);

    logger.log(LogLevel::INFO, std::format("Client updated: ID = {}", std::to_string(clientId)));
}
void AgencySystem::removeClient(int clientId)
{
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    for (const auto& campaign : campaigns)
    {
        if (campaign.getClientId() == clientId)
            throw ValidationException("Cannot delete client with existing campaigns");
    }

    clients.removeById(clientId);

    logger.log(LogLevel::INFO, std::format("Client removed: ID = {}", std::to_string(clientId)));
}
const Client* AgencySystem::findClientById(int clientId) const
{
    return clients.findById(clientId);
}
const Collection<Client>& AgencySystem::getClients() const
{
    return clients;
}
#include "../headers/clientManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include "../headers/validationUtils.h"
#include <algorithm>
#include <format>
#include <utility>

// Проверяет введённые сведения и добавляет нового клиента в коллекцию.
int ClientManager::addClient(std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email)
{
    Client client(name, contactPerson, phone, email);
    int clientId = client.getId();

    if (!clients.add(std::move(client)))
        throw DuplicateEntityException("Client already exists");

    logger.log(LogLevel::Info, std::format("Client created: ID = {}", clientId));
    return clientId;
}

// Обновляет контактные и основные данные существующего клиента.
void ClientManager::updateClient(int clientId, std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email)
{
    Client* client = clients.findById(clientId);

    if (client == nullptr)
        throw EntityNotFoundException("Client not found");
    // Проверяет все обязательные значения до изменения сохранённой сущности.
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Client name cannot be empty");
    if (ValidationUtils::isBlank(contactPerson))
        throw ValidationException("Client contact person cannot be empty");

    // Сначала полностью подготавливает новый объект. Если проверка или выделение памяти завершится ошибкой,
    // сохранённые данные клиента останутся без изменений.
    Client replacement = *client;
    replacement.setName(name);
    replacement.setContactPerson(contactPerson);
    replacement.setPhone(phone);
    replacement.setEmail(email);
    *client = std::move(replacement);

    logger.log(LogLevel::Info, std::format("Client updated: ID = {}", clientId));
}

// Удаляет клиента после проверки отсутствия связанных объектов, запрещающих удаление.
void ClientManager::removeClient(int clientId)
{
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    for (const auto& campaign : campaigns)
    {
        if (campaign.getClientId() == clientId)
            throw ValidationException("Cannot delete a client that has advertising campaigns");
    }
    for (const auto& interaction : interactions)
    {
        if (interaction.getClientId() == clientId)
            throw ValidationException("Cannot delete a client that has interaction history");
    }

    clients.removeById(clientId);
    logger.log(LogLevel::Info, std::format("Client removed: ID = {}", clientId));
}

// Находит клиента по идентификатору.
const Client* ClientManager::findClientById(int clientId) const
{
    return clients.findById(clientId);
}

// Возвращает коллекцию клиентов агентства.
const Collection<Client>& ClientManager::getClients() const
{
    return clients;
}

// Ищет клиентов по имени или названию организации.
std::vector<const Client*> ClientManager::findClientsByName(std::string_view name) const
{
    return std::as_const(clients).findIf([name](const Client& client)
    {
        return client.getName().contains(name);
    });
}
// Сортирует клиентов по названию или имени.
void ClientManager::sortClientsByName()
{
    clients.sort([](const Client& first, const Client& second)
    {
        return first.getName() < second.getName();
    });

    logger.log(LogLevel::Info, "Clients sorted by name");
}

#include "../headers/clientInteractionManager.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include "../exceptions/duplicateEntityException.h"

#include <format>
#include <utility>

// Добавляет взаимодействие.
int ClientInteractionManager::addInteraction(int clientId, const User& actor, InteractionType type,
                                             const Date& date, std::string_view description,
                                             std::optional<Date> nextContactDate)
{
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");
    Authorization::requirePermission(users, actor, Permission::ManageClients);

    ClientInteraction interaction(clientId, actor.getId(), type, date, description, nextContactDate);
    const int id = interaction.getId();
    if (!interactions.add(std::move(interaction)))
        throw DuplicateEntityException("Client interaction already exists");
    logger.log(LogLevel::Info, std::format("Client interaction created: ID = {}, client ID = {}", id, clientId));
    return id;
}
// Находит записи взаимодействия, относящиеся к указанному клиенту.
std::vector<const ClientInteraction*> ClientInteractionManager::findByClient(int clientId) const
{
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");
    return std::as_const(interactions).findIf([clientId](const ClientInteraction& item) { return item.getClientId() == clientId; });
}
// Возвращает историю взаимодействия с клиентами.
const Collection<ClientInteraction>& ClientInteractionManager::getInteractions() const { return interactions; }

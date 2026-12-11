#include "../headers/clientInteraction.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

bool isValidInteractionType(InteractionType type) noexcept
{
    switch (type)
    {
    case InteractionType::PhoneCall:
    case InteractionType::Meeting:
    case InteractionType::Email:
    case InteractionType::Negotiation:
    case InteractionType::Note: return true;
    }
    return false;
}

ClientInteraction::ClientInteraction(int clientIdTemp, int userIdTemp, InteractionType typeTemp,
                                     const Date& dateTemp, std::string_view descriptionTemp,
                                     std::optional<Date> nextContactDateTemp)
    : ClientInteraction(nextId++, clientIdTemp, userIdTemp, typeTemp, dateTemp,
                        descriptionTemp, nextContactDateTemp) {}

ClientInteraction::ClientInteraction(int idTemp, int clientIdTemp, int userIdTemp,
                                     InteractionType typeTemp, const Date& dateTemp,
                                     std::string_view descriptionTemp,
                                     std::optional<Date> nextContactDateTemp)
    : id(idTemp), clientId(clientIdTemp), userId(userIdTemp), type(typeTemp), date(dateTemp),
      description(descriptionTemp), nextContactDate(nextContactDateTemp)
{
    if (id <= 0 || clientId <= 0 || userId <= 0 || !isValidInteractionType(type) ||
        ValidationUtils::isBlank(description))
        throw ValidationException("Invalid client interaction data");
    if (nextContactDate && *nextContactDate < date)
        throw ValidationException("Next contact date cannot be earlier than interaction date");
    if (id >= nextId) nextId = id + 1;
}
int ClientInteraction::getId() const noexcept { return id; }
int ClientInteraction::getClientId() const noexcept { return clientId; }
int ClientInteraction::getUserId() const noexcept { return userId; }
InteractionType ClientInteraction::getType() const noexcept { return type; }
const Date& ClientInteraction::getDate() const noexcept { return date; }
std::string_view ClientInteraction::getDescription() const noexcept { return description; }
const std::optional<Date>& ClientInteraction::getNextContactDate() const noexcept { return nextContactDate; }
void ClientInteraction::save(std::ostream& os) const
{
    os << "CLIENT_INTERACTION#" << id << '#' << clientId << '#' << userId << '#'
       << static_cast<int>(type) << '#';
    date.save(os);
    os << '#' << TextFieldCodec::encode(description) << '#';
    if (nextContactDate) nextContactDate->save(os); else os << "-#-#-";
}
ClientInteraction ClientInteraction::restore(int idTemp, int clientIdTemp, int userIdTemp,
                                             InteractionType typeTemp, const Date& dateTemp,
                                             std::string_view descriptionTemp,
                                             std::optional<Date> nextContactDateTemp)
{
    return ClientInteraction(idTemp, clientIdTemp, userIdTemp, typeTemp, dateTemp,
                             descriptionTemp, nextContactDateTemp);
}

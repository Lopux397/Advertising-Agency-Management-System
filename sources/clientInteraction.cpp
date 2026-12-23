#include "../headers/clientInteraction.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

// Проверяет, входит ли тип взаимодействия в перечень поддерживаемых значений.
bool isValidInteractionType(InteractionType type) noexcept
{
    using enum InteractionType;
    switch (type)
    {
    case PhoneCall:
    case Meeting:
    case Email:
    case Negotiation:
    case Note: return true;
    }
    return false;
}

// Создаёт запись об общении с клиентом и сохраняет тип, дату и описание контакта.
ClientInteraction::ClientInteraction(int clientIdTemp, int userIdTemp, InteractionType typeTemp,
                                     const Date& dateTemp, std::string_view descriptionTemp,
                                     std::optional<Date> nextContactDateTemp)
    : ClientInteraction(nextId++, clientIdTemp, userIdTemp, typeTemp, dateTemp,
                        descriptionTemp, nextContactDateTemp) {}

// Создаёт запись об общении с клиентом и сохраняет тип, дату и описание контакта.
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
// Возвращает идентификатор объекта.
int ClientInteraction::getId() const noexcept { return id; }
// Возвращает идентификатор клиента, связанного с объектом.
int ClientInteraction::getClientId() const noexcept { return clientId; }
// Возвращает идентификатор пользователя, создавшего запись взаимодействия или другой объект.
int ClientInteraction::getUserId() const noexcept { return userId; }
// Возвращает тип текущего объекта для дальнейшей обработки или отображения.
InteractionType ClientInteraction::getType() const noexcept { return type; }
// Возвращает дату создания или регистрации записи.
const Date& ClientInteraction::getDate() const noexcept { return date; }
// Возвращает описание объекта.
std::string_view ClientInteraction::getDescription() const noexcept { return description; }
// Возвращает дату следующего запланированного контакта с клиентом, если она задана.
const std::optional<Date>& ClientInteraction::getNextContactDate() const noexcept { return nextContactDate; }
// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void ClientInteraction::save(std::ostream& os) const
{
    os << "CLIENT_INTERACTION#" << id << '#' << clientId << '#' << userId << '#'
       << std::to_underlying(type) << '#';
    date.save(os);
    os << '#' << TextFieldCodec::encode(description) << '#';
    if (nextContactDate) nextContactDate->save(os); else os << "-#-#-";
}
// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
ClientInteraction ClientInteraction::restore(int idTemp, int clientIdTemp, int userIdTemp,
                                             InteractionType typeTemp, const Date& dateTemp,
                                             std::string_view descriptionTemp,
                                             std::optional<Date> nextContactDateTemp)
{
    return ClientInteraction(idTemp, clientIdTemp, userIdTemp, typeTemp, dateTemp,
                             descriptionTemp, nextContactDateTemp);
}

#include "../headers/client.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

// Создаёт объект клиента и инициализирует его контактные данные.
Client::Client() : id(nextId++) {}
// Создаёт объект клиента и инициализирует его контактные данные.
Client::Client(std::string_view nameTemp, std::string_view contactPersonTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(nextId++), name(nameTemp), contactPerson(contactPersonTemp), phone(phoneTemp), email(emailTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Client name cannot be empty");
    if (ValidationUtils::isBlank(contactPersonTemp))
        throw ValidationException("Client contact person cannot be empty");
}
// Создаёт объект клиента и инициализирует его контактные данные.
Client::Client(int idTemp, std::string_view nameTemp, std::string_view contactPersonTemp, std::string_view phoneTemp, std::string_view emailTemp) :
    id(idTemp), name(nameTemp), contactPerson(contactPersonTemp), phone(phoneTemp), email(emailTemp)
{
    if (idTemp <= 0)
        throw ValidationException("Invalid client ID");
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Client name cannot be empty");
    if (ValidationUtils::isBlank(contactPersonTemp))
        throw ValidationException("Client contact person cannot be empty");

    if (idTemp >= nextId)
        nextId = idTemp + 1;
}

// Возвращает идентификатор объекта.
int Client::getId() const { return id; }
// Возвращает имя или название объекта.
std::string_view Client::getName() const { return name; }
// Возвращает имя контактного лица клиента.
std::string_view Client::getContactPerson() const { return contactPerson; }
// Возвращает контактный телефон.
std::string_view Client::getPhone() const { return phone; }
// Возвращает адрес электронной почты.
std::string_view Client::getEmail() const { return email; }

// Изменяет имя или название объекта после проверки введённого значения.
void Client::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Client name cannot be empty");
    name = nameTemp;
}
// Изменяет имя контактного лица клиента.
void Client::setContactPerson(std::string_view contactPersonTemp)
{
    if (ValidationUtils::isBlank(contactPersonTemp))
        throw ValidationException("Client contact person cannot be empty");
    contactPerson = contactPersonTemp;
}
// Изменяет контактный телефон.
void Client::setPhone(std::string_view phoneTemp) { phone = phoneTemp; }
// Изменяет адрес электронной почты.
void Client::setEmail(std::string_view emailTemp) { email = emailTemp; }

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Client::save(std::ostream& os) const
{
    os << "CLIENT#";
    os << id << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(contactPerson) << "#";
    os << TextFieldCodec::encode(phone) << "#";
    os << TextFieldCodec::encode(email);
}

// Сравнивает два объекта по полям, определяющим их равенство.
bool Client::operator== (const Client& client) const
{
    return id == client.id;
}


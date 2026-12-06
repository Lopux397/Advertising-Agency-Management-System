#include "../headers/client.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

Client::Client() : id(nextId++) {}
Client::Client(std::string_view nameTemp, std::string_view contactPersonTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(nextId++), name(nameTemp), contactPerson(contactPersonTemp), phone(phoneTemp), email(emailTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Client name cannot be empty");
    if (ValidationUtils::isBlank(contactPersonTemp))
        throw ValidationException("Client contact person cannot be empty");
}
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

int Client::getId() const { return id; }
std::string_view Client::getName() const { return name; }
std::string_view Client::getContactPerson() const { return contactPerson; }
std::string_view Client::getPhone() const { return phone; }
std::string_view Client::getEmail() const { return email; }

void Client::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Client name cannot be empty");
    name = nameTemp;
}
void Client::setContactPerson(std::string_view contactPersonTemp)
{
    if (ValidationUtils::isBlank(contactPersonTemp))
        throw ValidationException("Client contact person cannot be empty");
    contactPerson = contactPersonTemp;
}
void Client::setPhone(std::string_view phoneTemp) { phone = phoneTemp; }
void Client::setEmail(std::string_view emailTemp) { email = emailTemp; }

void Client::save(std::ostream& os) const
{
    os << "CLIENT#";
    os << id << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(contactPerson) << "#";
    os << TextFieldCodec::encode(phone) << "#";
    os << TextFieldCodec::encode(email);
}

bool Client::operator== (const Client& client) const
{
    return id == client.id;
}


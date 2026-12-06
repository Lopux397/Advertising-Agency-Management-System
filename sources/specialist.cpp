#include "../headers/specialist.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <iostream>
#include <utility>

namespace
{
bool isValidSpecialistType(SpecialistType type)
{
    using enum SpecialistType;
    switch (type)
    {
    case Designer:
    case Marketer:
    case Copywriter:
        return true;
    case Unspecified:
        return false;
    }
    return false;
}

void validateSpecialist(std::string_view name, SpecialistType specialization)
{
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Specialist name cannot be empty");
    if (!isValidSpecialistType(specialization))
        throw ValidationException("A valid specialist type must be selected");
}
} // анонимное пространство имён

Specialist::Specialist() : id(nextId++) {}
Specialist::Specialist(std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(nextId++), name(nameTemp), specialization(specializationTemp), phone(phoneTemp), email(emailTemp)
{
    validateSpecialist(nameTemp, specializationTemp);
}
Specialist::Specialist(int idTemp, std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(idTemp), name(nameTemp), specialization(specializationTemp), phone(phoneTemp), email(emailTemp)
{
    if (idTemp <= 0)
        throw ValidationException("Invalid specialist ID");
    validateSpecialist(nameTemp, specializationTemp);

    if (idTemp >= nextId)
        nextId = idTemp + 1;
}

int Specialist::getId() const { return id; }
std::string_view Specialist::getName() const { return name; }
SpecialistType Specialist::getSpecialization() const { return specialization; }
std::string_view Specialist::getPhone() const { return phone; }
std::string_view Specialist::getEmail() const { return email; }

void Specialist::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Specialist name cannot be empty");
    name = nameTemp;
}
void Specialist::setSpecialization(SpecialistType specializationTemp)
{
    if (!isValidSpecialistType(specializationTemp))
        throw ValidationException("A valid specialist type must be selected");
    specialization = specializationTemp;
}
void Specialist::setPhone(std::string_view phoneTemp) { phone = phoneTemp; }
void Specialist::setEmail(std::string_view emailTemp) { email = emailTemp; }

void Specialist::save(std::ostream& os) const
{
    os << "SPECIALIST#";
    os << id << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << std::to_underlying(specialization) << "#";
    os << TextFieldCodec::encode(phone) << "#";
    os << TextFieldCodec::encode(email);
}
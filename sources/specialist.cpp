#include "../headers/specialist.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/validationException.h"

#include <iostream>
#include <utility>

Specialist::Specialist() : id(nextId++) {}
Specialist::Specialist(std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(nextId++), name(nameTemp), specialization(specializationTemp), phone(phoneTemp), email(emailTemp) {}
Specialist::Specialist(int idTemp, std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(idTemp), name(nameTemp), specialization(specializationTemp), phone(phoneTemp), email(emailTemp)
{
    if (idTemp <= 0)
        throw ValidationException("Invalid client ID");

    if (idTemp >= nextId)
        nextId = idTemp + 1;
}

int Specialist::getId() const { return id; }
std::string_view Specialist::getName() const { return name; }
SpecialistType Specialist::getSpecialization() const { return specialization; }
std::string_view Specialist::getPhone() const { return phone; }
std::string_view Specialist::getEmail() const { return email; }

void Specialist::setName(std::string_view nameTemp) { name = nameTemp; }
void Specialist::setSpecialization(SpecialistType specializationTemp) { specialization = specializationTemp; }
void Specialist::setPhone(std::string_view phoneTemp) { phone = phoneTemp; }
void Specialist::setEmail(std::string_view emailTemp) { email = emailTemp; }

void Specialist::save(std::ostream& os) const
{
    os << id << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << std::to_underlying(specialization)<< "#";
    os << TextFieldCodec::encode(phone) << "#";
    os << TextFieldCodec::encode(email);
}
#include "../headers/service.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <algorithm>
#include <ranges>
#include <iostream>
#include <unordered_set>

namespace
{
void validateServiceData(std::string_view name, const std::vector<int>& specialistIds)
{
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Service name cannot be empty");

    std::unordered_set<int> uniqueIds;
    for (int specialistId : specialistIds)
    {
        if (specialistId <= 0)
            throw ValidationException("Specialist ID must be positive");
        if (!uniqueIds.insert(specialistId).second)
            throw ValidationException("A specialist cannot be assigned to the same service twice");
    }
}
} // анонимное пространство имён

Service::Service(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp)
    : id(nextId++), name(nameTemp), description(descriptionTemp), specialistIds(specialistIdsTemp)
{
    validateServiceData(nameTemp, specialistIdsTemp);
}
Service::Service(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp)
    : id(idTemp), name(nameTemp), description(descriptionTemp), specialistIds(specialistIdsTemp)
{
    if (idTemp <= 0)
        throw ValidationException("Invalid service ID");
    validateServiceData(nameTemp, specialistIdsTemp);

    if (idTemp >= nextId)
        nextId = idTemp + 1;
}

int Service::getId() const { return id; }
std::string_view Service::getName() const { return name; }
std::string_view Service::getDescription() const { return description; }
const std::vector<int>& Service::getSpecialistIds() const { return specialistIds; }

void Service::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Service name cannot be empty");
    name = nameTemp;
}
void Service::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }

void Service::save(std::ostream& os) const
{
    os << id << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(description) << "#";

    os << specialistIds.size();

    for (int specialistId : specialistIds)
        os << '#' << specialistId;
}

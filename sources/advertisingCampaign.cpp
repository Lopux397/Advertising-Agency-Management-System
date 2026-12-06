#include "../headers/advertisingCampaign.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <iostream>
#include <utility>

namespace
{
bool isValidCampaignStatus(CampaignStatus status)
{
    using enum CampaignStatus;
    switch (status)
    {
    case Planned:
    case Active:
    case Completed:
    case Suspended:
        return true;
    }
    return false;
}

void validateCampaignData(int clientId, std::string_view name, CampaignStatus status)
{
    if (clientId <= 0)
        throw ValidationException("Invalid campaign client ID");
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Campaign name cannot be empty");
    if (!isValidCampaignStatus(status))
        throw ValidationException("Invalid campaign status");
}
} // анонимное пространство имён

AdvertisingCampaign::AdvertisingCampaign(int clientIdTemp,const Budget& budgetTemp, std::string_view nameTemp, std::string_view descriptionTemp, const Date& startDateTemp, const Date& endDateTemp, CampaignStatus statusTemp)
    : id(nextId++) , clientId(clientIdTemp), budget(budgetTemp), name(nameTemp), description(descriptionTemp), startDate(startDateTemp), endDate(endDateTemp), status(statusTemp)
{
    validateCampaignData(clientIdTemp, nameTemp, statusTemp);
    if (endDate < startDate)
        throw ValidationException("End date cannot be earlier than start date");
}
AdvertisingCampaign::AdvertisingCampaign(RestoreData data)
    : id(data.id), clientId(data.clientId), budget(std::move(data.budget)), name(std::move(data.name)), description(std::move(data.description)), startDate(data.startDate), endDate(data.endDate), status(data.status)
{
    validateCampaignData(clientId, name, status);
    if (endDate < startDate)
        throw ValidationException("End date cannot be earlier than start date");

    if (id <= 0)
        throw ValidationException("Invalid campaign ID");

    if (id >= nextId)
        nextId = id + 1;
}

int AdvertisingCampaign::getId() const { return id; }
int AdvertisingCampaign::getClientId() const { return clientId; }
Budget& AdvertisingCampaign::getBudget() { return budget; }
const Budget& AdvertisingCampaign::getBudget() const { return budget; }
std::string_view AdvertisingCampaign::getName() const { return name; }
std::string_view AdvertisingCampaign::getDescription() const { return description; }
const Date& AdvertisingCampaign::getStartDate() const { return startDate; }
const Date& AdvertisingCampaign::getEndDate() const { return endDate; }
CampaignStatus AdvertisingCampaign::getStatus() const { return status; }

void AdvertisingCampaign::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Campaign name cannot be empty");
    name = nameTemp;
}
void AdvertisingCampaign::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }
void AdvertisingCampaign::setStartDate(const Date& startDateTemp)
{
    if (startDateTemp > endDate)
        throw ValidationException("Start date cannot be later than end date");

    startDate = startDateTemp;
}
void AdvertisingCampaign::setEndDate(const Date& endDateTemp)
{
    if (endDateTemp < startDate)
        throw ValidationException("End date cannot be earlier than start date");

    endDate = endDateTemp;
}
void AdvertisingCampaign::setStatus(CampaignStatus statusTemp)
{
    if (!isValidCampaignStatus(statusTemp))
        throw ValidationException("Invalid campaign status");
    status = statusTemp;
}
void AdvertisingCampaign::setPeriod(const Date& startDateTemp, const Date& endDateTemp)
{
    if (startDateTemp > endDateTemp)
        throw ValidationException("Start date cannot be later than end date");

    startDate = startDateTemp;
    endDate = endDateTemp;
}

void AdvertisingCampaign::save(std::ostream& os) const
{
    os << "CAMPAIGN#";
    os << id << "#";
    os << clientId << "#";
    budget.save(os);
    os << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(description) << "#";
    startDate.save(os);
    os << "#";
    endDate.save(os);
    os << "#";
    os << std::to_underlying(status);
}

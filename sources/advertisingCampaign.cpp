#include "../headers/advertisingCampaign.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/validationException.h"

#include <iostream>
#include <utility>

AdvertisingCampaign::AdvertisingCampaign(int clientIdTemp,const Budget& budgetTemp, std::string_view nameTemp, std::string_view descriptionTemp, const Date& startDateTemp, const Date& endDateTemp, CampaignStatus statusTemp)
    : id(nextId++) , clientId(clientIdTemp), budget(budgetTemp), name(nameTemp), description(descriptionTemp), startDate(startDateTemp), endDate(endDateTemp), status(statusTemp)
{
    if (endDate < startDate)
        throw ValidationException("End date cannot be earlier than start date");
}
AdvertisingCampaign::AdvertisingCampaign(int idTemp, int clientIdTemp,const Budget& budgetTemp, std::string_view nameTemp, std::string_view descriptionTemp, const Date& startDateTemp, const Date& endDateTemp, CampaignStatus statusTemp)
    : id(idTemp), clientId(clientIdTemp), budget(budgetTemp), name(nameTemp), description(descriptionTemp), startDate(startDateTemp), endDate(endDateTemp), status(statusTemp)
{
    if (endDate < startDate)
        throw ValidationException("End date cannot be earlier than start date");

    if (idTemp <= 0)
        throw ValidationException("Invalid client ID");

    if (idTemp >= nextId)
        nextId = idTemp + 1;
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

void AdvertisingCampaign::setName(std::string_view nameTemp) { name = nameTemp; }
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
void AdvertisingCampaign::setStatus(CampaignStatus statusTemp) { status = statusTemp; }
void AdvertisingCampaign::setPeriod(const Date& startDateTemp, const Date& endDateTemp)
{
    if (startDateTemp > endDateTemp)
        throw ValidationException("Start date cannot be later than end date");

    startDate = startDateTemp;
    endDate = endDateTemp;
}

void AdvertisingCampaign::save(std::ostream& os) const
{
    os << id << "#";
    os << clientId << "#";
    budget.save(os);
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(description) << "#";
    startDate.save(os);
    endDate.save(os);
    os << std::to_underlying(status);
}

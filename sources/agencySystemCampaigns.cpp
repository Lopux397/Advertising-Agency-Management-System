#include "../headers/agencySystem.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <utility>

int AgencySystem::addCampaign(int clientId, const Budget& budget, std::string_view name, std::string_view description, const Date& startDate, const Date& endDate, CampaignStatus status)
{
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    AdvertisingCampaign campaign(clientId, budget, name, description, startDate, endDate, status);
    int campaignId = campaign.getId();

    if (!campaigns.add(std::move(campaign)))
        throw DuplicateEntityException("Campaign already exists");

    logger.log(LogLevel::INFO, std::format("Campaign created: ID = {}", campaignId));
    return campaignId;
}

void AgencySystem::updateCampaign(int campaignId, std::string_view name, std::string_view description)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setName(name);
    campaign->setDescription(description);

    logger.log(LogLevel::INFO, std::format("Campaign updated: ID = {}", campaignId));
}

void AgencySystem::removeCampaign(int campaignId)
{
    if (campaigns.findById(campaignId) == nullptr)
        throw EntityNotFoundException("Campaign not found");

    for (const auto& project : projects)
    {
        if (project.getCampaignId() == campaignId)
            throw ValidationException("Cannot delete campaign with existing projects");
    }

    campaigns.removeById(campaignId);
    logger.log(LogLevel::INFO, std::format("Campaign removed: ID = {}", campaignId));
}

const AdvertisingCampaign* AgencySystem::findCampaignById(int campaignId) const
{
    return campaigns.findById(campaignId);
}

const Collection<AdvertisingCampaign>& AgencySystem::getCampaigns() const
{
    return campaigns;
}

void AgencySystem::changeCampaignClient(int campaignId, int newClientId)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (clients.findById(newClientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    campaign->clientId = newClientId;
    logger.log(LogLevel::INFO, std::format("Campaign client changed: campaign ID = {}, client ID = {}", campaignId, newClientId));
}

void AgencySystem::setCampaignStatus(int campaignId, CampaignStatus status)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setStatus(status);
    logger.log(LogLevel::INFO, std::format("Campaign status changed: ID = {}", campaignId));
}

void AgencySystem::setCampaignPeriod(int campaignId, const Date& startDate, const Date& endDate)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setPeriod(startDate, endDate);
    logger.log(LogLevel::INFO, std::format("Campaign period changed: ID = {}", campaignId));
}

void AgencySystem::sortCampaignsByStartDate()
{
    campaigns.sort([](const AdvertisingCampaign& first, const AdvertisingCampaign& second)
    {
        return first.getStartDate() < second.getStartDate();
    });

    logger.log(LogLevel::INFO, "Campaigns sorted by start date");
}

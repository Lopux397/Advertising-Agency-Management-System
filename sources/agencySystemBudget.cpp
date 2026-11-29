#include "../headers/agencySystem.h"
#include "../exceptions/entityNotFoundException.h"
#include <format>

void AgencySystem::setCampaignBudget(int campaignId, double amount)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->getBudget().setAllocatedAmount(amount);
    logger.log(LogLevel::INFO, std::format("Campaign budget changed: ID = {}, amount = {}", campaignId, amount));
}

void AgencySystem::addCampaignExpense(int campaignId, double amount)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->getBudget().addExpense(amount);
    logger.log(LogLevel::INFO, std::format("Campaign expense added: ID = {}, amount = {}", campaignId, amount));
}

double AgencySystem::getCampaignRemainingBudget(int campaignId) const
{
    const AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    return campaign->getBudget().getRemainingAmount();
}

double AgencySystem::getCampaignSpentAmount(int campaignId) const
{
    const AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    return campaign->getBudget().getSpentAmount();
}

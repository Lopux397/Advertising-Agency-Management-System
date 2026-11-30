#include "../headers/campaignManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <utility>

int CampaignManager::addCampaign(int clientId, const Budget& budget, std::string_view name, std::string_view description, const Date& startDate, const Date& endDate, CampaignStatus status)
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

void CampaignManager::updateCampaign(int campaignId, std::string_view name, std::string_view description)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    AdvertisingCampaign replacement = *campaign;
    replacement.setName(name);
    replacement.setDescription(description);
    *campaign = std::move(replacement);

    logger.log(LogLevel::INFO, std::format("Campaign updated: ID = {}", campaignId));
}

void CampaignManager::updateCampaignDetails(int campaignId, int clientId, std::string_view name,
                                               std::string_view description, const Date& startDate,
                                               const Date& endDate, CampaignStatus status,
                                               double allocatedBudget)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);
    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    // Apply every potentially failing validation to a copy. The live campaign
    // is changed only after the replacement is completely valid.
    AdvertisingCampaign replacement = *campaign;
    replacement.setName(name);
    replacement.setDescription(description);
    replacement.setPeriod(startDate, endDate);
    replacement.setStatus(status);
    replacement.getBudget().setAllocatedAmount(allocatedBudget);
    replacement.clientId = clientId;

    *campaign = std::move(replacement);
    logger.log(LogLevel::INFO, std::format("Campaign updated: ID = {}", campaignId));
}

void CampaignManager::removeCampaign(int campaignId)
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

const AdvertisingCampaign* CampaignManager::findCampaignById(int campaignId) const
{
    return campaigns.findById(campaignId);
}

const Collection<AdvertisingCampaign>& CampaignManager::getCampaigns() const
{
    return campaigns;
}

void CampaignManager::changeCampaignClient(int campaignId, int newClientId)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (clients.findById(newClientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    campaign->clientId = newClientId;
    logger.log(LogLevel::INFO, std::format("Campaign client changed: campaign ID = {}, client ID = {}", campaignId, newClientId));
}

void CampaignManager::setCampaignStatus(int campaignId, CampaignStatus status)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setStatus(status);
    logger.log(LogLevel::INFO, std::format("Campaign status changed: ID = {}", campaignId));
}

void CampaignManager::setCampaignPeriod(int campaignId, const Date& startDate, const Date& endDate)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setPeriod(startDate, endDate);
    logger.log(LogLevel::INFO, std::format("Campaign period changed: ID = {}", campaignId));
}

void CampaignManager::sortCampaignsByStartDate()
{
    campaigns.sort([](const AdvertisingCampaign& first, const AdvertisingCampaign& second)
    {
        return first.getStartDate() < second.getStartDate();
    });

    logger.log(LogLevel::INFO, "Campaigns sorted by start date");
}

void CampaignManager::setCampaignBudget(int campaignId, double amount)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->getBudget().setAllocatedAmount(amount);
    logger.log(LogLevel::INFO, std::format("Campaign budget changed: ID = {}, amount = {}", campaignId, amount));
}

void CampaignManager::addCampaignExpense(int campaignId, double amount)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->getBudget().addExpense(amount);
    logger.log(LogLevel::INFO, std::format("Campaign expense added: ID = {}, amount = {}", campaignId, amount));
}

double CampaignManager::getCampaignRemainingBudget(int campaignId) const
{
    const AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    return campaign->getBudget().getRemainingAmount();
}

double CampaignManager::getCampaignSpentAmount(int campaignId) const
{
    const AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    return campaign->getBudget().getSpentAmount();
}

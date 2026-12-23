#include "../headers/campaignManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <utility>

// Проверяет данные и создаёт новую рекламную кампанию, связанную с клиентом.
int CampaignManager::addCampaign(int clientId, const Budget& budget, std::string_view name, std::string_view description, const Date& startDate, const Date& endDate, CampaignStatus status)
{
    if (clients.findById(clientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    AdvertisingCampaign campaign(clientId, budget, name, description, startDate, endDate, status);
    int campaignId = campaign.getId();

    if (!campaigns.add(std::move(campaign)))
        throw DuplicateEntityException("Campaign already exists");

    logger.log(LogLevel::Info, std::format("Campaign created: ID = {}", campaignId));
    return campaignId;
}

// Обновляет название и описание существующей рекламной кампании.
void CampaignManager::updateCampaign(int campaignId, std::string_view name, std::string_view description)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    AdvertisingCampaign replacement = *campaign;
    replacement.setName(name);
    replacement.setDescription(description);
    *campaign = std::move(replacement);

    logger.log(LogLevel::Info, std::format("Campaign updated: ID = {}", campaignId));
}

// Изменяет основные параметры кампании с проверкой новых значений и связанных данных.
void CampaignManager::updateCampaignDetails(int campaignId, const CampaignUpdateData& update)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);
    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (clients.findById(update.clientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    // Полностью проверяет заменяемые данные до изменения сохранённой кампании.
    AdvertisingCampaign replacement = *campaign;
    replacement.setName(update.name);
    replacement.setDescription(update.description);
    replacement.setPeriod(update.startDate, update.endDate);
    replacement.setStatus(update.status);
    replacement.getBudget().setAllocatedAmount(update.allocatedBudget);
    replacement.clientId = update.clientId;

    *campaign = std::move(replacement);
    logger.log(LogLevel::Info, std::format("Campaign updated: ID = {}", campaignId));
}

// Удаляет рекламную кампанию после проверки связанных проектов и расходов.
void CampaignManager::removeCampaign(int campaignId)
{
    if (campaigns.findById(campaignId) == nullptr)
        throw EntityNotFoundException("Campaign not found");

    for (const auto& project : projects)
    {
        if (project.getCampaignId() == campaignId)
            throw ValidationException("Cannot delete a campaign that has projects");
    }
    for (const auto& expense : expenses)
    {
        if (expense.getCampaignId() == campaignId)
            throw ValidationException("Cannot delete a campaign that has recorded expenses");
    }

    campaigns.removeById(campaignId);
    logger.log(LogLevel::Info, std::format("Campaign removed: ID = {}", campaignId));
}

// Находит рекламную кампанию по её идентификатору.
const AdvertisingCampaign* CampaignManager::findCampaignById(int campaignId) const
{
    return campaigns.findById(campaignId);
}

// Возвращает коллекцию рекламных кампаний.
const Collection<AdvertisingCampaign>& CampaignManager::getCampaigns() const
{
    return campaigns;
}

// Изменяет клиента, связанного с рекламной кампанией, после проверки нового идентификатора.
void CampaignManager::changeCampaignClient(int campaignId, int newClientId)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (clients.findById(newClientId) == nullptr)
        throw EntityNotFoundException("Client not found");

    campaign->clientId = newClientId;
    logger.log(LogLevel::Info, std::format("Campaign client changed: campaign ID = {}, client ID = {}", campaignId, newClientId));
}

// Изменяет статус рекламной кампании.
void CampaignManager::setCampaignStatus(int campaignId, CampaignStatus status)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setStatus(status);
    logger.log(LogLevel::Info, std::format("Campaign status changed: ID = {}", campaignId));
}

// Устанавливает период проведения рекламной кампании и проверяет даты.
void CampaignManager::setCampaignPeriod(int campaignId, const Date& startDate, const Date& endDate)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->setPeriod(startDate, endDate);
    logger.log(LogLevel::Info, std::format("Campaign period changed: ID = {}", campaignId));
}

// Сортирует кампании по дате начала проведения.
void CampaignManager::sortCampaignsByStartDate()
{
    campaigns.sort([](const AdvertisingCampaign& first, const AdvertisingCampaign& second)
    {
        return first.getStartDate() < second.getStartDate();
    });

    logger.log(LogLevel::Info, "Campaigns sorted by start date");
}

// Устанавливает выделенный бюджет рекламной кампании.
void CampaignManager::setCampaignBudget(int campaignId, double amount)
{
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    campaign->getBudget().setAllocatedAmount(amount);
    logger.log(LogLevel::Info, std::format("Campaign budget changed: ID = {}, amount = {}", campaignId, amount));
}

// Возвращает остаток бюджета рекламной кампании.
double CampaignManager::getCampaignRemainingBudget(int campaignId) const
{
    const AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    return campaign->getBudget().getRemainingAmount();
}

// Возвращает сумму фактических расходов рекламной кампании.
double CampaignManager::getCampaignSpentAmount(int campaignId) const
{
    const AdvertisingCampaign* campaign = campaigns.findById(campaignId);

    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    return campaign->getBudget().getSpentAmount();
}

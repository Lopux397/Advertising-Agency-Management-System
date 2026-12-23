#pragma once

#include "../headers/collection.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/campaignExpense.h"
#include "../headers/client.h"
#include "../headers/project.h"
#include "../headers/logger.h"

#include <string>
#include <string_view>

struct CampaignUpdateData
{
    int clientId{};
    std::string name;
    std::string description;
    Date startDate;
    Date endDate;
    CampaignStatus status{CampaignStatus::Planned};
    double allocatedBudget{};
};

class CampaignManager
{
private:
    Collection<AdvertisingCampaign>& campaigns;
    const Collection<Client>& clients;
    const Collection<Project>& projects;
    const Collection<CampaignExpense>& expenses;
    Logger& logger;
public:
    // Сохраняет ссылки на кампании и связанные коллекции, необходимые для управления ими.
    CampaignManager(Collection<AdvertisingCampaign>& campaignsTemp, const Collection<Client>& clientsTemp,
                    const Collection<Project>& projectsTemp, const Collection<CampaignExpense>& expensesTemp,
                    Logger& loggerTemp)
        : campaigns(campaignsTemp), clients(clientsTemp), projects(projectsTemp), expenses(expensesTemp), logger(loggerTemp) {}

    int addCampaign(int clientId, const Budget& budget, std::string_view name, std::string_view description, const Date& startDate, const Date& endDate, CampaignStatus status);
    void updateCampaign(int campaignId, std::string_view name, std::string_view description);
    void updateCampaignDetails(int campaignId, const CampaignUpdateData& update);
    void removeCampaign(int campaignId);
    const AdvertisingCampaign* findCampaignById(int campaignId) const;
    const Collection<AdvertisingCampaign>& getCampaigns() const;
    void changeCampaignClient(int campaignId, int newClientId);
    void setCampaignStatus(int campaignId, CampaignStatus status);
    void setCampaignPeriod(int campaignId, const Date& startDate, const Date& endDate);
    void sortCampaignsByStartDate();

    void setCampaignBudget(int campaignId, double amount);
    double getCampaignRemainingBudget(int campaignId) const;
    double getCampaignSpentAmount(int campaignId) const;
};

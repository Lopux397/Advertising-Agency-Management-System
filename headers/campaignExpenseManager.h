#pragma once

#include "../headers/collection.h"
#include "../headers/campaignExpense.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/user.h"
#include "../headers/logger.h"

#include <vector>

class CampaignExpenseManager
{
private:
    Collection<CampaignExpense>& expenses;
    Collection<AdvertisingCampaign>& campaigns;
    const Collection<User>& users;
    Logger& logger;
public:
    // Сохраняет ссылки на расходы, кампании и пользователей, связанные с регистрацией затрат.
    CampaignExpenseManager(Collection<CampaignExpense>& expensesTemp,
                           Collection<AdvertisingCampaign>& campaignsTemp, const Collection<User>& usersTemp,
                           Logger& loggerTemp)
        : expenses(expensesTemp), campaigns(campaignsTemp), users(usersTemp), logger(loggerTemp) {}

    int addExpense(int campaignId, double amount, ExpenseCategory category,
                   std::string_view description, const Date& date, const User& actor);
    std::vector<const CampaignExpense*> findByCampaign(int campaignId) const;
    const Collection<CampaignExpense>& getExpenses() const;
};

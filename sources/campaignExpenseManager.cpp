#include "../headers/campaignExpenseManager.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/duplicateEntityException.h"

#include <format>
#include <utility>

// Проверяет сумму и связь с кампанией, затем регистрирует фактический расход.
int CampaignExpenseManager::addExpense(int campaignId, double amount, ExpenseCategory category,
                                       std::string_view description, const Date& date, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageBudgets);
    AdvertisingCampaign* campaign = campaigns.findById(campaignId);
    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");

    // Бюджет сначала обновляется в копии. Если запись расхода не удастся
    // добавить в коллекцию, исходная сумма расходов останется неизменной.
    Budget updatedBudget = campaign->getBudget();
    updatedBudget.addExpense(amount);
    CampaignExpense expense(campaignId, amount, category, description, date, actor.getId());
    const int id = expense.getId();
    if (!expenses.add(std::move(expense)))
        throw DuplicateEntityException("Campaign expense already exists");
    campaign->getBudget() = std::move(updatedBudget);
    logger.log(LogLevel::Info, std::format("Campaign expense created: ID = {}, campaign ID = {}, amount = {}", id, campaignId, amount));
    return id;
}
// Находит фактические расходы, связанные с указанной рекламной кампанией.
std::vector<const CampaignExpense*> CampaignExpenseManager::findByCampaign(int campaignId) const
{
    if (campaigns.findById(campaignId) == nullptr)
        throw EntityNotFoundException("Campaign not found");
    return std::as_const(expenses).findIf([campaignId](const CampaignExpense& expense) { return expense.getCampaignId() == campaignId; });
}
// Возвращает записи фактических расходов.
const Collection<CampaignExpense>& CampaignExpenseManager::getExpenses() const { return expenses; }

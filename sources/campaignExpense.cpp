#include "../headers/campaignExpense.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/validationException.h"

#include <cmath>

bool isValidExpenseCategory(ExpenseCategory category) noexcept
{
    switch (category)
    {
    case ExpenseCategory::AdvertisingPlacement:
    case ExpenseCategory::Production:
    case ExpenseCategory::Contractor:
    case ExpenseCategory::Promotion:
    case ExpenseCategory::Other: return true;
    }
    return false;
}
CampaignExpense::CampaignExpense(int campaignIdTemp, double amountTemp, ExpenseCategory categoryTemp,
                                 std::string_view descriptionTemp, const Date& dateTemp, int createdByUserIdTemp)
    : CampaignExpense(nextId++, campaignIdTemp, amountTemp, categoryTemp, descriptionTemp, dateTemp, createdByUserIdTemp) {}
CampaignExpense::CampaignExpense(int idTemp, int campaignIdTemp, double amountTemp, ExpenseCategory categoryTemp,
                                 std::string_view descriptionTemp, const Date& dateTemp, int createdByUserIdTemp)
    : id(idTemp), campaignId(campaignIdTemp), amount(amountTemp), category(categoryTemp),
      description(descriptionTemp), date(dateTemp), createdByUserId(createdByUserIdTemp)
{
    if (id <= 0 || campaignId <= 0 || createdByUserId <= 0 || !std::isfinite(amount) || amount <= 0.0 ||
        !isValidExpenseCategory(category))
        throw ValidationException("Invalid campaign expense data");
    if (id >= nextId) nextId = id + 1;
}
int CampaignExpense::getId() const noexcept { return id; }
int CampaignExpense::getCampaignId() const noexcept { return campaignId; }
double CampaignExpense::getAmount() const noexcept { return amount; }
ExpenseCategory CampaignExpense::getCategory() const noexcept { return category; }
std::string_view CampaignExpense::getDescription() const noexcept { return description; }
const Date& CampaignExpense::getDate() const noexcept { return date; }
int CampaignExpense::getCreatedByUserId() const noexcept { return createdByUserId; }
void CampaignExpense::save(std::ostream& os) const
{
    os << "CAMPAIGN_EXPENSE#" << id << '#' << campaignId << '#' << amount << '#'
       << static_cast<int>(category) << '#' << TextFieldCodec::encode(description) << '#';
    date.save(os);
    os << '#' << createdByUserId;
}
CampaignExpense CampaignExpense::restore(int idTemp, int campaignIdTemp, double amountTemp,
                                         ExpenseCategory categoryTemp, std::string_view descriptionTemp,
                                         const Date& dateTemp, int createdByUserIdTemp)
{
    return CampaignExpense(idTemp, campaignIdTemp, amountTemp, categoryTemp,
                           descriptionTemp, dateTemp, createdByUserIdTemp);
}

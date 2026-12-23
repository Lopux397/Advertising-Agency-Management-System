#include "../headers/campaignExpense.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/validationException.h"

#include <cmath>

// Проверяет корректность значения: расход категория.
bool isValidExpenseCategory(ExpenseCategory category) noexcept
{
    using enum ExpenseCategory;
    switch (category)
    {
    case AdvertisingPlacement:
    case Production:
    case Contractor:
    case Promotion:
    case Other: return true;
    }
    return false;
}
// Создаёт запись о расходе кампании и сохраняет сумму, категорию, дату и автора.
CampaignExpense::CampaignExpense(int campaignIdTemp, double amountTemp, ExpenseCategory categoryTemp,
                                 std::string_view descriptionTemp, const Date& dateTemp, int createdByUserIdTemp)
    : CampaignExpense(nextId++, campaignIdTemp, amountTemp, categoryTemp, descriptionTemp, dateTemp, createdByUserIdTemp) {}
// Создаёт запись о расходе кампании и сохраняет сумму, категорию, дату и автора.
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
// Возвращает идентификатор объекта.
int CampaignExpense::getId() const noexcept { return id; }
// Возвращает идентификатор рекламной кампании, к которой относится проект.
int CampaignExpense::getCampaignId() const noexcept { return campaignId; }
// Возвращает сумму зарегистрированного расхода.
double CampaignExpense::getAmount() const noexcept { return amount; }
// Возвращает категорию зарегистрированного расхода кампании.
ExpenseCategory CampaignExpense::getCategory() const noexcept { return category; }
// Возвращает описание объекта.
std::string_view CampaignExpense::getDescription() const noexcept { return description; }
// Возвращает дату создания или регистрации записи.
const Date& CampaignExpense::getDate() const noexcept { return date; }
// Возвращает идентификатор пользователя, создавшего задачу.
int CampaignExpense::getCreatedByUserId() const noexcept { return createdByUserId; }
// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void CampaignExpense::save(std::ostream& os) const
{
    os << "CAMPAIGN_EXPENSE#" << id << '#' << campaignId << '#' << amount << '#'
       << std::to_underlying(category) << '#' << TextFieldCodec::encode(description) << '#';
    date.save(os);
    os << '#' << createdByUserId;
}
// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
CampaignExpense CampaignExpense::restore(int idTemp, int campaignIdTemp, double amountTemp,
                                         ExpenseCategory categoryTemp, std::string_view descriptionTemp,
                                         const Date& dateTemp, int createdByUserIdTemp)
{
    return CampaignExpense(idTemp, campaignIdTemp, amountTemp, categoryTemp,
                           descriptionTemp, dateTemp, createdByUserIdTemp);
}

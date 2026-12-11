#pragma once

#include "../headers/date.h"

#include <ostream>
#include <string>
#include <string_view>

enum class ExpenseCategory
{
    AdvertisingPlacement,
    Production,
    Contractor,
    Promotion,
    Other
};

class CampaignExpense
{
private:
    int id{};
    inline static int nextId{1};
    int campaignId{};
    double amount{};
    ExpenseCategory category{ExpenseCategory::Other};
    std::string description;
    Date date;
    int createdByUserId{};

    CampaignExpense(int idTemp, int campaignIdTemp, double amountTemp, ExpenseCategory categoryTemp,
                    std::string_view descriptionTemp, const Date& dateTemp, int createdByUserIdTemp);
public:
    CampaignExpense(int campaignIdTemp, double amountTemp, ExpenseCategory categoryTemp,
                    std::string_view descriptionTemp, const Date& dateTemp, int createdByUserIdTemp);

    int getId() const noexcept;
    int getCampaignId() const noexcept;
    double getAmount() const noexcept;
    ExpenseCategory getCategory() const noexcept;
    std::string_view getDescription() const noexcept;
    const Date& getDate() const noexcept;
    int getCreatedByUserId() const noexcept;
    void save(std::ostream& os) const;
    static CampaignExpense restore(int idTemp, int campaignIdTemp, double amountTemp,
                                   ExpenseCategory categoryTemp, std::string_view descriptionTemp,
                                   const Date& dateTemp, int createdByUserIdTemp);
};

bool isValidExpenseCategory(ExpenseCategory category) noexcept;

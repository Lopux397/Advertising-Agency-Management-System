#include "../headers/budget.h"
#include "../exceptions/validationException.h"

#include <stdexcept>
#include <cmath>
#include <format>

Budget::Budget() = default;
// Инициализирует бюджет кампании, сохраняя выделенную сумму и фактические расходы.
Budget::Budget(double allocatedAmountTemp, double spentAmountTemp)
    : allocatedAmount(allocatedAmountTemp), spentAmount(spentAmountTemp)
{
    if (!std::isfinite(allocatedAmountTemp) || allocatedAmountTemp < 0)
        throw ValidationException("Allocated amount cannot be negative or invalid");
    if (!std::isfinite(spentAmountTemp) || spentAmountTemp < 0)
        throw ValidationException("Spent amount cannot be negative or invalid");
}

// Возвращает сумму, выделенную в бюджете кампании.
double Budget::getAllocatedAmount() const { return allocatedAmount;}
// Возвращает фактическую сумму расходов по бюджету.
double Budget::getSpentAmount() const { return spentAmount; }

// Устанавливает выделенную сумму бюджета после проверки допустимости значения.
void Budget::setAllocatedAmount(double allocatedAmountTemp)
{
    if (!std::isfinite(allocatedAmountTemp) || allocatedAmountTemp < 0)
        throw ValidationException("Allocated amount cannot be negative or invalid");

    allocatedAmount = allocatedAmountTemp;
}

// Вычисляет доступный остаток бюджета после вычета расходов.
double Budget::getRemainingAmount() const { return allocatedAmount - spentAmount;}

// Проверяет, хватает ли оставшихся средств для указанной суммы.
bool Budget::checkAvailability(double amount) const
{
    if (!std::isfinite(amount) || amount <= 0)
        return false;

    return spentAmount + amount <= allocatedAmount;
}

// Проверяет сумму и связь с кампанией, затем регистрирует фактический расход.
void Budget::addExpense(double amount)
{
    if (!std::isfinite(amount) || amount <= 0)
        throw ValidationException("Expense must be positive and finite");

    double newSpentAmount = spentAmount + amount;

    if (!std::isfinite(newSpentAmount))
        throw std::overflow_error("Expense amount overflow");

    spentAmount = newSpentAmount;
}

// Проверяет, превышены ли установленные бюджетные ограничения.
bool Budget::isOverBudget() const
{
    return spentAmount > allocatedAmount;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Budget::save(std::ostream& os) const
{
    os << std::format("{}", allocatedAmount) << "#";
    os << std::format("{}", spentAmount);
}
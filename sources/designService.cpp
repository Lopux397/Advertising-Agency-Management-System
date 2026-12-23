#include "../headers/designService.h"
#include "../exceptions/validationException.h"
#include "../exceptions/invalidComplexityException.h"

#include <format>
#include <cmath>
#include <utility>

// Проверяет, задан ли допустимый уровень сложности дизайнерской услуги.
bool DesignService::isValidComplexity(DifLevels level) const
{
    using enum DifLevels;

    switch (level)
    {
    case Simple:
    case Medium:
    case Complex:
        return true;

    default:
        return false;
    }
}

// Создаёт дизайнерскую услугу и проверяет параметры, используемые для расчёта стоимости.
DesignService::DesignService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerUnitTemp, int quantityTemp, DifLevels complexityTemp)
    : Service(nameTemp, descriptionTemp, specialistIdsTemp), pricePerUnit(pricePerUnitTemp), quantity(quantityTemp), complexity(complexityTemp)
{
    if (!std::isfinite(pricePerUnitTemp) || pricePerUnitTemp < 0)
        throw ValidationException("Price per unit of time cannot be negative or invalid");
    if (quantityTemp < 1)
        throw ValidationException("The quantity must be greater than zero");
    if (!isValidComplexity(complexityTemp))
        throw InvalidComplexityException("Unknown complexity level");
}
// Создаёт дизайнерскую услугу и проверяет параметры, используемые для расчёта стоимости.
DesignService::DesignService(const RestoreData& data)
    : Service(data.id, data.name, data.description, data.specialistIds), pricePerUnit(data.pricePerUnit), quantity(data.quantity), complexity(data.complexity)
{
    if (!std::isfinite(pricePerUnit) || pricePerUnit < 0)
        throw ValidationException("Price per unit of time cannot be negative or invalid");
    if (quantity < 1)
        throw ValidationException("The quantity must be greater than zero");
    if (!isValidComplexity(complexity))
        throw InvalidComplexityException("Unknown complexity level");
}

// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
std::unique_ptr<Service> DesignService::restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerUnitTemp, int quantityTemp, DifLevels complexityTemp)
{
    return std::make_unique<DesignService>(RestoreData{
        idTemp,
        std::string(nameTemp),
        std::string(descriptionTemp),
        specialistIdsTemp,
        pricePerUnitTemp,
        quantityTemp,
        complexityTemp
    });
}

// Возвращает цену за единицу дизайнерской услуги.
double DesignService::getPricePerUnit() const { return pricePerUnit; }
// Возвращает количество единиц дизайнерской услуги.
int DesignService::getQuantity() const { return quantity; }
// Возвращает уровень сложности дизайнерской услуги.
DifLevels DesignService::getComplexity() const { return complexity; }

// Изменяет цену за единицу дизайнерской услуги.
void DesignService::setPricePerUnit(double pricePerUnitTemp)
{
    if (!std::isfinite(pricePerUnitTemp) || pricePerUnitTemp < 0)
        throw ValidationException("Price per unit of time cannot be negative or invalid");

    pricePerUnit = pricePerUnitTemp;
}
// Изменяет количество единиц дизайнерской услуги.
void DesignService::setQuantity(int quantityTemp)
{
    if (quantityTemp < 1)
        throw ValidationException("The quantity must be greater than zero");

    quantity = quantityTemp;
}
// Изменяет уровень сложности дизайнерской услуги.
void DesignService::setComplexity(DifLevels complexityTemp)
{
    if (!isValidComplexity(complexityTemp))
        throw InvalidComplexityException("Unknown complexity level");

    complexity = complexityTemp;
}

// Рассчитывает стоимость услуги по её собственным параметрам.
double DesignService::calculateCost() const
{
    using enum DifLevels;

    switch(complexity)
    {
    case Simple :
        return pricePerUnit * quantity * 1.0;
    case Medium :
        return pricePerUnit * quantity * 1.5;
    case Complex :
        return pricePerUnit * quantity * 2.0;
    default:
        throw InvalidComplexityException("Unknown complexity level");
    }
}
// Возвращает тип текущего объекта для дальнейшей обработки или отображения.
std::string_view DesignService::getType() const { return "DesignService"; }

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void DesignService::save(std::ostream& os) const
{
    os << "DESIGN#";

    Service::save(os);

    os << "#" << std::format("{}", pricePerUnit);
    os << "#" << quantity;
    os << "#" << std::to_underlying(complexity);
}

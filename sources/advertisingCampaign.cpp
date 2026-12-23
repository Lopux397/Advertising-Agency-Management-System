#include "../headers/advertisingCampaign.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <iostream>
#include <utility>

namespace
{
// Проверяет, является ли статус рекламной кампании допустимым.
bool isValidCampaignStatus(CampaignStatus status)
{
    using enum CampaignStatus;
    switch (status)
    {
    case Planned:
    case Active:
    case Completed:
    case Suspended:
        return true;
    }
    return false;
}

// Проверяет обязательные данные кампании и допустимость её статуса.
void validateCampaignData(int clientId, std::string_view name, CampaignStatus status)
{
    if (clientId <= 0)
        throw ValidationException("Invalid campaign client ID");
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Campaign name cannot be empty");
    if (!isValidCampaignStatus(status))
        throw ValidationException("Invalid campaign status");
}
} // анонимное пространство имён

// Создаёт рекламную кампанию и инициализирует её клиента, бюджет, сроки и статус.
AdvertisingCampaign::AdvertisingCampaign(int clientIdTemp,const Budget& budgetTemp, std::string_view nameTemp, std::string_view descriptionTemp, const Date& startDateTemp, const Date& endDateTemp, CampaignStatus statusTemp)
    : id(nextId++) , clientId(clientIdTemp), budget(budgetTemp), name(nameTemp), description(descriptionTemp), startDate(startDateTemp), endDate(endDateTemp), status(statusTemp)
{
    validateCampaignData(clientIdTemp, nameTemp, statusTemp);
    if (endDate < startDate)
        throw ValidationException("End date cannot be earlier than start date");
}
// Создаёт рекламную кампанию и инициализирует её клиента, бюджет, сроки и статус.
AdvertisingCampaign::AdvertisingCampaign(RestoreData data)
    : id(data.id), clientId(data.clientId), budget(std::move(data.budget)), name(std::move(data.name)), description(std::move(data.description)), startDate(data.startDate), endDate(data.endDate), status(data.status)
{
    validateCampaignData(clientId, name, status);
    if (endDate < startDate)
        throw ValidationException("End date cannot be earlier than start date");

    if (id <= 0)
        throw ValidationException("Invalid campaign ID");

    if (id >= nextId)
        nextId = id + 1;
}

// Возвращает идентификатор объекта.
int AdvertisingCampaign::getId() const { return id; }
// Возвращает идентификатор клиента, связанного с объектом.
int AdvertisingCampaign::getClientId() const { return clientId; }
// Возвращает бюджет рекламной кампании.
Budget& AdvertisingCampaign::getBudget() { return budget; }
// Возвращает бюджет рекламной кампании.
const Budget& AdvertisingCampaign::getBudget() const { return budget; }
// Возвращает имя или название объекта.
std::string_view AdvertisingCampaign::getName() const { return name; }
// Возвращает описание объекта.
std::string_view AdvertisingCampaign::getDescription() const { return description; }
// Возвращает дату начала проекта или кампании.
const Date& AdvertisingCampaign::getStartDate() const { return startDate; }
// Возвращает дату окончания проекта или кампании.
const Date& AdvertisingCampaign::getEndDate() const { return endDate; }
// Возвращает текущий статус объекта.
CampaignStatus AdvertisingCampaign::getStatus() const { return status; }

// Изменяет имя или название объекта после проверки введённого значения.
void AdvertisingCampaign::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Campaign name cannot be empty");
    name = nameTemp;
}
// Обновляет описание объекта.
void AdvertisingCampaign::setDescription(std::string_view descriptionTemp) { description = descriptionTemp; }
// Изменяет дату начала объекта с проверкой допустимости периода.
void AdvertisingCampaign::setStartDate(const Date& startDateTemp)
{
    if (startDateTemp > endDate)
        throw ValidationException("Start date cannot be later than end date");

    startDate = startDateTemp;
}
// Изменяет дату окончания объекта с проверкой допустимости периода.
void AdvertisingCampaign::setEndDate(const Date& endDateTemp)
{
    if (endDateTemp < startDate)
        throw ValidationException("End date cannot be earlier than start date");

    endDate = endDateTemp;
}
// Изменяет статус объекта после проверки допустимого значения.
void AdvertisingCampaign::setStatus(CampaignStatus statusTemp)
{
    if (!isValidCampaignStatus(statusTemp))
        throw ValidationException("Invalid campaign status");
    status = statusTemp;
}
// Устанавливает начальную и конечную даты объекта, проверяя их взаимное соответствие.
void AdvertisingCampaign::setPeriod(const Date& startDateTemp, const Date& endDateTemp)
{
    if (startDateTemp > endDateTemp)
        throw ValidationException("Start date cannot be later than end date");

    startDate = startDateTemp;
    endDate = endDateTemp;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void AdvertisingCampaign::save(std::ostream& os) const
{
    os << "CAMPAIGN#";
    os << id << "#";
    os << clientId << "#";
    budget.save(os);
    os << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << TextFieldCodec::encode(description) << "#";
    startDate.save(os);
    os << "#";
    endDate.save(os);
    os << "#";
    os << std::to_underlying(status);
}

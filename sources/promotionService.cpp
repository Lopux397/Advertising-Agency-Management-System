#include "../headers/promotionService.h"
#include "../exceptions/validationException.h"

#include <cmath>
#include <format>

// Создаёт услугу продвижения и проверяет цену, число каналов и длительность.
PromotionService::PromotionService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerChannelTemp, int channelCountTemp, int durationMonthsTemp)
    : Service(nameTemp, descriptionTemp, specialistIdsTemp), pricePerChannel(pricePerChannelTemp), channelCount(channelCountTemp), durationMonths(durationMonthsTemp)
{
    if (!std::isfinite(pricePerChannelTemp) || pricePerChannelTemp < 0)
        throw ValidationException("Price per channel cannot be negative or invalid");
    if (channelCountTemp < 1)
        throw ValidationException("Channel count cannot be negative or equal to zero");
    if (durationMonthsTemp < 1)
        throw ValidationException("Duration months cannot be negative or equal to zero");
}
// Создаёт услугу продвижения и проверяет цену, число каналов и длительность.
PromotionService::PromotionService(const RestoreData& data)
    : Service(data.id, data.name, data.description, data.specialistIds), pricePerChannel(data.pricePerChannel), channelCount(data.channelCount), durationMonths(data.durationMonths)
{
    if (!std::isfinite(pricePerChannel) || pricePerChannel < 0)
        throw ValidationException("Price per channel cannot be negative or invalid");
    if (channelCount < 1)
        throw ValidationException("Channel count cannot be negative or equal to zero");
    if (durationMonths < 1)
        throw ValidationException("Duration months cannot be negative or equal to zero");
}

// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
std::unique_ptr<Service> PromotionService::restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerChannelTemp, int channelCountTemp, int durationMonthsTemp)
{
    return std::make_unique<PromotionService>(RestoreData{
        idTemp,
        std::string(nameTemp),
        std::string(descriptionTemp),
        specialistIdsTemp,
        pricePerChannelTemp,
        channelCountTemp,
        durationMonthsTemp
    });
}

// Возвращает цену за один канал продвижения.
double PromotionService::getPricePerChannel() const { return pricePerChannel; }
// Возвращает количество каналов продвижения.
int PromotionService::getChannelCount() const { return channelCount; }
// Возвращает длительность продвижения в месяцах.
int PromotionService::getDurationMonths() const { return durationMonths; }

// Изменяет цену за один канал продвижения.
void PromotionService::setPricePerChannel(double pricePerChannelTemp)
{
    if (!std::isfinite(pricePerChannelTemp) || pricePerChannelTemp < 0)
        throw ValidationException("Price per channel cannot be negative or invalid");

    pricePerChannel = pricePerChannelTemp;
}
// Изменяет число каналов продвижения.
void PromotionService::setChannelCount(int channelCountTemp)
{
    if (channelCountTemp < 1)
        throw ValidationException("Channel count cannot be negative or equal to zero");

    channelCount = channelCountTemp;
}
// Изменяет продолжительность продвижения в месяцах.
void PromotionService::setDurationMonths(int durationMonthsTemp)
{
    if (durationMonthsTemp < 1)
        throw ValidationException("Duration months cannot be negative or equal to zero");

    durationMonths = durationMonthsTemp;
}

// Рассчитывает стоимость услуги по её собственным параметрам.
double PromotionService::calculateCost() const
{
    return pricePerChannel * channelCount *durationMonths;
}
// Возвращает тип текущего объекта для дальнейшей обработки или отображения.
std::string_view PromotionService::getType() const { return "PromotionService"; }

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void PromotionService::save(std::ostream& os) const
{
    os << "PROMOTION#";

    Service::save(os);

    os << "#" << std::format("{}", pricePerChannel);
    os << "#" << channelCount;
    os << "#" << durationMonths;
}

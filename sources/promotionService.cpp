#include "../headers/promotionService.h"
#include "../exceptions/validationException.h"

#include <cmath>
#include <format>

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
PromotionService::PromotionService(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerChannelTemp, int channelCountTemp, int durationMonthsTemp)
    : Service(idTemp, nameTemp, descriptionTemp, specialistIdsTemp), pricePerChannel(pricePerChannelTemp), channelCount(channelCountTemp), durationMonths(durationMonthsTemp)
{
    if (!std::isfinite(pricePerChannelTemp) || pricePerChannelTemp < 0)
        throw ValidationException("Price per channel cannot be negative or invalid");
    if (channelCountTemp < 1)
        throw ValidationException("Channel count cannot be negative or equal to zero");
    if (durationMonthsTemp < 1)
        throw ValidationException("Duration months cannot be negative or equal to zero");
}

std::unique_ptr<Service> PromotionService::restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerChannelTemp, int channelCountTemp, int durationMonthsTemp)
{
    return std::unique_ptr<Service>(new PromotionService(idTemp, nameTemp, descriptionTemp, specialistIdsTemp, pricePerChannelTemp, channelCountTemp, durationMonthsTemp));
}

double PromotionService::getPricePerChannel() const { return pricePerChannel; }
int PromotionService::getChannelCount() const { return channelCount; }
int PromotionService::getDurationMonths() const { return durationMonths; }

void PromotionService::setPricePerChannel(double pricePerChannelTemp)
{
    if (!std::isfinite(pricePerChannelTemp) || pricePerChannelTemp < 0)
        throw ValidationException("Price per channel cannot be negative or invalid");

    pricePerChannel = pricePerChannelTemp;
}
void PromotionService::setChannelCount(int channelCountTemp)
{
    if (channelCountTemp < 1)
        throw ValidationException("Channel count cannot be negative or equal to zero");

    channelCount = channelCountTemp;
}
void PromotionService::setDurationMonths(int durationMonthsTemp)
{
    if (durationMonthsTemp < 1)
        throw ValidationException("Duration months cannot be negative or equal to zero");

    durationMonths = durationMonthsTemp;
}

double PromotionService::calculateCost() const
{
    return pricePerChannel * channelCount *durationMonths;
}
std::string_view PromotionService::getType() const { return "PromotionService"; }

void PromotionService::save(std::ostream& os) const
{
    os << "PROMOTION#";

    Service::save(os);

    os << std::format("{}", pricePerChannel) << "#";
    os << channelCount << "#";
    os << durationMonths << "#";
}
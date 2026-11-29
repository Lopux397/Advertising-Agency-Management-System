#pragma once

#include "../headers/service.h"

#include <memory>

#include <iostream>

class PromotionService : public Service
{
private:
    struct RestoreData
    {
        int id;
        std::string name;
        std::string description;
        std::vector<int> specialistIds;
        double pricePerChannel;
        int channelCount;
        int durationMonths;
    };
    double pricePerChannel;
    int channelCount;
    int durationMonths;
public:
    explicit PromotionService(const RestoreData& data);

    PromotionService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerChannelTemp, int channelCountTemp, int durationMonthsTemp);

    double getPricePerChannel() const;
    int getChannelCount() const;
    int getDurationMonths() const;

    void setPricePerChannel(double pricePerChannelTemp);
    void setChannelCount(int channelCountTemp);
    void setDurationMonths(int durationMonthsTemp);

    double calculateCost() const override;
    std::string_view getType() const override;

    static std::unique_ptr<Service> restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerChannelTemp, int channelCountTemp, int durationMonthsTemp);

    void save(std::ostream& os) const override;
};
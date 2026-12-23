#pragma once

#include "../headers/service.h"
#include "../headers/specialist.h"

#include <algorithm>
#include <string_view>

// Проверяет условие: специалист eligible for услуга.
inline bool isSpecialistEligibleForService(const Specialist& specialist, const Service& service) noexcept
{
    if (const auto& explicitlyAssigned = service.getSpecialistIds();
        std::ranges::find(explicitlyAssigned, specialist.getId()) != explicitlyAssigned.end())
        return true;

    const std::string_view serviceType = service.getType();
    using enum SpecialistType;
    switch (specialist.getSpecialization())
    {
    case Designer:
        return serviceType == "DesignService";
    case Marketer:
        return serviceType == "PromotionService";
    case Copywriter:
        return serviceType == "CopywritingService";
    case Unspecified:
        return false;
    }
    return false;
}

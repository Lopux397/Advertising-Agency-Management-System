#pragma once

#include "../headers/service.h"
#include "../headers/specialist.h"

#include <algorithm>
#include <string_view>

inline bool isSpecialistEligibleForService(const Specialist& specialist, const Service& service) noexcept
{
    const auto& explicitlyAssigned = service.getSpecialistIds();
    if (std::ranges::find(explicitlyAssigned, specialist.getId()) != explicitlyAssigned.end())
        return true;

    const std::string_view serviceType = service.getType();
    switch (specialist.getSpecialization())
    {
    case SpecialistType::Designer:
        return serviceType == "DesignService";
    case SpecialistType::Marketer:
        return serviceType == "PromotionService";
    case SpecialistType::Copywriter:
        return serviceType == "CopywritingService";
    case SpecialistType::Unspecified:
        return false;
    }
    return false;
}

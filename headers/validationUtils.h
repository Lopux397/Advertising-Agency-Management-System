#pragma once

#include <algorithm>
#include <ranges>
#include <cctype>
#include <string_view>

namespace ValidationUtils
{
inline bool isBlank(std::string_view value) noexcept
{
    return std::ranges::all_of(value, [](unsigned char character)
    {
        return std::isspace(character) != 0;
    });
}
} // пространство имён ValidationUtils

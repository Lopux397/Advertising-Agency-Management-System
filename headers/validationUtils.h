#pragma once

#include <algorithm>
#include <cctype>
#include <string_view>

namespace ValidationUtils
{
inline bool isBlank(std::string_view value) noexcept
{
    return std::all_of(value.begin(), value.end(), [](unsigned char character)
    {
        return std::isspace(character) != 0;
    });
}
} // namespace ValidationUtils

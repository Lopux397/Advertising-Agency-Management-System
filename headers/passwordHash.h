#pragma once

#include <string>
#include <string_view>
#include <utility>

namespace PasswordHash
{
    // Returns {hash, salt}. PBKDF2-HMAC-SHA256 is provided by Qt Network.
    std::pair<std::string, std::string> createHash(std::string_view password);
    bool verify(std::string_view password, std::string_view expectedHash,
                       std::string_view salt);
} // namespace PasswordHash

#pragma once

#include <string>
#include <string_view>
#include <utility>

class PasswordHasher
{
public:
    // Returns {hash, salt}. PBKDF2-HMAC-SHA256 is provided by Qt Network.
    static std::pair<std::string, std::string> createHash(std::string_view password);
    static bool verify(std::string_view password, std::string_view expectedHash,
                       std::string_view salt);
};

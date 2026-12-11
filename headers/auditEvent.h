#pragma once

#include <chrono>
#include <string>
#include <string_view>

struct AuditEvent
{
    int userId{};
    std::string action;
    std::string entityType;
    int entityId{};
    std::string details;
    std::chrono::system_clock::time_point timestamp{std::chrono::system_clock::now()};
};

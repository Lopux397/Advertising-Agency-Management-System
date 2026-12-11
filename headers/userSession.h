#pragma once

#include "../headers/role.h"

#include <optional>
#include <string>

class UserSession
{
private:
    int userId{};
    std::string username;
    Role role{Role::Specialist};
    std::optional<int> specialistId;

public:
    UserSession() = default;
    UserSession(int userIdTemp, std::string usernameTemp, Role roleTemp,
                std::optional<int> specialistIdTemp);

    int getUserId() const noexcept;
    const std::string& getUsername() const noexcept;
    Role getRole() const noexcept;
    const std::optional<int>& getSpecialistId() const noexcept;
    bool isValid() const noexcept;
    void clear() noexcept;
};

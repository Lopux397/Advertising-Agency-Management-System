#pragma once

#include "../headers/role.h"

#include <optional>
#include <ostream>
#include <string>
#include <string_view>

class User
{
public:
    struct RestoreData
    {
        int id;
        std::string username;
        std::string passwordHash;
        std::string passwordSalt;
        Role role;
        std::optional<int> specialistId;
        bool isActive;
    };

private:
    int id{};
    inline static int nextId{1};
    std::string username;
    std::string passwordHash;
    std::string passwordSalt;
    Role role{Role::Specialist};
    std::optional<int> specialistId;
    bool active{true};

    explicit User(RestoreData data);

public:
    User(std::string_view usernameTemp, std::string_view passwordHashTemp,
         std::string_view passwordSaltTemp, Role roleTemp,
         std::optional<int> specialistIdTemp = std::nullopt);

    int getId() const noexcept;
    std::string_view getUsername() const noexcept;
    std::string_view getPasswordHash() const noexcept;
    std::string_view getPasswordSalt() const noexcept;
    Role getRole() const noexcept;
    const std::optional<int>& getSpecialistId() const noexcept;
    bool isActive() const noexcept;

    void setRole(Role roleTemp);
    void setRoleAndSpecialist(Role roleTemp, std::optional<int> specialistIdTemp);
    void setActive(bool active);
    void setPassword(std::string_view passwordHashTemp, std::string_view passwordSaltTemp);
    void setSpecialistId(std::optional<int> specialistIdTemp);

    void save(std::ostream& os) const;
    static User restore(RestoreData data);
    static void reserveNextId(int minimumNextId) noexcept;
};

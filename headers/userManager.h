#pragma once

#include "../headers/collection.h"
#include "../headers/user.h"
#include "../headers/specialist.h"
#include "../headers/logger.h"

#include <optional>
#include <string_view>

class UserManager
{
private:
    Collection<User>& users;
    const Collection<Specialist>& specialists;
    Logger& logger;

    void validateSpecialistLink(Role role, std::optional<int> specialistId,
                                int excludedUserId = 0) const;

public:
    UserManager(Collection<User>& usersTemp, const Collection<Specialist>& specialistsTemp, Logger& loggerTemp)
        : users(usersTemp), specialists(specialistsTemp), logger(loggerTemp) {}

    int createUser(std::string_view username, std::string_view password,
                   Role role, const User& actor, std::optional<int> specialistId = std::nullopt);
    int createInitialAdmin(std::string_view username, std::string_view password);
    void changePassword(int userId, std::string_view newPassword, const User& actor);
    void setRole(int userId, Role role, const User& actor,
                 std::optional<int> specialistId = std::nullopt);
    void setActive(int userId, bool active, const User& actor);
    void removeUser(int userId, const User& actor);
    const User* findUserById(int userId) const;
    const User* findUserByUsername(std::string_view username) const;
    const Collection<User>& getUsers() const;
    bool hasActiveAdmin() const;
};

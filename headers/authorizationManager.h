#pragma once

#include "../headers/user.h"
#include "../headers/role.h"
#include "../headers/collection.h"

class AuthorizationManager
{
public:
    static bool hasPermission(const User& user, Permission permission) noexcept;
    static bool hasPermission(Role role, Permission permission) noexcept;
    static const User& requireStoredUser(const Collection<User>& users, const User& actor);
    static void requirePermission(const User& user, Permission permission);
    static void requirePermission(const Collection<User>& users, const User& actor, Permission permission);
};

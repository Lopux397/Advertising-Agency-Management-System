#pragma once

#include "../headers/user.h"
#include "../headers/role.h"
#include "../headers/collection.h"

namespace Authorization
{
    bool hasPermission(const User& user, Permission permission) noexcept;
    bool hasPermission(Role role, Permission permission) noexcept;
    const User& requireStoredUser(const Collection<User>& users, const User& actor);
    void requirePermission(const User& user, Permission permission);
    void requirePermission(const Collection<User>& users, const User& actor, Permission permission);
} // namespace Authorization

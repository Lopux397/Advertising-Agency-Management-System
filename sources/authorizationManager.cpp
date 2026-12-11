#include "../headers/authorizationManager.h"
#include "../exceptions/authorizationException.h"

bool AuthorizationManager::hasPermission(const User& user, Permission permission) noexcept
{
    return user.isActive() && hasPermission(user.getRole(), permission);
}

bool AuthorizationManager::hasPermission(Role role, Permission permission) noexcept
{
    if (role == Role::Admin)
        return true;

    if (role == Role::Manager)
    {
        switch (permission)
        {
        case Permission::ManageClients:
        case Permission::ManageSpecialists:
        case Permission::ManageCampaigns:
        case Permission::ManageBudgets:
        case Permission::ManageProjects:
        case Permission::ManageTasks:
        case Permission::ViewAgencyReports:
        case Permission::ViewOwnWorkload:
            return true;
        case Permission::ManageUsers:
        case Permission::UpdateAssignedTasks:
        case Permission::ViewAuditLog:
            return false;
        }
    }

    if (role == Role::Specialist)
    {
        return permission == Permission::UpdateAssignedTasks ||
               permission == Permission::ViewOwnWorkload;
    }

    return false;
}

void AuthorizationManager::requirePermission(const User& user, Permission permission)
{
    if (!hasPermission(user, permission))
        throw AuthorizationException("The current user does not have permission to perform this operation");
}

const User& AuthorizationManager::requireStoredUser(const Collection<User>& users, const User& actor)
{
    const User* stored = users.findById(actor.getId());
    if (stored == nullptr || !stored->isActive())
        throw AuthorizationException("The user account is missing or inactive");
    if (stored->getUsername() != actor.getUsername() || stored->getRole() != actor.getRole() ||
        stored->getSpecialistId() != actor.getSpecialistId() ||
        stored->getPasswordHash() != actor.getPasswordHash() ||
        stored->getPasswordSalt() != actor.getPasswordSalt())
        throw AuthorizationException("The supplied user does not match the stored account");
    return *stored;
}

void AuthorizationManager::requirePermission(const Collection<User>& users, const User& actor,
                                             Permission permission)
{
    requirePermission(requireStoredUser(users, actor), permission);
}

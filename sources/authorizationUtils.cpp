#include "../headers/authorizationUtils.h"
#include "../exceptions/authorizationException.h"
namespace Authorization
{
// Проверяет, предоставляет ли роль пользователя указанное разрешение.
bool hasPermission(const User& user, Permission permission) noexcept
{
    return user.isActive() && hasPermission(user.getRole(), permission);
}

// Проверяет, предоставляет ли роль пользователя указанное разрешение.
bool hasPermission(Role role, Permission permission) noexcept
{
    using enum Permission;
    if (role == Role::Admin)
        return true;

    if (role == Role::Manager)
    {
        switch (permission)
        {
        case ManageClients:
        case ManageSpecialists:
        case ManageCampaigns:
        case ManageBudgets:
        case ManageProjects:
        case ManageTasks:
        case ViewAgencyReports:
        case ViewOwnWorkload:
            return true;
        case ManageUsers:
        case UpdateAssignedTasks:
        case ViewAuditLog:
            return false;
        }
    }

    if (role == Role::Specialist)
    {
        return permission == UpdateAssignedTasks ||
               permission == ViewOwnWorkload;
    }

    return false;
}

// Проверяет разрешение пользователя и прерывает операцию при его отсутствии.
void requirePermission(const User& user, Permission permission)
{
    if (!hasPermission(user, permission))
        throw AuthorizationException("The current user does not have permission to perform this operation");
}

// Проверяет, что выполняющий действие пользователь присутствует среди сохранённых учётных записей.
const User& requireStoredUser(const Collection<User>& users, const User& actor)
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

// Проверяет разрешение пользователя и прерывает операцию при его отсутствии.
void requirePermission(const Collection<User>& users, const User& actor,
                                             Permission permission)
{
    requirePermission(requireStoredUser(users, actor), permission);
}
} // namespace Authorization

#pragma once

enum class Role
{
    Admin,
    Manager,
    Specialist
};

enum class Permission
{
    ManageUsers,
    ManageClients,
    ManageSpecialists,
    ManageCampaigns,
    ManageBudgets,
    ManageProjects,
    ManageTasks,
    UpdateAssignedTasks,
    ViewAgencyReports,
    ViewOwnWorkload,
    ViewAuditLog
};

inline const char* roleToString(Role role) noexcept
{
    switch (role)
    {
    case Role::Admin: return "Admin";
    case Role::Manager: return "Manager";
    case Role::Specialist: return "Specialist";
    }
    return "Unknown";
}

inline bool isValidRole(Role role) noexcept
{
    return role == Role::Admin || role == Role::Manager || role == Role::Specialist;
}

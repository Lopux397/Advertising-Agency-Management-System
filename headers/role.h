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
    using enum Role;
    switch (role)
    {
    case Admin: return "Admin";
    case Manager: return "Manager";
    case Specialist: return "Specialist";
    }
    return "Unknown";
}

inline bool isValidRole(Role role) noexcept
{
    using enum Role;
    return role == Admin || role == Manager || role == Specialist;
}

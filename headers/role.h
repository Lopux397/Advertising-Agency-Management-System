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

// Преобразует роль пользователя в строковое обозначение.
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

// Проверяет, входит ли указанное значение в перечень допустимых ролей.
inline bool isValidRole(Role role) noexcept
{
    using enum Role;
    return role == Admin || role == Manager || role == Specialist;
}

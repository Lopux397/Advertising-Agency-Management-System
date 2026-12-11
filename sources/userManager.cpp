#include "../headers/userManager.h"
#include "../headers/passwordHasher.h"
#include "../headers/authorizationManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"

#include <format>
#include <ranges>

void UserManager::validateSpecialistLink(Role role, std::optional<int> specialistId, int excludedUserId) const
{
    if ((role == Role::Specialist) != specialistId.has_value())
        throw ValidationException("Only a specialist account must be linked to a specialist profile");
    if (!specialistId.has_value())
        return;

    const Specialist* specialist = specialists.findById(*specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist profile not found");
    if (!specialist->isActive())
        throw ValidationException("An inactive specialist cannot receive an account");

    for (const auto& user : users)
    {
        if (user.getId() != excludedUserId && user.getSpecialistId() == specialistId)
            throw DuplicateEntityException("A user account is already linked to this specialist");
    }
}

int UserManager::createUser(std::string_view username, std::string_view password,
                            Role role, const User& actor, std::optional<int> specialistId)
{
    AuthorizationManager::requirePermission(users, actor, Permission::ManageUsers);
    if (findUserByUsername(username) != nullptr)
        throw DuplicateEntityException("Username already exists");
    validateSpecialistLink(role, specialistId);
    auto [hash, salt] = PasswordHasher::createHash(password);
    User user(username, hash, salt, role, specialistId);
    const int id = user.getId();
    if (!users.add(std::move(user)))
        throw DuplicateEntityException("User already exists");
    logger.log(LogLevel::Info, std::format("User created: ID = {}, role = {}", id, roleToString(role)));
    return id;
}

int UserManager::createInitialAdmin(std::string_view username, std::string_view password)
{
    if (!users.empty())
        throw ValidationException("The initial administrator can only be created when no users exist");
    auto [hash, salt] = PasswordHasher::createHash(password);
    User user(username, hash, salt, Role::Admin);
    const int id = user.getId();
    if (!users.add(std::move(user)))
        throw DuplicateEntityException("Initial administrator could not be created");
    logger.log(LogLevel::Info, std::format("Initial administrator created: ID = {}", id));
    return id;
}

void UserManager::changePassword(int userId, std::string_view newPassword, const User& actor)
{
    if (const User& authenticatedActor = AuthorizationManager::requireStoredUser(users, actor);
        authenticatedActor.getId() != userId)
        AuthorizationManager::requirePermission(authenticatedActor, Permission::ManageUsers);
    User* user = users.findById(userId);
    if (user == nullptr)
        throw EntityNotFoundException("User not found");
    auto [hash, salt] = PasswordHasher::createHash(newPassword);
    user->setPassword(hash, salt);
    logger.log(LogLevel::Info, std::format("User password changed: ID = {}", userId));
}

void UserManager::setRole(int userId, Role role, const User& actor, std::optional<int> specialistId)
{
    AuthorizationManager::requirePermission(users, actor, Permission::ManageUsers);
    if (actor.getId() == userId)
        throw ValidationException("An administrator cannot change their own role");
    User* user = users.findById(userId);
    if (user == nullptr)
        throw EntityNotFoundException("User not found");
    validateSpecialistLink(role, specialistId, userId);

    if (user->getRole() == Role::Admin && role != Role::Admin && user->isActive())
    {
        const auto activeAdmins = users.findIf([](const User& candidate)
        {
            return candidate.getRole() == Role::Admin && candidate.isActive();
        });
        if (activeAdmins.size() <= 1)
            throw ValidationException("The last active administrator cannot lose the administrator role");
    }

    user->setRoleAndSpecialist(role, specialistId);
    logger.log(LogLevel::Info, std::format("User role changed: ID = {}, role = {}", userId, roleToString(role)));
}

void UserManager::setActive(int userId, bool active, const User& actor)
{
    AuthorizationManager::requirePermission(users, actor, Permission::ManageUsers);
    if (actor.getId() == userId && !active)
        throw ValidationException("An administrator cannot block their own active session");
    User* user = users.findById(userId);
    if (user == nullptr)
        throw EntityNotFoundException("User not found");
    if (!active && user->getRole() == Role::Admin && hasActiveAdmin())
    {
        const auto activeAdmins = users.findIf([](const User& candidate)
        {
            return candidate.getRole() == Role::Admin && candidate.isActive();
        });
        if (activeAdmins.size() <= 1)
            throw ValidationException("The last active administrator cannot be blocked");
    }
    user->setActive(active);
    logger.log(LogLevel::Info, std::format("User activity changed: ID = {}, active = {}", userId, active));
}

void UserManager::removeUser(int userId, const User& actor)
{
    setActive(userId, false, actor);
    logger.log(LogLevel::Info, std::format("User deactivated: ID = {}", userId));
}

const User* UserManager::findUserById(int userId) const { return users.findById(userId); }
const User* UserManager::findUserByUsername(std::string_view username) const
{
    for (const auto& user : users)
    {
        if (user.getUsername() == username)
            return &user;
    }
    return nullptr;
}
const Collection<User>& UserManager::getUsers() const { return users; }
bool UserManager::hasActiveAdmin() const
{
    return !users.findIf([](const User& user) { return user.getRole() == Role::Admin && user.isActive(); }).empty();
}

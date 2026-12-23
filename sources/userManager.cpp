#include "../headers/userManager.h"
#include "../headers/passwordHash.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"

#include <algorithm>
#include <format>
#include <ranges>
#include <vector>

// Проверяет, что выбранный специалист существует и может быть связан с задачей или услугой.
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

// Создаёт учётную запись после проверки логина, роли и связанных данных пользователя.
int UserManager::createUser(std::string_view username, std::string_view password,
                            Role role, const User& actor, std::optional<int> specialistId)
{
    Authorization::requirePermission(users, actor, Permission::ManageUsers);
    if (findUserByUsername(username) != nullptr)
        throw DuplicateEntityException("Username already exists");
    validateSpecialistLink(role, specialistId);
    auto [hash, salt] = PasswordHash::createHash(password);
    User user(username, hash, salt, role, specialistId);
    const int id = user.getId();
    if (!users.add(std::move(user)))
        throw DuplicateEntityException("User already exists");
    logger.log(LogLevel::Info, std::format("User created: ID = {}, role = {}", id, roleToString(role)));
    return id;
}

// Создаёт начальную учётную запись администратора, если она ещё отсутствует.
int UserManager::createInitialAdmin(std::string_view username, std::string_view password)
{
    if (!users.empty())
        throw ValidationException("The initial administrator can only be created when no users exist");
    auto [hash, salt] = PasswordHash::createHash(password);
    User user(username, hash, salt, Role::Admin);
    const int id = user.getId();
    if (!users.add(std::move(user)))
        throw DuplicateEntityException("Initial administrator could not be created");
    logger.log(LogLevel::Info, std::format("Initial administrator created: ID = {}", id));
    return id;
}

// Изменяет пароль пользователя после проверки старых и новых учётных данных.
void UserManager::changePassword(int userId, std::string_view newPassword, const User& actor)
{
    if (const User& authenticatedActor = Authorization::requireStoredUser(users, actor);
        authenticatedActor.getId() != userId)
        Authorization::requirePermission(authenticatedActor, Permission::ManageUsers);
    User* user = users.findById(userId);
    if (user == nullptr)
        throw EntityNotFoundException("User not found");
    auto [hash, salt] = PasswordHash::createHash(newPassword);
    user->setPassword(hash, salt);
    logger.log(LogLevel::Info, std::format("User password changed: ID = {}", userId));
}

// Изменяет роль пользователя.
void UserManager::setRole(int userId, Role role, const User& actor, std::optional<int> specialistId)
{
    Authorization::requirePermission(users, actor, Permission::ManageUsers);
    if (actor.getId() == userId)
        throw ValidationException("An administrator cannot change their own role");
    User* user = users.findById(userId);
    if (user == nullptr)
        throw EntityNotFoundException("User not found");
    validateSpecialistLink(role, specialistId, userId);

    Specialist* previousSpecialist = nullptr;
    if (user->getSpecialistId().has_value() && user->getSpecialistId() != specialistId)
    {
        const int previousSpecialistId = *user->getSpecialistId();
        if (hasSpecialistWorkHistory(previousSpecialistId))
            throw ValidationException("A specialist account with assigned work or recorded time cannot be unlinked from its profile");
        previousSpecialist = specialists.findById(previousSpecialistId);
    }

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
    if (previousSpecialist != nullptr)
        previousSpecialist->setActive(false);
    logger.log(LogLevel::Info, std::format("User role changed: ID = {}, role = {}", userId, roleToString(role)));
}

// Изменяет признак активности учётной записи или профиля.
void UserManager::setActive(int userId, bool active, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageUsers);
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

// Проверяет, имеются ли у специалиста связанные задачи или записи рабочего времени.
bool UserManager::hasSpecialistWorkHistory(int specialistId) const
{
    for (const auto& project : history.projects)
    {
        const bool assignedToService = std::ranges::any_of(project.getServices(),
            [specialistId](const ServicePtr& service)
            {
                return service && std::ranges::find(service->getSpecialistIds(), specialistId) !=
                                  service->getSpecialistIds().end();
            });
        if (assignedToService)
            return true;
    }

    if (std::ranges::any_of(history.tasks, [specialistId](const Task& task)
        { return task.getAssignedSpecialistId() == specialistId; }))
        return true;

    return std::ranges::any_of(history.timeEntries, [specialistId](const TimeEntry& entry)
        { return entry.getSpecialistId() == specialistId; });
}

// Проверяет наличие истории работы, препятствующей удалению связанного объекта.
bool UserManager::hasWorkHistory(const User& user) const
{
    const int userId = user.getId();
    if (std::ranges::any_of(history.tasks, [userId](const Task& task)
        { return task.getCreatedByUserId() == userId; }))
        return true;

    if (std::ranges::any_of(history.taskComments, [userId](const TaskComment& comment)
        { return comment.getAuthorUserId() == userId; }))
        return true;

    if (std::ranges::any_of(history.clientInteractions, [userId](const ClientInteraction& interaction)
        { return interaction.getUserId() == userId; }))
        return true;

    if (std::ranges::any_of(history.campaignExpenses, [userId](const CampaignExpense& expense)
        { return expense.getCreatedByUserId() == userId; }))
        return true;

    return user.getSpecialistId().has_value() && hasSpecialistWorkHistory(*user.getSpecialistId());
}

// Удаляет пользователь.
void UserManager::removeUser(int userId, const User& actor)
{
    Authorization::requirePermission(users, actor, Permission::ManageUsers);
    if (actor.getId() == userId)
        throw ValidationException("The current user account cannot be deleted");

    const User* user = users.findById(userId);
    if (user == nullptr)
        throw EntityNotFoundException("User not found");
    if (user->isActive())
        throw ValidationException("Block the user account before deleting it");
    if (user->getRole() == Role::Admin && !hasActiveAdmin())
        throw ValidationException("At least one active administrator account must remain");
    if (hasWorkHistory(*user))
        throw ValidationException("The account has activity or linked work history and cannot be permanently deleted; keep it blocked instead");

    std::vector<int> notificationIds;
    notificationIds.reserve(history.notifications.size());
    for (const auto& notification : history.notifications)
    {
        if (notification.getRecipientUserId() == userId)
            notificationIds.push_back(notification.getId());
    }

    Specialist* linkedSpecialist = nullptr;
    if (user->getSpecialistId().has_value())
    {
        linkedSpecialist = specialists.findById(*user->getSpecialistId());
        if (linkedSpecialist == nullptr)
            throw ValidationException("The linked specialist profile no longer exists");
    }

    history.auditManager.recordChecked(actor.getId(), "DELETE", "USER", userId,
        std::format("username={}", user->getUsername()));

    // Удаляет только персональные уведомления. История работы и журнал аудита сохраняются.
    for (const int notificationId : notificationIds)
        history.notifications.removeById(notificationId);

    // После удаления учётной записи профиль специалиста остаётся в справочнике,
    // но становится неактивным и может быть отдельно удалён при отсутствии связей.
    if (linkedSpecialist != nullptr)
        linkedSpecialist->setActive(false);

    if (!users.removeById(userId))
        throw EntityNotFoundException("User not found");

    logger.log(LogLevel::Info, std::format("User account permanently deleted: ID = {}", userId));
}

// Находит учётную запись по идентификатору.
const User* UserManager::findUserById(int userId) const { return users.findById(userId); }
// Находит учётную запись по логину.
const User* UserManager::findUserByUsername(std::string_view username) const
{
    for (const auto& user : users)
    {
        if (user.getUsername() == username)
            return &user;
    }
    return nullptr;
}
// Возвращает коллекцию учётных записей пользователей.
const Collection<User>& UserManager::getUsers() const { return users; }
// Проверяет, существует ли в системе хотя бы одна активная учётная запись администратора.
bool UserManager::hasActiveAdmin() const
{
    return !users.findIf([](const User& user) { return user.getRole() == Role::Admin && user.isActive(); }).empty();
}

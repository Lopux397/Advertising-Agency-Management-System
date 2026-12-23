#pragma once

#include "../headers/collection.h"
#include "../headers/user.h"
#include "../headers/specialist.h"
#include "../headers/project.h"
#include "../headers/logger.h"
#include "../headers/task.h"
#include "../headers/taskComment.h"
#include "../headers/timeEntry.h"
#include "../headers/clientInteraction.h"
#include "../headers/campaignExpense.h"
#include "../headers/notification.h"
#include "../headers/auditManager.h"

#include <optional>
#include <string_view>

struct UserHistoryCollections
{
    const Collection<Task>& tasks;
    const Collection<Project>& projects;
    const Collection<TaskComment>& taskComments;
    const Collection<TimeEntry>& timeEntries;
    const Collection<ClientInteraction>& clientInteractions;
    const Collection<CampaignExpense>& campaignExpenses;
    Collection<Notification>& notifications;
    const AuditManager& auditManager;
};

class UserManager
{
private:
    Collection<User>& users;
    Collection<Specialist>& specialists;
    UserHistoryCollections history;
    Logger& logger;

    void validateSpecialistLink(Role role, std::optional<int> specialistId,
                                int excludedUserId = 0) const;
    bool hasSpecialistWorkHistory(int specialistId) const;
    bool hasWorkHistory(const User& user) const;

public:
    // Сохраняет ссылки на пользователей, специалистов и историю учётных записей.
    UserManager(Collection<User>& usersTemp, Collection<Specialist>& specialistsTemp,
                const UserHistoryCollections& historyTemp, Logger& loggerTemp)
        : users(usersTemp), specialists(specialistsTemp), history(historyTemp), logger(loggerTemp) {}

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

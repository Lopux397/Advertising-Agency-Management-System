#include "../headers/userSession.h"
#include "../exceptions/validationException.h"

#include <utility>

UserSession::UserSession(int userIdTemp, std::string usernameTemp, Role roleTemp,
                         std::optional<int> specialistIdTemp)
    : userId(userIdTemp), username(std::move(usernameTemp)), role(roleTemp), specialistId(specialistIdTemp)
{
    if (userId <= 0 || username.empty() || !isValidRole(role) ||
        ((role == Role::Specialist) != specialistId.has_value()))
        throw ValidationException("Invalid user session data");
}
int UserSession::getUserId() const noexcept { return userId; }
const std::string& UserSession::getUsername() const noexcept { return username; }
Role UserSession::getRole() const noexcept { return role; }
const std::optional<int>& UserSession::getSpecialistId() const noexcept { return specialistId; }
bool UserSession::isValid() const noexcept { return userId > 0; }
void UserSession::clear() noexcept
{
    userId = 0;
    username.clear();
    role = Role::Specialist;
    specialistId.reset();
}

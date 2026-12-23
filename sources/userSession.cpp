#include "../headers/userSession.h"
#include "../exceptions/validationException.h"

#include <utility>

// Создаёт пользовательский сеанс и сохраняет сведения об авторизованном пользователе и его роли.
UserSession::UserSession(int userIdTemp, std::string usernameTemp, Role roleTemp,
                         std::optional<int> specialistIdTemp)
    : userId(userIdTemp), username(std::move(usernameTemp)), role(roleTemp), specialistId(specialistIdTemp)
{
    if (userId <= 0 || username.empty() || !isValidRole(role) ||
        ((role == Role::Specialist) != specialistId.has_value()))
        throw ValidationException("Invalid user session data");
}
// Возвращает идентификатор пользователя, создавшего запись взаимодействия или другой объект.
int UserSession::getUserId() const noexcept { return userId; }
// Возвращает логин учётной записи.
const std::string& UserSession::getUsername() const noexcept { return username; }
// Возвращает роль пользователя.
Role UserSession::getRole() const noexcept { return role; }
// Возвращает идентификатор специалиста, связанного с записью или учётной записью.
const std::optional<int>& UserSession::getSpecialistId() const noexcept { return specialistId; }
// Проверяет корректность текущего значения или состояния объекта.
bool UserSession::isValid() const noexcept { return userId > 0; }
// Удаляет все элементы коллекции.
void UserSession::clear() noexcept
{
    userId = 0;
    username.clear();
    role = Role::Specialist;
    specialistId.reset();
}

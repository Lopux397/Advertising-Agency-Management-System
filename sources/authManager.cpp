#include "../headers/authManager.h"
#include "../headers/passwordHash.h"
#include "../exceptions/authenticationException.h"

#include <format>

// Проверяет логин и пароль пользователя и создаёт пользовательскую сессию при успешном входе.
UserSession AuthManager::authenticate(std::string_view username, std::string_view password) const
{
    const User* user = userManager.findUserByUsername(username);
    if (user == nullptr || !user->isActive() ||
        !PasswordHash::verify(password, user->getPasswordHash(), user->getPasswordSalt()))
    {
        logger.log(LogLevel::Warning, std::format("Failed authentication attempt for username '{}'", username));
        throw AuthenticationException("Incorrect username or password");
    }

    if (user->getRole() == Role::Specialist)
    {
        const Specialist* specialist = user->getSpecialistId().has_value()
            ? specialists.findById(*user->getSpecialistId()) : nullptr;
        if (specialist == nullptr || !specialist->isActive())
        {
            logger.log(LogLevel::Warning,
                       std::format("Authentication rejected for specialist account ID = {}: profile is unavailable", user->getId()));
            throw AuthenticationException("The specialist profile is unavailable or inactive");
        }
    }

    logger.log(LogLevel::Info, std::format("User authenticated: ID = {}", user->getId()));
    return UserSession(user->getId(), std::string(user->getUsername()), user->getRole(), user->getSpecialistId());
}

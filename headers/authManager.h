#pragma once

#include "../headers/userManager.h"
#include "../headers/userSession.h"
#include "../headers/logger.h"
#include "../headers/specialist.h"
#include "../headers/collection.h"

#include <string_view>

class AuthManager
{
private:
    const UserManager& userManager;
    const Collection<Specialist>& specialists;
    Logger& logger;
public:
    // Получает необходимые зависимости для проверки учётных данных и создания пользовательской сессии.
    AuthManager(const UserManager& userManagerTemp, const Collection<Specialist>& specialistsTemp, Logger& loggerTemp)
        : userManager(userManagerTemp), specialists(specialistsTemp), logger(loggerTemp) {}

    UserSession authenticate(std::string_view username, std::string_view password) const;
};

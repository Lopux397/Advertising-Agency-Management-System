#include "../headers/user.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <utility>

namespace
{
void validateUserData(std::string_view username, std::string_view passwordHash,
                      std::string_view passwordSalt, Role role,
                      const std::optional<int>& specialistId)
{
    if (ValidationUtils::isBlank(username))
        throw ValidationException("Username cannot be empty");
    if (passwordHash.empty() || passwordSalt.empty())
        throw ValidationException("Password hash and salt cannot be empty");
    if (!isValidRole(role))
        throw ValidationException("Invalid user role");
    if (specialistId.has_value() && *specialistId <= 0)
        throw ValidationException("Invalid specialist ID");
    if (role == Role::Specialist && !specialistId.has_value())
        throw ValidationException("A specialist account must be linked to a specialist profile");
    if (role != Role::Specialist && specialistId.has_value())
        throw ValidationException("Only a specialist account can be linked to a specialist profile");
}
}

User::User(std::string_view usernameTemp, std::string_view passwordHashTemp,
           std::string_view passwordSaltTemp, Role roleTemp,
           std::optional<int> specialistIdTemp)
    : id(nextId++), username(usernameTemp), passwordHash(passwordHashTemp),
      passwordSalt(passwordSaltTemp), role(roleTemp), specialistId(specialistIdTemp)
{
    validateUserData(username, passwordHash, passwordSalt, role, specialistId);
}

User::User(RestoreData data)
    : id(data.id), username(std::move(data.username)),
      passwordHash(std::move(data.passwordHash)), passwordSalt(std::move(data.passwordSalt)),
      role(data.role), specialistId(data.specialistId), active(data.isActive)
{
    if (id <= 0)
        throw ValidationException("Invalid user ID");
    validateUserData(username, passwordHash, passwordSalt, role, specialistId);
    if (id >= nextId)
        nextId = id + 1;
}

int User::getId() const noexcept { return id; }
std::string_view User::getUsername() const noexcept { return username; }
std::string_view User::getPasswordHash() const noexcept { return passwordHash; }
std::string_view User::getPasswordSalt() const noexcept { return passwordSalt; }
Role User::getRole() const noexcept { return role; }
const std::optional<int>& User::getSpecialistId() const noexcept { return specialistId; }
bool User::isActive() const noexcept { return active; }

void User::setRole(Role roleTemp)
{
    if (!isValidRole(roleTemp))
        throw ValidationException("Invalid user role");
    if ((roleTemp == Role::Specialist) != specialistId.has_value())
        throw ValidationException("User role and specialist profile link are inconsistent");
    role = roleTemp;
}

void User::setRoleAndSpecialist(Role roleTemp, std::optional<int> specialistIdTemp)
{
    validateUserData(username, passwordHash, passwordSalt, roleTemp, specialistIdTemp);
    role = roleTemp;
    specialistId = specialistIdTemp;
}

void User::setActive(bool activeTemp) { active = activeTemp; }

void User::setPassword(std::string_view passwordHashTemp, std::string_view passwordSaltTemp)
{
    if (passwordHashTemp.empty() || passwordSaltTemp.empty())
        throw ValidationException("Password hash and salt cannot be empty");
    passwordHash = passwordHashTemp;
    passwordSalt = passwordSaltTemp;
}

void User::setSpecialistId(std::optional<int> specialistIdTemp)
{
    if (specialistIdTemp && *specialistIdTemp <= 0)
        throw ValidationException("Invalid specialist ID");
    if ((role == Role::Specialist) != specialistIdTemp.has_value())
        throw ValidationException("User role and specialist profile link are inconsistent");
    specialistId = specialistIdTemp;
}

void User::save(std::ostream& os) const
{
    os << "USER#" << id << '#'
       << TextFieldCodec::encode(username) << '#'
       << TextFieldCodec::encode(passwordHash) << '#'
       << TextFieldCodec::encode(passwordSalt) << '#'
       << std::to_underlying(role) << '#';
    if (specialistId.has_value())
        os << *specialistId;
    else
        os << "-";
    os << '#' << (active ? 1 : 0);
}

User User::restore(RestoreData data) { return User(std::move(data)); }

void User::reserveNextId(int minimumNextId) noexcept
{
    if (minimumNextId > nextId)
        nextId = minimumNextId;
}

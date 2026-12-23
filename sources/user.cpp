#include "../headers/user.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <utility>

namespace
{
// Проверяет логин, пароль, роль и корректность связанного профиля пользователя.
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

// Создаёт учётную запись и инициализирует логин, данные пароля, роль и связь со специалистом.
User::User(std::string_view usernameTemp, std::string_view passwordHashTemp,
           std::string_view passwordSaltTemp, Role roleTemp,
           std::optional<int> specialistIdTemp)
    : id(nextId++), username(usernameTemp), passwordHash(passwordHashTemp),
      passwordSalt(passwordSaltTemp), role(roleTemp), specialistId(specialistIdTemp)
{
    validateUserData(username, passwordHash, passwordSalt, role, specialistId);
}

// Создаёт учётную запись и инициализирует логин, данные пароля, роль и связь со специалистом.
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

// Возвращает идентификатор объекта.
int User::getId() const noexcept { return id; }
// Возвращает логин учётной записи.
std::string_view User::getUsername() const noexcept { return username; }
// Возвращает сохранённый хеш пароля пользователя.
std::string_view User::getPasswordHash() const noexcept { return passwordHash; }
// Возвращает соль, использованную при хешировании пароля.
std::string_view User::getPasswordSalt() const noexcept { return passwordSalt; }
// Возвращает роль пользователя.
Role User::getRole() const noexcept { return role; }
// Возвращает идентификатор специалиста, связанного с записью или учётной записью.
const std::optional<int>& User::getSpecialistId() const noexcept { return specialistId; }
// Проверяет, активен ли объект или профиль.
bool User::isActive() const noexcept { return active; }

// Изменяет роль пользователя.
void User::setRole(Role roleTemp)
{
    if (!isValidRole(roleTemp))
        throw ValidationException("Invalid user role");
    if ((roleTemp == Role::Specialist) != specialistId.has_value())
        throw ValidationException("User role and specialist profile link are inconsistent");
    role = roleTemp;
}

// Обновляет роль пользователя и связь его учётной записи с профилем специалиста.
void User::setRoleAndSpecialist(Role roleTemp, std::optional<int> specialistIdTemp)
{
    validateUserData(username, passwordHash, passwordSalt, roleTemp, specialistIdTemp);
    role = roleTemp;
    specialistId = specialistIdTemp;
}

// Изменяет признак активности учётной записи или профиля.
void User::setActive(bool activeTemp) { active = activeTemp; }

// Устанавливает новый пароль, формируя и сохраняя его хеш и соль.
void User::setPassword(std::string_view passwordHashTemp, std::string_view passwordSaltTemp)
{
    if (passwordHashTemp.empty() || passwordSaltTemp.empty())
        throw ValidationException("Password hash and salt cannot be empty");
    passwordHash = passwordHashTemp;
    passwordSalt = passwordSaltTemp;
}

// Изменяет идентификатор специалиста, связанного с объектом.
void User::setSpecialistId(std::optional<int> specialistIdTemp)
{
    if (specialistIdTemp && *specialistIdTemp <= 0)
        throw ValidationException("Invalid specialist ID");
    if ((role == Role::Specialist) != specialistIdTemp.has_value())
        throw ValidationException("User role and specialist profile link are inconsistent");
    specialistId = specialistIdTemp;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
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

// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
User User::restore(RestoreData data) { return User(std::move(data)); }

// Резервирует next идентификатор.
void User::reserveNextId(int minimumNextId) noexcept
{
    if (minimumNextId > nextId)
        nextId = minimumNextId;
}

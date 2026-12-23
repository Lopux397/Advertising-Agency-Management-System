#include "../headers/specialist.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

#include <iostream>
#include <utility>

namespace
{
// Проверяет, входит ли специализация в перечень допустимых типов специалистов.
bool isValidSpecialistType(SpecialistType type)
{
    using enum SpecialistType;
    switch (type)
    {
    case Designer:
    case Marketer:
    case Copywriter:
        return true;
    case Unspecified:
        return false;
    }
    return false;
}

// Проверяет имя, специализацию и другие обязательные данные специалиста.
void validateSpecialist(std::string_view name, SpecialistType specialization)
{
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Specialist name cannot be empty");
    if (!isValidSpecialistType(specialization))
        throw ValidationException("A valid specialist type must be selected");
}
} // анонимное пространство имён

// Создаёт объект специалиста и инициализирует его данные, специализацию и рабочую ёмкость.
Specialist::Specialist() : id(nextId++) {}
// Создаёт объект специалиста и инициализирует его данные, специализацию и рабочую ёмкость.
Specialist::Specialist(std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp)
    : id(nextId++), name(nameTemp), specialization(specializationTemp), phone(phoneTemp), email(emailTemp)
{
    validateSpecialist(nameTemp, specializationTemp);
}
// Создаёт объект специалиста и инициализирует его данные, специализацию и рабочую ёмкость.
Specialist::Specialist(int idTemp, std::string_view nameTemp, SpecialistType specializationTemp,
                       std::string_view phoneTemp, std::string_view emailTemp,
                       bool activeTemp, int weeklyCapacityMinutesTemp)
    : id(idTemp), name(nameTemp), specialization(specializationTemp), phone(phoneTemp),
      email(emailTemp), active(activeTemp), weeklyCapacityMinutes(weeklyCapacityMinutesTemp)
{
    if (idTemp <= 0)
        throw ValidationException("Invalid specialist ID");
    validateSpecialist(nameTemp, specializationTemp);

    if (weeklyCapacityMinutes <= 0)
        throw ValidationException("Weekly capacity must be positive");
    if (idTemp >= nextId)
        nextId = idTemp + 1;
}

// Возвращает идентификатор объекта.
int Specialist::getId() const { return id; }
// Возвращает имя или название объекта.
std::string_view Specialist::getName() const { return name; }
// Возвращает специализацию специалиста.
SpecialistType Specialist::getSpecialization() const { return specialization; }
// Возвращает контактный телефон.
std::string_view Specialist::getPhone() const { return phone; }
// Возвращает адрес электронной почты.
std::string_view Specialist::getEmail() const { return email; }
// Проверяет, активен ли объект или профиль.
bool Specialist::isActive() const noexcept { return active; }
// Возвращает недельную рабочую ёмкость специалиста в минутах.
int Specialist::getWeeklyCapacityMinutes() const noexcept { return weeklyCapacityMinutes; }

// Изменяет имя или название объекта после проверки введённого значения.
void Specialist::setName(std::string_view nameTemp)
{
    if (ValidationUtils::isBlank(nameTemp))
        throw ValidationException("Specialist name cannot be empty");
    name = nameTemp;
}
// Изменяет специализацию специалиста.
void Specialist::setSpecialization(SpecialistType specializationTemp)
{
    if (!isValidSpecialistType(specializationTemp))
        throw ValidationException("A valid specialist type must be selected");
    specialization = specializationTemp;
}
// Изменяет контактный телефон.
void Specialist::setPhone(std::string_view phoneTemp) { phone = phoneTemp; }
// Изменяет адрес электронной почты.
void Specialist::setEmail(std::string_view emailTemp) { email = emailTemp; }
// Изменяет признак активности учётной записи или профиля.
void Specialist::setActive(bool activeTemp) noexcept { active = activeTemp; }
// Устанавливает недельную рабочую ёмкость специалиста.
void Specialist::setWeeklyCapacityMinutes(int minutes)
{
    if (minutes <= 0)
        throw ValidationException("Weekly capacity must be positive");
    weeklyCapacityMinutes = minutes;
}

// Резервирует next идентификатор.
void Specialist::reserveNextId(int minimumNextId) noexcept
{
    if (minimumNextId > nextId)
        nextId = minimumNextId;
}

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Specialist::save(std::ostream& os) const
{
    os << "SPECIALIST#";
    os << id << "#";
    os << TextFieldCodec::encode(name) << "#";
    os << std::to_underlying(specialization) << "#";
    os << TextFieldCodec::encode(phone) << "#";
    os << TextFieldCodec::encode(email) << "#" << (active ? 1 : 0) << "#" << weeklyCapacityMinutes;
}
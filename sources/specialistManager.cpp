#include "../headers/specialistManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include "../headers/validationUtils.h"
#include <algorithm>
#include <format>
#include <ranges>
#include <utility>

int SpecialistManager::addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone,
                                     std::string_view email, int weeklyCapacityMinutes)
{
    Specialist specialist(name, specialization, phone, email);
    specialist.setWeeklyCapacityMinutes(weeklyCapacityMinutes);
    int specialistId = specialist.getId();

    if (!specialists.add(std::move(specialist)))
        throw DuplicateEntityException("Specialist already exists");

    logger.log(LogLevel::Info, std::format("Specialist created: ID = {}", specialistId));
    return specialistId;
}

void SpecialistManager::updateSpecialist(int specialistId, std::string_view name, SpecialistType specialization,
                                         std::string_view phone, std::string_view email,
                                         int weeklyCapacityMinutes, bool active)
{
    Specialist* specialist = specialists.findById(specialistId);

    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");
    // Полностью проверяет обновлённые данные до изменения сохранённого специалиста.
    if (ValidationUtils::isBlank(name))
        throw ValidationException("Specialist name cannot be empty");
    if (specialization != SpecialistType::Designer &&
        specialization != SpecialistType::Marketer &&
        specialization != SpecialistType::Copywriter)
        throw ValidationException("A valid specialist type must be selected");

    // Проверяет и подготавливает каждое поле в копии объекта до фиксации изменений.
    Specialist replacement = *specialist;
    replacement.setName(name);
    replacement.setSpecialization(specialization);
    replacement.setPhone(phone);
    replacement.setEmail(email);
    replacement.setWeeklyCapacityMinutes(weeklyCapacityMinutes);
    replacement.setActive(active);
    *specialist = std::move(replacement);

    logger.log(LogLevel::Info, std::format("Specialist updated: ID = {}", specialistId));
}

void SpecialistManager::removeSpecialist(int specialistId)
{
    Specialist* specialist = specialists.findById(specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");

    // Сотрудник деактивируется, а не удаляется: его прежние назначения и история должны сохраниться.
    specialist->setActive(false);
    logger.log(LogLevel::Info, std::format("Specialist deactivated: ID = {}", specialistId));
}

const Specialist* SpecialistManager::findSpecialistById(int specialistId) const
{
    return specialists.findById(specialistId);
}

const Collection<Specialist>& SpecialistManager::getSpecialists() const
{
    return specialists;
}

std::vector<const Specialist*> SpecialistManager::findSpecialistsByType(SpecialistType specialization) const
{
    return std::as_const(specialists).findIf([specialization](const Specialist& specialist)
    {
        return specialist.getSpecialization() == specialization;
    });
}

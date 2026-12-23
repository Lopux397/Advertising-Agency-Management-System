#include "../headers/specialistManager.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include "../headers/validationUtils.h"
#include <algorithm>
#include <format>
#include <ranges>
#include <utility>

// Проверяет данные и создаёт профиль нового специалиста.
int SpecialistManager::addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone,
                                     std::string_view email, int weeklyCapacityMinutes, bool active)
{
    Specialist specialist(name, specialization, phone, email);
    specialist.setWeeklyCapacityMinutes(weeklyCapacityMinutes);
    specialist.setActive(active);
    int specialistId = specialist.getId();

    if (!specialists.add(std::move(specialist)))
        throw DuplicateEntityException("Specialist already exists");

    logger.log(LogLevel::Info, std::format("Specialist created: ID = {}", specialistId));
    return specialistId;
}

// Обновляет данные, специализацию и рабочую ёмкость специалиста.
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

// Отключает профиль специалиста, сохраняя его историю и связи.
void SpecialistManager::deactivateSpecialist(int specialistId)
{
    Specialist* specialist = specialists.findById(specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");

    specialist->setActive(false);
    logger.log(LogLevel::Info, std::format("Specialist deactivated: ID = {}", specialistId));
}

// Удаляет профиль специалиста, если отсутствуют запрещающие связи и записи истории.
void SpecialistManager::deleteSpecialist(int specialistId, const User& actor)
{
    Authorization::requirePermission(history.users, actor, Permission::ManageSpecialists);
    const Specialist* specialist = specialists.findById(specialistId);
    if (specialist == nullptr)
        throw EntityNotFoundException("Specialist not found");
    if (specialist->isActive())
        throw ValidationException("Deactivate the specialist profile before deleting it");

    if (std::ranges::any_of(history.users, [specialistId](const User& user)
        { return user.getSpecialistId() == specialistId; }))
        throw ValidationException("Delete the linked user account before deleting the specialist profile");

    for (const auto& project : history.projects)
    {
        const bool assignedToService = std::ranges::any_of(project.getServices(),
            [specialistId](const ServicePtr& service)
            {
                return service && std::ranges::find(service->getSpecialistIds(), specialistId) !=
                                  service->getSpecialistIds().end();
            });
        if (assignedToService)
            throw ValidationException("The specialist is still assigned to a project service");
    }

    if (std::ranges::any_of(history.tasks, [specialistId](const Task& task)
        { return task.getAssignedSpecialistId() == specialistId; }))
        throw ValidationException("The specialist is assigned to a task; reassign or unassign the task first");

    if (std::ranges::any_of(history.timeEntries, [specialistId](const TimeEntry& entry)
        { return entry.getSpecialistId() == specialistId; }))
        throw ValidationException("The specialist has recorded work time and cannot be permanently deleted");

    const std::string details = std::format("name={}", specialist->getName());
    history.auditManager.recordChecked(actor.getId(), "DELETE", "SPECIALIST", specialistId, details);
    if (!specialists.removeById(specialistId))
        throw EntityNotFoundException("Specialist not found");

    logger.log(LogLevel::Info, std::format("Specialist profile permanently deleted: ID = {}", specialistId));
}

// Находит специалиста по идентификатору.
const Specialist* SpecialistManager::findSpecialistById(int specialistId) const
{
    return specialists.findById(specialistId);
}

// Возвращает коллекцию специалистов агентства.
const Collection<Specialist>& SpecialistManager::getSpecialists() const
{
    return specialists;
}

// Находит специалистов с указанной специализацией.
std::vector<const Specialist*> SpecialistManager::findSpecialistsByType(SpecialistType specialization) const
{
    return std::as_const(specialists).findIf([specialization](const Specialist& specialist)
    {
        return specialist.getSpecialization() == specialization;
    });
}

#include "../headers/projectManager.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include <format>
#include <utility>
#include <ranges>
#include <unordered_set>

// Проверяет связи и создаёт новый проект в системе.
int ProjectManager::addProject(Project project)
{
    if (campaigns.findById(project.getCampaignId()) == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (project.getStatus() == ProjectStatus::InProgress)
        throw ValidationException("A project must be created in the planned state; create and assign its tasks before starting it");

    const int projectId = project.getId();
    const std::unordered_set<int> serviceIds = validateReplacementServices(project, projectId);
    validateTaskServiceRelations(projectId, serviceIds);

    if (!projects.add(std::move(project)))
        throw DuplicateEntityException("Project already exists");

    logger.log(LogLevel::Info, std::format("Project created: ID = {}", projectId));
    return projectId;
}

// Обновляет название и описание существующего проекта.
void ProjectManager::updateProject(int projectId, std::string_view name, std::string_view description)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    project->setDetails(name, description);

    logger.log(LogLevel::Info, std::format("Project updated: ID = {}", projectId));
}

// Проверяет, выполнены ли условия для перевода проекта в состояние выполнения.
void ProjectManager::validateProjectCanStart(const Project& replacement, int projectId)
{
    readinessChecker.checkProject(replacement, campaigns, projects, specialists, users, tasks, false);
    if (!readinessChecker.isReady())
        throw ValidationException("The project is not ready to start. Check the services and task assignments");

    const AdvertisingCampaign* campaign = campaigns.findById(replacement.getCampaignId());
    if (campaign == nullptr)
        throw EntityNotFoundException("Campaign not found");
    if (ProjectReadinessUtils::recordedExpensesExceedBudget(campaign->getBudget()))
        throw ValidationException("Recorded campaign expenses exceed the allocated campaign budget");

    double campaignProjectCost = replacement.calculateTotalCost();
    for (const auto& currentProject : projects)
    {
        const bool isOtherProject = currentProject.getId() != projectId;
        if (isOtherProject && currentProject.getCampaignId() == replacement.getCampaignId())
            campaignProjectCost += currentProject.calculateTotalCost();
    }
    if (campaignProjectCost > campaign->getBudget().getAllocatedAmount())
        throw ValidationException("Total costs of the campaign projects exceed the allocated campaign budget");
}

// Проверяет, что все обязательные задачи проекта завершены перед закрытием проекта.
void ProjectManager::validateProjectTasksCanComplete(int projectId) const
{
    bool hasTasks = false;
    for (const auto& task : tasks)
    {
        if (task.getProjectId() != projectId || task.getStatus() == TaskStatus::Cancelled)
            continue;

        hasTasks = true;
        if (task.getStatus() != TaskStatus::Completed)
            throw ValidationException("A project cannot be completed while it has unfinished tasks");
    }
    if (!hasTasks)
        throw ValidationException("A project cannot be completed without tasks");
}

// Проверяет возможность завершения проекта с учётом его состояния и связанных задач.
void ProjectManager::validateProjectCanComplete(const Project& replacement, int projectId) const
{
    if (!replacement.getActualEndDate().has_value())
        throw ValidationException("Completed project must have an actual end date");
    validateProjectTasksCanComplete(projectId);
}

// Проверяет корректность услуг, переданных при замене состава услуг проекта.
std::unordered_set<int> ProjectManager::validateReplacementServices(
    const Project& replacement, int projectId) const
{
    std::unordered_set<int> serviceIds;
    for (const auto& service : replacement.getServices())
    {
        if (!service)
            throw ValidationException("Service cannot be null");
        if (!serviceIds.insert(service->getId()).second)
            throw DuplicateEntityException("A service ID is duplicated in the project");

        for (int specialistId : service->getSpecialistIds())
        {
            if (specialists.findById(specialistId) == nullptr)
                throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
        }

        for (const auto& otherProject : projects)
        {
            if (otherProject.getId() == projectId)
                continue;
            if (otherProject.findServiceById(service->getId()) != nullptr)
                throw DuplicateEntityException("Service already exists in another project");
        }
    }
    return serviceIds;
}

// Проверяет согласованность связей задач с услугами проекта.
void ProjectManager::validateTaskServiceRelations(
    int projectId, const std::unordered_set<int>& serviceIds) const
{
    for (const auto& task : tasks)
    {
        if (task.getProjectId() == projectId && task.getServiceId().has_value() &&
            !serviceIds.contains(*task.getServiceId()))
            throw ValidationException("Cannot remove a service that is linked to an existing task");
    }
}

// Заменяет данные существующего проекта с сохранением необходимых связей.
void ProjectManager::replaceProject(Project replacement)
{
    const int projectId = replacement.getId();
    if (projects.findById(projectId) == nullptr)
        throw EntityNotFoundException("Project not found");
    if (campaigns.findById(replacement.getCampaignId()) == nullptr)
        throw EntityNotFoundException("Campaign not found");

    if (replacement.getStatus() == ProjectStatus::InProgress)
        validateProjectCanStart(replacement, projectId);

    if (replacement.getStatus() == ProjectStatus::Completed)
        validateProjectCanComplete(replacement, projectId);

    const std::unordered_set<int> serviceIds = validateReplacementServices(replacement, projectId);
    validateTaskServiceRelations(projectId, serviceIds);

    if (!projects.replaceById(projectId, std::move(replacement)))
        throw EntityNotFoundException("Project not found");

    logger.log(LogLevel::Info, std::format("Project updated transactionally: ID = {}", projectId));
}

// Удаляет проект после проверки связанных задач и других зависимых данных.
void ProjectManager::removeProject(int projectId)
{
    if (projects.findById(projectId) == nullptr)
        throw EntityNotFoundException("Project not found");

    for (const auto& task : tasks)
    {
        if (task.getProjectId() == projectId)
            throw ValidationException("Cannot delete a project that has tasks");
    }
    projects.removeById(projectId);
    logger.log(LogLevel::Info, std::format("Project removed: ID = {}", projectId));
}

// Находит проект по идентификатору.
const Project* ProjectManager::findProjectById(int projectId) const
{
    return projects.findById(projectId);
}

// Возвращает коллекцию проектов.
const Collection<Project>& ProjectManager::getProjects() const
{
    return projects;
}

// Изменяет статус проекта с проверкой допустимого перехода.
void ProjectManager::setProjectStatus(int projectId, ProjectStatus status)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (status == ProjectStatus::InProgress)
    {
        readinessChecker.checkProject(*project, campaigns, projects, specialists, users, tasks);
        if (!readinessChecker.isReady())
        {
            std::string message = "The project is not ready to start";
            for (const auto& issue : readinessChecker.getIssues())
                message += "; " + issue;
            throw ValidationException(message);
        }
    }

    if (status == ProjectStatus::Completed)
    {
        if (project->getStatus() != ProjectStatus::Completed)
            throw ValidationException("Use completeProject() to finish a project and set its actual end date atomically");
        validateProjectCanComplete(*project, projectId);
    }

    project->setStatus(status);
    logger.log(LogLevel::Info, std::format("Project status changed: ID = {}", projectId));
}

// Завершает проект после проверки состояния задач и условий завершения.
void ProjectManager::completeProject(int projectId, const Date& actualEndDate)
{
    Project* project = projects.findById(projectId);
    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (project->getStatus() != ProjectStatus::InProgress)
        throw ValidationException("Only an in-progress project can be completed");

    validateProjectTasksCanComplete(projectId);
    project->complete(actualEndDate);
    logger.log(LogLevel::Info, std::format("Project completed: ID = {}", projectId));
}

// Устанавливает плановый период выполнения проекта и проверяет даты.
void ProjectManager::setProjectPeriod(int projectId, const Date& startDate, const Date& plannedEndDate)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (plannedEndDate < startDate)
        throw ValidationException("Planned end date cannot be earlier than start date");
    if (project->getActualEndDate().has_value() && *project->getActualEndDate() < startDate)
        throw ValidationException("Actual end date cannot be earlier than start date");

    if (startDate > project->getPlannedEndDate())
    {
        project->setPlannedEndDate(plannedEndDate);
        project->setStartDate(startDate);
    }
    else
    {
        project->setStartDate(startDate);
        project->setPlannedEndDate(plannedEndDate);
    }

    logger.log(LogLevel::Info, std::format("Project period changed: ID = {}", projectId));
}

// Сохраняет или очищает фактическую дату завершения проекта.
void ProjectManager::setProjectActualEndDate(int projectId, std::optional<Date> actualEndDate)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (actualEndDate && project->getStatus() != ProjectStatus::Completed)
        throw ValidationException("Use completeProject() to finish an unfinished project");
    if (!actualEndDate && project->getStatus() == ProjectStatus::Completed)
        throw ValidationException("Completed project must have an actual end date");

    project->setActualEndDate(std::move(actualEndDate));
    logger.log(LogLevel::Info, std::format("Project actual end date changed: ID = {}", projectId));
}

// Вычисляет суммарную стоимость услуг выбранного проекта.
double ProjectManager::calculateProjectCost(int projectId) const
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    return project->calculateTotalCost();
}

// Находит проекты, находящиеся в указанном статусе.
std::vector<const Project*> ProjectManager::findProjectsByStatus(ProjectStatus status) const
{
    return std::as_const(projects).findIf([status](const Project& project)
    {
        return project.getStatus() == status;
    });
}

// Находит проекты, относящиеся к выбранной рекламной кампании.
std::vector<const Project*> ProjectManager::findProjectsByCampaign(int campaignId) const
{
    return std::as_const(projects).findIf([campaignId](const Project& project)
    {
        return project.getCampaignId() == campaignId;
    });
}

// Сортирует проекты по плановой дате завершения.
void ProjectManager::sortProjectsByDeadline()
{
    projects.sort([](const Project& first, const Project& second)
    {
        return first.getPlannedEndDate() < second.getPlannedEndDate();
    });

    logger.log(LogLevel::Info, "Projects sorted by planned end date");
}

// Добавляет услугу в проект после проверки её данных и идентификатора.
void ProjectManager::addService(int projectId, ServicePtr service)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!service)
        throw ValidationException("Service cannot be null");

    int serviceId = service->getId();

    for (const auto& specialistId : service->getSpecialistIds())
    {
        if (specialists.findById(specialistId) == nullptr)
            throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
    }

    for (const auto& currentProject : projects)
    {
        if (currentProject.findServiceById(serviceId) != nullptr)
            throw DuplicateEntityException("Service already exists in the system");
    }

    project->addService(std::move(service));
    logger.log(LogLevel::Info, std::format("Service added: project ID = {}, service ID = {}", projectId, serviceId));
}

// Обновляет параметры услуги, сохраняя её тип и связь с проектом.
void ProjectManager::updateService(int projectId, ServicePtr service)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (!service)
        throw ValidationException("Service cannot be null");

    const int serviceId = service->getId();
    if (project->findServiceById(serviceId) == nullptr)
        throw EntityNotFoundException("Service not found");

    for (const auto& currentProject : projects)
    {
        if (currentProject.getId() != projectId && currentProject.findServiceById(serviceId) != nullptr)
            throw DuplicateEntityException("Service already exists in another project");
    }

    for (int specialistId : service->getSpecialistIds())
    {
        if (specialists.findById(specialistId) == nullptr)
            throw EntityNotFoundException(std::format("Specialist with ID {} not found", specialistId));
    }

    if (!project->replaceService(std::move(service)))
        throw EntityNotFoundException("Service not found");

    logger.log(LogLevel::Info, std::format("Service updated: project ID = {}, service ID = {}", projectId, serviceId));
}

// Удаляет услугу из проекта после проверки связанных задач.
void ProjectManager::removeService(int projectId, int serviceId)
{
    Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");
    if (project->findServiceById(serviceId) == nullptr)
        throw EntityNotFoundException("Service not found");
    for (const auto& task : tasks)
    {
        if (task.getProjectId() == projectId && task.getServiceId() == serviceId)
            throw ValidationException("Cannot delete a service that is linked to a task");
    }
    project->removeService(serviceId);

    logger.log(LogLevel::Info, std::format("Service removed: project ID = {}, service ID = {}", projectId, serviceId));
}

// Находит услугу внутри проекта по её идентификатору.
const Service* ProjectManager::findServiceById(int projectId, int serviceId) const
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    const Service* service = project->findServiceById(serviceId);

    if (service == nullptr)
        throw EntityNotFoundException("Service not found");

    return service;
}

// Вычисляет стоимость выбранной услуги по её типу и параметрам.
double ProjectManager::calculateServiceCost(int projectId, int serviceId) const
{
    const Service* service = findServiceById(projectId, serviceId);
    return service->calculateCost();
}

// Запускает проверку готовности проекта и возвращает список обнаруженных замечаний.
std::vector<std::string> ProjectManager::checkProjectReadiness(int projectId)
{
    const Project* project = projects.findById(projectId);

    if (project == nullptr)
        throw EntityNotFoundException("Project not found");

    readinessChecker.checkProject(*project, campaigns, projects, specialists, users, tasks);
    std::vector<std::string> issues = readinessChecker.getIssues();

    if (issues.empty())
        logger.log(LogLevel::Info, std::format("Project readiness check passed: ID = {}", projectId));
    else
        logger.log(LogLevel::Warning, std::format("Project readiness check found {} issues: ID = {}", issues.size(), projectId));

    return issues;
}

// Возвращает признак готовности проекта на основании результата полной проверки.
bool ProjectManager::isProjectReady(int projectId)
{
    return checkProjectReadiness(projectId).empty();
}

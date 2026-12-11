#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"
#include "../headers/fileManager.h"
#include "../headers/logger.h"
#include "../headers/clientManager.h"
#include "../headers/specialistManager.h"
#include "../headers/campaignManager.h"
#include "../headers/projectManager.h"
#include "../headers/user.h"
#include "../headers/clientInteraction.h"
#include "../headers/campaignExpense.h"
#include "../headers/task.h"
#include "../headers/taskComment.h"
#include "../headers/timeEntry.h"
#include "../headers/notification.h"
#include "../headers/userManager.h"
#include "../headers/authManager.h"
#include "../headers/authorizationManager.h"
#include "../headers/taskManager.h"
#include "../headers/clientInteractionManager.h"
#include "../headers/campaignExpenseManager.h"
#include "../headers/taskCommentManager.h"
#include "../headers/timeEntryManager.h"
#include "../headers/notificationManager.h"
#include "../headers/workloadService.h"
#include "../headers/reportService.h"
#include "../headers/auditManager.h"

#include <filesystem>

class AgencySystem
{
private:
    Collection<Client> clients;
    Collection<Specialist> specialists;
    Collection<AdvertisingCampaign> campaigns;
    Collection<Project> projects;
    Collection<User> users;
    Collection<ClientInteraction> clientInteractions;
    Collection<CampaignExpense> campaignExpenses;
    Collection<Task> tasks;
    Collection<TaskComment> taskComments;
    Collection<TimeEntry> timeEntries;
    Collection<Notification> notifications;

    // Пути задаются относительно корневого каталога проекта и папки data, найденных при запуске.
    // Благодаря этому проект можно переносить между компьютерами и каталогами сборки.
    FileManager fileManager{"data/agency.txt"};
    Logger logger{"logs/agency.log"};

    ClientManager clientManager{clients, campaigns, clientInteractions, logger};
    SpecialistManager specialistManager{specialists, projects, logger};
    CampaignManager campaignManager{campaigns, clients, projects, campaignExpenses, logger};
    ProjectManager projectManager{projects, campaigns, specialists, users, tasks, logger};
    UserManager userManager{users, specialists, logger};
    TaskManager taskManager{tasks, projects, specialists, users, logger};
    ClientInteractionManager clientInteractionManager{clientInteractions, clients, users, logger};
    CampaignExpenseManager campaignExpenseManager{campaignExpenses, campaigns, users, logger};
    TaskCommentManager taskCommentManager{taskComments, tasks, users, logger};
    TimeEntryManager timeEntryManager{timeEntries, tasks, specialists, users, logger};
    NotificationManager notificationManager{notifications, users, logger};
    WorkloadService workloadService{tasks, timeEntries, specialists};
    ReportService reportService{clients, specialists, campaigns, projects, tasks};
    AuditManager auditManager{"logs/audit.log"};
public:
    AgencySystem() = default;
    AgencySystem(const AgencySystem&) = delete;
    AgencySystem& operator=(const AgencySystem&) = delete;
    AgencySystem(AgencySystem&&) = delete;
    AgencySystem& operator=(AgencySystem&&) = delete;

    ClientManager& getClientManager() { return clientManager; }
    const ClientManager& getClientManager() const { return clientManager; }
    SpecialistManager& getSpecialistManager() { return specialistManager; }
    const SpecialistManager& getSpecialistManager() const { return specialistManager; }
    CampaignManager& getCampaignManager() { return campaignManager; }
    const CampaignManager& getCampaignManager() const { return campaignManager; }
    ProjectManager& getProjectManager() { return projectManager; }
    const ProjectManager& getProjectManager() const { return projectManager; }
    UserManager& getUserManager() { return userManager; }
    const UserManager& getUserManager() const { return userManager; }
    TaskManager& getTaskManager() { return taskManager; }
    const TaskManager& getTaskManager() const { return taskManager; }
    ClientInteractionManager& getClientInteractionManager() { return clientInteractionManager; }
    const ClientInteractionManager& getClientInteractionManager() const { return clientInteractionManager; }
    CampaignExpenseManager& getCampaignExpenseManager() { return campaignExpenseManager; }
    const CampaignExpenseManager& getCampaignExpenseManager() const { return campaignExpenseManager; }
    TaskCommentManager& getTaskCommentManager() { return taskCommentManager; }
    const TaskCommentManager& getTaskCommentManager() const { return taskCommentManager; }
    TimeEntryManager& getTimeEntryManager() { return timeEntryManager; }
    const TimeEntryManager& getTimeEntryManager() const { return timeEntryManager; }
    NotificationManager& getNotificationManager() { return notificationManager; }
    const NotificationManager& getNotificationManager() const { return notificationManager; }
    const Collection<User>& getUsers() const { return users; }
    const Collection<Task>& getTasks() const { return tasks; }
    const Collection<CampaignExpense>& getCampaignExpenses() const { return campaignExpenses; }
    const Collection<ClientInteraction>& getClientInteractions() const { return clientInteractions; }
    const WorkloadService& getWorkloadService() const { return workloadService; }
    const ReportService& getReportService() const { return reportService; }
    AuthManager getAuthManager() { return AuthManager(userManager, specialists, logger); }
    const AuditManager& getAuditManager() const noexcept { return auditManager; }
    void recordAudit(int userId, std::string_view action, std::string_view entityType,
                     int entityId, std::string_view details) const noexcept
    { auditManager.record(userId, action, entityType, entityId, details); }

    void saveAll() const;
    void loadAll();
    const std::filesystem::path& getDataFilePath() const noexcept { return fileManager.getFilePath(); }
    void logInfo(std::string_view message) const noexcept { logger.log(LogLevel::Info, message); }
    void logWarning(std::string_view message) const noexcept { logger.log(LogLevel::Warning, message); }
    void logError(std::string_view message) const noexcept { logger.log(LogLevel::Error, message); }
};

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
#include "../headers/projectIntelligenceService.h"
#include "../headers/reportService.h"
#include "../headers/auditManager.h"

#include <filesystem>

struct AgencyData
{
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
};

struct AgencyManagers
{
    ClientManager clientManager;
    SpecialistManager specialistManager;
    CampaignManager campaignManager;
    ProjectManager projectManager;
    UserManager userManager;
    TaskManager taskManager;
    ClientInteractionManager clientInteractionManager;
    CampaignExpenseManager campaignExpenseManager;
    TaskCommentManager taskCommentManager;
    TimeEntryManager timeEntryManager;
    NotificationManager notificationManager;

    AgencyManagers(AgencyData& data, const AuditManager& auditManager, Logger& logger)
        : clientManager(data.clients, data.campaigns, data.clientInteractions, logger),
          specialistManager(data.specialists,
              SpecialistHistoryCollections{data.projects, data.tasks, data.timeEntries, data.users, auditManager}, logger),
          campaignManager(data.campaigns, data.clients, data.projects, data.campaignExpenses, logger),
          projectManager(data.projects, data.campaigns, data.specialists, data.users, data.tasks, logger),
          userManager(data.users, data.specialists,
              UserHistoryCollections{data.tasks, data.projects, data.taskComments, data.timeEntries,
                  data.clientInteractions, data.campaignExpenses, data.notifications, auditManager}, logger),
          taskManager(data.tasks, data.projects, data.specialists, data.users, logger),
          clientInteractionManager(data.clientInteractions, data.clients, data.users, logger),
          campaignExpenseManager(data.campaignExpenses, data.campaigns, data.users, logger),
          taskCommentManager(data.taskComments, data.tasks, data.users, data.specialists, logger),
          timeEntryManager(data.timeEntries, data.tasks, data.projects, data.specialists, data.users, logger),
          notificationManager(data.notifications, data.users, data.tasks, logger)
    {
    }
};

struct AgencyServices
{
    WorkloadService workloadService;
    ReportService reportService;
    ProjectIntelligenceService projectIntelligenceService;

    explicit AgencyServices(const AgencyData& data)
        : workloadService(data.tasks, data.timeEntries, data.specialists),
          reportService(data.clients, data.specialists, data.campaigns, data.projects, data.tasks),
          projectIntelligenceService(data.projects, data.campaigns, data.specialists, data.users,
                                     data.tasks, data.timeEntries)
    {
    }
};

class AgencySystem
{
private:
    AgencyData data;
    FileManager fileManager{"data/agency.txt"};
    Logger logger{"logs/agency.log"};
    AuditManager auditManager{"logs/audit.log"};
    AgencyManagers managers{data, auditManager, logger};
    AgencyServices services{data};

public:
    AgencySystem() = default;
    AgencySystem(const AgencySystem&) = delete;
    AgencySystem& operator=(const AgencySystem&) = delete;
    AgencySystem(AgencySystem&&) = delete;
    AgencySystem& operator=(AgencySystem&&) = delete;

    AgencyData& getData() noexcept { return data; }
    const AgencyData& getData() const noexcept { return data; }
    AgencyManagers& getManagers() noexcept { return managers; }
    const AgencyManagers& getManagers() const noexcept { return managers; }
    AgencyServices& getServices() noexcept { return services; }
    const AgencyServices& getServices() const noexcept { return services; }

    AuthManager getAuthManager() { return AuthManager(managers.userManager, data.specialists, logger); }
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

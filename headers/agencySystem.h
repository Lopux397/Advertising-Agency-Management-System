#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"
#include "../headers/fileManager.h"
#include "../headers/logger.h"
#include "../headers/projectReadinessChecker.h"

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class AgencySystem
{
private:
    Collection<Client> clients;
    Collection<Specialist> specialists;
    Collection<AdvertisingCampaign> campaigns;
    Collection<Project> projects;

    FileManager fileManager;
    Logger logger;
    ProjectReadinessChecker readinessChecker;
public:
    AgencySystem();

    int addClient(std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email);
    void updateClient(int clientId, std::string_view name, std::string_view contactPerson, std::string_view phone, std::string_view email);
    void removeClient(int clientId);
    const Client* findClientById(int clientId) const;
    const Collection<Client>& getClients() const;
    std::vector<const Client*> findClientsByName(std::string_view name) const;

    int addSpecialist(std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email);
    void updateSpecialist(int specialistId, std::string_view name, SpecialistType specialization, std::string_view phone, std::string_view email);
    void removeSpecialist(int specialistId);
    const Specialist* findSpecialistById(int specialistId) const;
    const Collection<Specialist>& getSpecialists() const;
    std::vector<const Specialist*> findSpecialistsByType(SpecialistType specialization) const;

    int addCampaign(int clientId, const Budget& budget, std::string_view name, std::string_view description, const Date& startDate, const Date& endDate, CampaignStatus status);
    void updateCampaign(int campaignId, std::string_view name, std::string_view description);
    void removeCampaign(int campaignId);
    const AdvertisingCampaign* findCampaignById(int campaignId) const;
    const Collection<AdvertisingCampaign>& getCampaigns() const;
    void changeCampaignClient(int campaignId, int newClientId);
    void setCampaignStatus(int campaignId, CampaignStatus status);
    void setCampaignPeriod(int campaignId, const Date& startDate, const Date& endDate);

    void setCampaignBudget(int campaignId, double amount);
    void addCampaignExpense(int campaignId, double amount);
    double getCampaignRemainingBudget(int campaignId) const;
    double getCampaignSpentAmount(int campaignId) const;

    int addProject(Project project);
    void updateProject(int projectId, std::string_view name, std::string_view description);
    void removeProject(int projectId);
    const Project* findProjectById(int projectId) const;
    const Collection<Project>& getProjects() const;
    void setProjectStatus(int projectId, ProjectStatus status);
    void setProjectPeriod(int projectId, const Date& startDate, const Date& plannedEndDate);
    void setProjectActualEndDate(int projectId, std::optional<Date> actualEndDate);
    double calculateProjectCost(int projectId) const;

    void addService(int projectId, ServicePtr service);
    void removeService(int projectId, int serviceId);
    const Service* findServiceById(int projectId, int serviceId) const;
    void assignSpecialist(int projectId, int serviceId, int specialistId);
    void removeSpecialistFromService(int projectId, int serviceId, int specialistId);
    double calculateServiceCost(int projectId, int serviceId) const;

    std::vector<std::string> checkProjectReadiness(int projectId);
    bool isProjectReady(int projectId);

    std::vector<const Project*> findProjectsByStatus(ProjectStatus status) const;
    std::vector<const Project*> findProjectsByCampaign(int campaignId) const;

    void sortClientsByName();
    void sortProjectsByDeadline();
    void sortCampaignsByStartDate();

    void saveAll() const;
    void loadAll();
};

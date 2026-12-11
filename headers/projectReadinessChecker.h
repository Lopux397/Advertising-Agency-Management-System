#pragma once

#include "../headers/collection.h"
#include "../headers/project.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/specialist.h"
#include "../headers/task.h"
#include "../headers/user.h"

#include <vector>
#include <string>
#include <unordered_set>

namespace ProjectReadinessUtils
{
// Ограничения проверяются раздельно: модель не связывает зарегистрированные расходы с услугами.
bool recordedExpensesExceedBudget(const Budget& budget);
bool projectCostsExceedBudget(const Collection<Project>& projects, int campaignId, const Budget& budget);
}

class ProjectReadinessChecker
{
private:
    std::vector<std::string> issues;

    const AdvertisingCampaign* findCampaign(
        const Project& project, const Collection<AdvertisingCampaign>& campaigns);
    void checkTask(const Project& project, const Task& task,
                   const Collection<Specialist>& specialists, const Collection<User>& users,
                   std::unordered_set<int>& coveredServiceIds, bool& hasActiveTasks);
    void checkTasks(const Project& project, const Collection<Task>& tasks,
                    const Collection<Specialist>& specialists, const Collection<User>& users,
                    std::unordered_set<int>& coveredServiceIds, bool& hasActiveTasks);
    void checkBudget(const Project& project, const AdvertisingCampaign* campaign,
                     const Collection<Project>& projects, bool checkBudgetLimits);
public:
    const std::vector<std::string>& getIssues() const;

    bool isReady() const;

    void checkProject(const Project& project, const Collection<AdvertisingCampaign>& campaigns,
                      const Collection<Project>& projects, const Collection<Specialist>& specialists,
                      const Collection<User>& users, const Collection<Task>& tasks,
                      bool checkBudgetLimits = true);
};
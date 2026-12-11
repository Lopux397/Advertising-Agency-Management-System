#pragma once

#include "../headers/collection.h"
#include "../headers/task.h"
#include "../headers/project.h"
#include "../headers/specialist.h"
#include "../headers/user.h"
#include "../headers/logger.h"

#include <optional>
#include <string_view>
#include <vector>

class TaskManager
{
private:
    Collection<Task>& tasks;
    const Collection<Project>& projects;
    const Collection<Specialist>& specialists;
    const Collection<User>& users;
    Logger& logger;

public:
    TaskManager(Collection<Task>& tasksTemp, const Collection<Project>& projectsTemp,
                const Collection<Specialist>& specialistsTemp, const Collection<User>& usersTemp, Logger& loggerTemp)
        : tasks(tasksTemp), projects(projectsTemp), specialists(specialistsTemp), users(usersTemp), logger(loggerTemp) {}

    int addTask(int projectId, std::optional<int> serviceId, std::string_view title,
                std::string_view description, const User& actor, TaskPriority priority,
                const Date& startDate, const Date& dueDate, int estimatedMinutes);
    void updateTask(int taskId, std::string_view title, std::string_view description,
                    TaskPriority priority, const Date& startDate, const Date& dueDate,
                    int estimatedMinutes, const User& actor);
    void assignSpecialist(int taskId, int specialistId, const User& actor);
    void removeAssignee(int taskId, const User& actor);
    void changeStatus(int taskId, TaskStatus status, const User& actor);
    void removeTask(int taskId, const User& actor);

    const Task* findTaskById(int taskId) const;
    const Collection<Task>& getTasks() const;
    std::vector<const Task*> findTasksByProject(int projectId) const;
    std::vector<const Task*> findTasksBySpecialist(int specialistId) const;
    std::vector<const Task*> findTasksByStatus(TaskStatus status) const;
    std::vector<const Task*> getOverdueTasks(const Date& currentDate) const;
    int getProjectProgressPercent(int projectId) const;
};

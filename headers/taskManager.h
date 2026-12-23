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

    void validateSpecialistTransition(const Task& task, TaskStatus current,
                                      TaskStatus target, const User& actor) const;
    void validateManagerTransition(TaskStatus current, TaskStatus target, const User& actor) const;

public:
    // Сохраняет ссылки на задачи и связанные коллекции, необходимые для проверки и назначения исполнителей.
    TaskManager(Collection<Task>& tasksTemp, const Collection<Project>& projectsTemp,
                const Collection<Specialist>& specialistsTemp, const Collection<User>& usersTemp, Logger& loggerTemp)
        : tasks(tasksTemp), projects(projectsTemp), specialists(specialistsTemp), users(usersTemp), logger(loggerTemp) {}

    int addTask(const Task::CreateData& data, const User& actor);
    void updateTask(int taskId, const Task::UpdateData& data, const User& actor);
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

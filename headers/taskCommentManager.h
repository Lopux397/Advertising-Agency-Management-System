#pragma once

#include "../headers/collection.h"
#include "../headers/taskComment.h"
#include "../headers/task.h"
#include "../headers/user.h"
#include "../headers/specialist.h"
#include "../headers/logger.h"

class TaskCommentManager
{
private:
    Collection<TaskComment>& comments;
    const Collection<Task>& tasks;
    const Collection<User>& users;
    const Collection<Specialist>& specialists;
    Logger& logger;
public:
    // Сохраняет ссылки на комментарии, задачи, пользователей и специалистов.
    TaskCommentManager(Collection<TaskComment>& commentsTemp, const Collection<Task>& tasksTemp,
                       const Collection<User>& usersTemp, const Collection<Specialist>& specialistsTemp,
                       Logger& loggerTemp)
        : comments(commentsTemp), tasks(tasksTemp), users(usersTemp), specialists(specialistsTemp),
          logger(loggerTemp) {}

    int addComment(int taskId, const User& author, const Date& date, std::string_view text);
    const Collection<TaskComment>& getComments() const;
};

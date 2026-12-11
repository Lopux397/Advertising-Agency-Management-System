#pragma once

#include "../headers/collection.h"
#include "../headers/taskComment.h"
#include "../headers/task.h"
#include "../headers/user.h"
#include "../headers/logger.h"

class TaskCommentManager
{
private:
    Collection<TaskComment>& comments;
    const Collection<Task>& tasks;
    const Collection<User>& users;
    Logger& logger;
public:
    TaskCommentManager(Collection<TaskComment>& commentsTemp, const Collection<Task>& tasksTemp,
                       const Collection<User>& usersTemp, Logger& loggerTemp)
        : comments(commentsTemp), tasks(tasksTemp), users(usersTemp), logger(loggerTemp) {}

    int addComment(int taskId, const User& author, const Date& date, std::string_view text);
    const Collection<TaskComment>& getComments() const;
};

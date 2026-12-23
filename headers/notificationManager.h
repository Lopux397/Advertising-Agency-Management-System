#pragma once

#include "../headers/collection.h"
#include "../headers/notification.h"
#include "../headers/user.h"
#include "../headers/task.h"
#include "../headers/logger.h"

#include <vector>

class NotificationManager
{
private:
    Collection<Notification>& notifications;
    const Collection<User>& users;
    const Collection<Task>& tasks;
    Logger& logger;
public:
    // Сохраняет ссылки на уведомления, пользователей и задачи для управления уведомлениями.
    NotificationManager(Collection<Notification>& notificationsTemp,
                        const Collection<User>& usersTemp, const Collection<Task>& tasksTemp,
                        Logger& loggerTemp)
        : notifications(notificationsTemp), users(usersTemp), tasks(tasksTemp), logger(loggerTemp) {}

    int addNotification(int userId, NotificationType type, std::string_view message,
                        const Date& date, int relatedTaskId = 0);
    void markAsRead(int notificationId, const User& actor);
    std::vector<const Notification*> findUnread(int userId) const;
    const Collection<Notification>& getNotifications() const;
};

#include "../headers/notificationManager.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/duplicateEntityException.h"

#include <format>
#include <utility>

// Создаёт уведомление для пользователя и сохраняет связь с задачей, если она указана.
int NotificationManager::addNotification(int userId, NotificationType type, std::string_view message,
                                         const Date& date, int relatedTaskId)
{
    if (const User* user = users.findById(userId); user == nullptr || !user->isActive())
        throw EntityNotFoundException("Active notification recipient not found");
    if (relatedTaskId > 0 && tasks.findById(relatedTaskId) == nullptr)
        throw EntityNotFoundException("Related task not found");

    Notification notification(userId, type, message, date, relatedTaskId);
    const int id = notification.getId();
    if (!notifications.add(std::move(notification)))
        throw DuplicateEntityException("Notification already exists");
    logger.log(LogLevel::Info, std::format("Notification created: ID = {}, user ID = {}", id, userId));
    return id;
}
// Отмечает уведомление как прочитанное после проверки прав пользователя.
void NotificationManager::markAsRead(int notificationId, const User& actor)
{
    Notification* notification = notifications.findById(notificationId);
    if (notification == nullptr)
        throw EntityNotFoundException("Notification not found");
    if (const User& authenticatedActor = Authorization::requireStoredUser(users, actor);
        authenticatedActor.getId() != notification->getRecipientUserId() &&
        authenticatedActor.getRole() != Role::Admin)
        throw AuthorizationException("A user can mark only their own notifications as read");
    notification->markRead();
}
// Возвращает непрочитанные уведомления указанного пользователя.
std::vector<const Notification*> NotificationManager::findUnread(int userId) const
{
    if (users.findById(userId) == nullptr)
        throw EntityNotFoundException("User not found");
    return std::as_const(notifications).findIf([userId](const Notification& item)
    {
        return item.getRecipientUserId() == userId && !item.isRead();
    });
}
// Возвращает коллекцию уведомлений.
const Collection<Notification>& NotificationManager::getNotifications() const { return notifications; }

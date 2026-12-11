#include "../headers/notification.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

bool isValidNotificationType(NotificationType type) noexcept
{
    switch (type)
    {
    case NotificationType::TaskAssigned:
    case NotificationType::TaskReturned:
    case NotificationType::TaskSubmitted:
    case NotificationType::DeadlineApproaching:
    case NotificationType::TaskOverdue:
    case NotificationType::TaskUpdated:
    case NotificationType::General: return true;
    }
    return false;
}
Notification::Notification(int recipientUserIdTemp, NotificationType typeTemp,
                           std::string_view messageTemp, const Date& dateTemp, int relatedTaskIdTemp)
    : Notification(nextId++, recipientUserIdTemp, typeTemp, messageTemp, dateTemp, false, relatedTaskIdTemp) {}
Notification::Notification(int idTemp, int recipientUserIdTemp, NotificationType typeTemp,
                           std::string_view messageTemp, const Date& dateTemp,
                           bool isReadTemp, int relatedTaskIdTemp)
    : id(idTemp), recipientUserId(recipientUserIdTemp), type(typeTemp), message(messageTemp),
      createdDate(dateTemp), read(isReadTemp), relatedTaskId(relatedTaskIdTemp)
{
    if (id <= 0 || recipientUserId <= 0 || !isValidNotificationType(type) ||
        ValidationUtils::isBlank(message) || relatedTaskId < 0)
        throw ValidationException("Invalid notification data");
    if (id >= nextId) nextId = id + 1;
}
int Notification::getId() const noexcept { return id; }
int Notification::getRecipientUserId() const noexcept { return recipientUserId; }
NotificationType Notification::getType() const noexcept { return type; }
std::string_view Notification::getMessage() const noexcept { return message; }
const Date& Notification::getCreatedDate() const noexcept { return createdDate; }
bool Notification::isRead() const noexcept { return read; }
int Notification::getRelatedTaskId() const noexcept { return relatedTaskId; }
void Notification::markRead() noexcept { read = true; }
void Notification::save(std::ostream& os) const
{
    os << "NOTIFICATION#" << id << '#' << recipientUserId << '#' << static_cast<int>(type)
       << '#' << TextFieldCodec::encode(message) << '#';
    createdDate.save(os);
    os << '#' << (read ? 1 : 0) << '#' << relatedTaskId;
}
Notification Notification::restore(int idTemp, int recipientUserIdTemp, NotificationType typeTemp,
                                   std::string_view messageTemp, const Date& dateTemp,
                                   bool isReadTemp, int relatedTaskIdTemp)
{
    return Notification(idTemp, recipientUserIdTemp, typeTemp, messageTemp, dateTemp, isReadTemp, relatedTaskIdTemp);
}

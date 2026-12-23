#include "../headers/notification.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

// Проверяет, является ли тип уведомления допустимым.
bool isValidNotificationType(NotificationType type) noexcept
{
    using enum NotificationType;
    switch (type)
    {
    case TaskAssigned:
    case TaskReturned:
    case TaskSubmitted:
    case DeadlineApproaching:
    case TaskOverdue:
    case TaskUpdated:
    case General: return true;
    }
    return false;
}
// Создаёт уведомление и инициализирует его получателя, содержание, дату и состояние прочтения.
Notification::Notification(int recipientUserIdTemp, NotificationType typeTemp,
                           std::string_view messageTemp, const Date& dateTemp, int relatedTaskIdTemp)
    : Notification(nextId++, recipientUserIdTemp, typeTemp, messageTemp, dateTemp, false, relatedTaskIdTemp) {}
// Создаёт уведомление и инициализирует его получателя, содержание, дату и состояние прочтения.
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
// Возвращает идентификатор объекта.
int Notification::getId() const noexcept { return id; }
// Возвращает идентификатор пользователя, которому адресовано уведомление.
int Notification::getRecipientUserId() const noexcept { return recipientUserId; }
// Возвращает тип текущего объекта для дальнейшей обработки или отображения.
NotificationType Notification::getType() const noexcept { return type; }
// Возвращает текст уведомления.
std::string_view Notification::getMessage() const noexcept { return message; }
// Возвращает дату создания объекта.
const Date& Notification::getCreatedDate() const noexcept { return createdDate; }
// Проверяет, отмечено ли уведомление как прочитанное.
bool Notification::isRead() const noexcept { return read; }
// Возвращает идентификатор задачи, с которой связано уведомление.
int Notification::getRelatedTaskId() const noexcept { return relatedTaskId; }
// Изменяет состояние уведомления на «прочитано».
void Notification::markRead() noexcept { read = true; }
// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void Notification::save(std::ostream& os) const
{
    os << "NOTIFICATION#" << id << '#' << recipientUserId << '#' << std::to_underlying(type)
       << '#' << TextFieldCodec::encode(message) << '#';
    createdDate.save(os);
    os << '#' << (read ? 1 : 0) << '#' << relatedTaskId;
}
// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
Notification Notification::restore(int idTemp, int recipientUserIdTemp, NotificationType typeTemp,
                                   std::string_view messageTemp, const Date& dateTemp,
                                   bool isReadTemp, int relatedTaskIdTemp)
{
    return Notification(idTemp, recipientUserIdTemp, typeTemp, messageTemp, dateTemp, isReadTemp, relatedTaskIdTemp);
}

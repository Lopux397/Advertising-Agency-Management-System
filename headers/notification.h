#pragma once

#include "../headers/date.h"

#include <ostream>
#include <string>
#include <string_view>

enum class NotificationType
{
    TaskAssigned,
    TaskReturned,
    TaskSubmitted,
    DeadlineApproaching,
    TaskOverdue,
    TaskUpdated,
    General
};

class Notification
{
private:
    int id{};
    inline static int nextId{1};
    int recipientUserId{};
    NotificationType type{NotificationType::General};
    std::string message;
    Date createdDate;
    bool read{};
    int relatedTaskId{};

    Notification(int idTemp, int recipientUserIdTemp, NotificationType typeTemp,
                 std::string_view messageTemp, const Date& dateTemp, bool isReadTemp, int relatedTaskIdTemp);
public:
    Notification(int recipientUserIdTemp, NotificationType typeTemp, std::string_view messageTemp,
                 const Date& dateTemp, int relatedTaskIdTemp = 0);

    int getId() const noexcept;
    int getRecipientUserId() const noexcept;
    NotificationType getType() const noexcept;
    std::string_view getMessage() const noexcept;
    const Date& getCreatedDate() const noexcept;
    bool isRead() const noexcept;
    int getRelatedTaskId() const noexcept;
    void markRead() noexcept;
    void save(std::ostream& os) const;
    static Notification restore(int idTemp, int recipientUserIdTemp, NotificationType typeTemp,
                                std::string_view messageTemp, const Date& dateTemp,
                                bool isReadTemp, int relatedTaskIdTemp);
};

bool isValidNotificationType(NotificationType type) noexcept;

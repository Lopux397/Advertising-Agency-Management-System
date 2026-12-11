#pragma once

#include "../headers/date.h"

#include <ostream>
#include <string>
#include <string_view>

class TaskComment
{
private:
    int id{};
    inline static int nextId{1};
    int taskId{};
    int authorUserId{};
    Date createdDate;
    std::string text;

    TaskComment(int idTemp, int taskIdTemp, int authorUserIdTemp,
                const Date& createdDateTemp, std::string_view textTemp);
public:
    TaskComment(int taskIdTemp, int authorUserIdTemp,
                const Date& createdDateTemp, std::string_view textTemp);

    int getId() const noexcept;
    int getTaskId() const noexcept;
    int getAuthorUserId() const noexcept;
    const Date& getCreatedDate() const noexcept;
    std::string_view getText() const noexcept;
    void save(std::ostream& os) const;
    static TaskComment restore(int idTemp, int taskIdTemp, int authorUserIdTemp,
                               const Date& dateTemp, std::string_view textTemp);
};

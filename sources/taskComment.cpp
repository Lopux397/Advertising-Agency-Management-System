#include "../headers/taskComment.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

TaskComment::TaskComment(int taskIdTemp, int authorUserIdTemp,
                         const Date& createdDateTemp, std::string_view textTemp)
    : TaskComment(nextId++, taskIdTemp, authorUserIdTemp, createdDateTemp, textTemp) {}

TaskComment::TaskComment(int idTemp, int taskIdTemp, int authorUserIdTemp,
                         const Date& createdDateTemp, std::string_view textTemp)
    : id(idTemp), taskId(taskIdTemp), authorUserId(authorUserIdTemp),
      createdDate(createdDateTemp), text(textTemp)
{
    if (id <= 0 || taskId <= 0 || authorUserId <= 0 || ValidationUtils::isBlank(text))
        throw ValidationException("Invalid task comment data");
    if (id >= nextId) nextId = id + 1;
}
int TaskComment::getId() const noexcept { return id; }
int TaskComment::getTaskId() const noexcept { return taskId; }
int TaskComment::getAuthorUserId() const noexcept { return authorUserId; }
const Date& TaskComment::getCreatedDate() const noexcept { return createdDate; }
std::string_view TaskComment::getText() const noexcept { return text; }
void TaskComment::save(std::ostream& os) const
{
    os << "TASK_COMMENT#" << id << '#' << taskId << '#' << authorUserId << '#';
    createdDate.save(os);
    os << '#' << TextFieldCodec::encode(text);
}
TaskComment TaskComment::restore(int idTemp, int taskIdTemp, int authorUserIdTemp,
                                 const Date& dateTemp, std::string_view textTemp)
{
    return TaskComment(idTemp, taskIdTemp, authorUserIdTemp, dateTemp, textTemp);
}

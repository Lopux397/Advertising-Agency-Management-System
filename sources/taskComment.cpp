#include "../headers/taskComment.h"
#include "../headers/textFieldCodec.h"
#include "../headers/validationUtils.h"
#include "../exceptions/validationException.h"

// Создаёт комментарий и связывает его с задачей, автором и датой.
TaskComment::TaskComment(int taskIdTemp, int authorUserIdTemp,
                         const Date& createdDateTemp, std::string_view textTemp)
    : TaskComment(nextId++, taskIdTemp, authorUserIdTemp, createdDateTemp, textTemp) {}

// Создаёт комментарий и связывает его с задачей, автором и датой.
TaskComment::TaskComment(int idTemp, int taskIdTemp, int authorUserIdTemp,
                         const Date& createdDateTemp, std::string_view textTemp)
    : id(idTemp), taskId(taskIdTemp), authorUserId(authorUserIdTemp),
      createdDate(createdDateTemp), text(textTemp)
{
    if (id <= 0 || taskId <= 0 || authorUserId <= 0 || ValidationUtils::isBlank(text))
        throw ValidationException("Invalid task comment data");
    if (id >= nextId) nextId = id + 1;
}
// Возвращает идентификатор объекта.
int TaskComment::getId() const noexcept { return id; }
// Возвращает идентификатор задачи, с которой связана запись.
int TaskComment::getTaskId() const noexcept { return taskId; }
// Возвращает идентификатор пользователя, создавшего запись.
int TaskComment::getAuthorUserId() const noexcept { return authorUserId; }
// Возвращает дату создания объекта.
const Date& TaskComment::getCreatedDate() const noexcept { return createdDate; }
// Возвращает текст комментария или сообщения.
std::string_view TaskComment::getText() const noexcept { return text; }
// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void TaskComment::save(std::ostream& os) const
{
    os << "TASK_COMMENT#" << id << '#' << taskId << '#' << authorUserId << '#';
    createdDate.save(os);
    os << '#' << TextFieldCodec::encode(text);
}
// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
TaskComment TaskComment::restore(int idTemp, int taskIdTemp, int authorUserIdTemp,
                                 const Date& dateTemp, std::string_view textTemp)
{
    return TaskComment(idTemp, taskIdTemp, authorUserIdTemp, dateTemp, textTemp);
}

#include "../headers/taskCommentManager.h"
#include "../headers/authorizationUtils.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/duplicateEntityException.h"

#include <format>

// Добавляет комментарий к задаче, проверяя автора и связь с задачей.
int TaskCommentManager::addComment(int taskId, const User& author, const Date& date, std::string_view text)
{
    if (tasks.findById(taskId) == nullptr)
        throw EntityNotFoundException("Task not found");
    const User& storedAuthor = Authorization::requireStoredUser(users, author);
    if (storedAuthor.getRole() == Role::Specialist)
    {
        if (const Task& task = tasks.getById(taskId);
            !storedAuthor.getSpecialistId().has_value() || task.getAssignedSpecialistId() != storedAuthor.getSpecialistId())
            throw AuthorizationException("A specialist can comment only on assigned tasks");

        const Specialist* specialist = specialists.findById(*storedAuthor.getSpecialistId());
        if (specialist == nullptr || !specialist->isActive())
            throw AuthorizationException("The specialist profile is missing or inactive");
    }
    TaskComment comment(taskId, storedAuthor.getId(), date, text);
    const int id = comment.getId();
    if (!comments.add(std::move(comment)))
        throw DuplicateEntityException("Task comment already exists");
    logger.log(LogLevel::Info, std::format("Comment added to task: task ID = {}, comment ID = {}", taskId, id));
    return id;
}
// Возвращает комментарии, связанные с задачами.
const Collection<TaskComment>& TaskCommentManager::getComments() const { return comments; }

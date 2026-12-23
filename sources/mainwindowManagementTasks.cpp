#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementSubcontrollers.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"

#include "../headers/serviceEligibility.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/validationException.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QObject>
#include <QPushButton>
#include <QStringList>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextEdit>
#include <QVBoxLayout>

#include <cstddef>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace MainWindowUtils;
using namespace MainWindowManagementHelpers;


// Связывает интерфейс задач с основной системой и текущей пользовательской сессией.
MainWindowTasksController::MainWindowTasksController(MainWindowManagementController& controllerTemp)
    : controller(controllerTemp), window(controllerTemp.window), agency(controllerTemp.agency),
      currentSession(controllerTemp.currentSession), widgets(controllerTemp.tasks)
{
}


// Обновляет список задач с учётом текущих фильтров и прав пользователя.
void MainWindowTasksController::refreshTasks()
{
    if (!widgets.table)
        return;

    if (widgets.summaryLabel)
    {
        if (currentSession.getRole() == Role::Specialist && currentSession.getSpecialistId().has_value())
        {
            const QDate today = QDate::currentDate();
            const QDate weekStart = today.addDays(1 - today.dayOfWeek());
            const QDate weekEnd = weekStart.addDays(6);
            const auto workload = agency.getServices().workloadService.calculateWorkload(
                *currentSession.getSpecialistId(), fromQDate(weekStart), fromQDate(weekEnd), fromQDate(today));
            widgets.summaryLabel->setText(QStringLiteral(
                "Моя загрузка за текущую неделю: активных задач — %1, выполнено — %2, просрочено — %3. "
                "Планируемое время — %4 ч., фактическое — %5 ч., расчётная загрузка — %6 %%. "
                "План учитывает часть оценки задач, приходящуюся на выбранную неделю.")
                .arg(workload.activeTaskCount)
                .arg(workload.completedTaskCount)
                .arg(workload.overdueTaskCount)
                .arg(static_cast<double>(workload.estimatedMinutes) / 60.0, 0, 'f', 1)
                .arg(static_cast<double>(workload.recordedMinutes) / 60.0, 0, 'f', 1)
                .arg(workload.utilizationPercent, 0, 'f', 1));
            widgets.summaryLabel->show();
        }
        else
        {
            widgets.summaryLabel->clear();
            widgets.summaryLabel->hide();
        }
    }

    widgets.table->setSortingEnabled(false);
    widgets.table->setRowCount(0);
    for (const auto& task : agency.getData().tasks)
    {
        if (currentSession.getRole() == Role::Specialist &&
            task.getAssignedSpecialistId() != currentSession.getSpecialistId())
            continue;

        const Project* project = agency.getManagers().projectManager.findProjectById(task.getProjectId());
        const Specialist* specialist = task.getAssignedSpecialistId().has_value()
            ? agency.getManagers().specialistManager.findSpecialistById(*task.getAssignedSpecialistId()) : nullptr;
        const int row = widgets.table->rowCount();
        widgets.table->insertRow(row);
        widgets.table->setItem(row, 0, makeCell(QString::number(task.getId()), task.getId()));
        widgets.table->setItem(row, 1, makeCell(QString::fromUtf8(task.getTitle().data(), static_cast<qsizetype>(task.getTitle().size()))));
        widgets.table->setItem(row, 2, makeCell(project ? QString::fromUtf8(project->getName().data(), static_cast<qsizetype>(project->getName().size())) : QStringLiteral("—")));
        widgets.table->setItem(row, 3, makeCell(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("Не назначен")));
        widgets.table->setItem(row, 4, makeCell(toQDateValue(task.getDueDate()).toString(QStringLiteral("dd.MM.yyyy"))));
        widgets.table->setItem(row, 5, makeCell(taskPriorityText(task.getPriority())));
        widgets.table->setItem(row, 6, makeCell(taskStatusText(task.getStatus())));
    }
    widgets.table->setSortingEnabled(true);
    controller.refreshCalendar();
}

// Создаёт задачу в проекте после проверки обязательных данных и связанных объектов.
void MainWindowTasksController::addTask()
{
    controller.requireCurrentPermission(Permission::ManageTasks);
    if (agency.getManagers().projectManager.getProjects().empty())
    {
        QMessageBox::information(&window, QStringLiteral("Создание задачи"),
                                 QStringLiteral("Сначала необходимо создать проект."));
        return;
    }

    auto request = showNewTaskDialog(&window, agency, currentSession.getUserId());
    if (!request.has_value())
        return;

    int taskId = 0;
    if (const Task::CreateData taskData = request->taskData;
        !window.runSafely(QStringLiteral("Сохранение задачи"), [this, &taskId, &taskData]
        {
            const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
            if (actor == nullptr)
                throw AuthorizationException("Current user account was not found");
            taskId = agency.getManagers().taskManager.addTask(taskData, *actor);
            agency.recordAudit(currentSession.getUserId(), "CREATE", "TASK", taskId, taskData.title);
        }))
        return;

    if (const int assigneeId = request->assigneeId;
        assigneeId > 0 && !window.runSafely(QStringLiteral("Назначение исполнителя"), [this, taskId, assigneeId]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (actor == nullptr)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskManager.assignSpecialist(taskId, assigneeId, *actor);
        agency.recordAudit(currentSession.getUserId(), "ASSIGN", "TASK", taskId,
                           std::format("specialistId={}", assigneeId));
        notifyAssignedTask(agency, assigneeId, taskId);
    }))
        agency.logWarning("The task was created but its assignee could not be set");

    window.persistData();
    refreshTasks();
}

// Открывает редактирование выбранной задачи и сохраняет внесённые изменения.
void MainWindowTasksController::editSelectedTask()
{
    controller.requireCurrentPermission(Permission::ManageTasks);
    const int taskId = window.selectedId(widgets.table);
    const Task* existing = agency.getManagers().taskManager.findTaskById(taskId);
    if (!existing)
        return;
    if (existing->getStatus() == TaskStatus::Completed || existing->getStatus() == TaskStatus::Cancelled)
    {
        QMessageBox::information(&window, QStringLiteral("Изменение задачи"),
                                 QStringLiteral("Завершённую или отменённую задачу нельзя редактировать."));
        return;
    }

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Изменение задачи"));
    dialog.setMinimumWidth(470);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* titleEdit = new QLineEdit(QString::fromUtf8(existing->getTitle().data(),
        static_cast<qsizetype>(existing->getTitle().size())), &dialog);
    auto* descriptionEdit = new QTextEdit(&dialog);
    descriptionEdit->setPlainText(QString::fromUtf8(existing->getDescription().data(),
        static_cast<qsizetype>(existing->getDescription().size())));
    descriptionEdit->setMaximumHeight(90);
    auto* priorityCombo = new QComboBox(&dialog);
    priorityCombo->addItem(QStringLiteral("Низкий"), std::to_underlying(TaskPriority::Low));
    priorityCombo->addItem(QStringLiteral("Обычный"), std::to_underlying(TaskPriority::Normal));
    priorityCombo->addItem(QStringLiteral("Высокий"), std::to_underlying(TaskPriority::High));
    priorityCombo->addItem(QStringLiteral("Срочный"), std::to_underlying(TaskPriority::Urgent));
    priorityCombo->setCurrentIndex(priorityCombo->findData(std::to_underlying(existing->getPriority())));
    auto* startDate = new QDateEdit(toQDateValue(existing->getStartDate()), &dialog);
    auto* dueDate = new QDateEdit(toQDateValue(existing->getDueDate()), &dialog);
    startDate->setCalendarPopup(true);
    dueDate->setCalendarPopup(true);
    auto* estimate = new QSpinBox(&dialog);
    estimate->setRange(15, 100000);
    estimate->setSingleStep(30);
    estimate->setValue(existing->getEstimatedMinutes());

    form->addRow(QStringLiteral("Название:"), titleEdit);
    form->addRow(QStringLiteral("Описание:"), descriptionEdit);
    form->addRow(QStringLiteral("Приоритет:"), priorityCombo);
    form->addRow(QStringLiteral("Дата начала:"), startDate);
    form->addRow(QStringLiteral("Срок выполнения:"), dueDate);
    form->addRow(QStringLiteral("Планируемое время (мин.):"), estimate);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const std::string title = titleEdit->text().trimmed().toUtf8().toStdString();
    const std::string description = descriptionEdit->toPlainText().toUtf8().toStdString();
    const auto priority = static_cast<TaskPriority>(priorityCombo->currentData().toInt());
    const Date start = fromQDate(startDate->date());
    const Date due = fromQDate(dueDate->date());
    if (const int estimatedMinutes = estimate->value();
        !window.runSafely(QStringLiteral("Сохранение изменений задачи"), [this, taskId, &title, &description,
            priority, start, due, estimatedMinutes]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskManager.updateTask(
            taskId, Task::UpdateData{title, description, priority, start, due, estimatedMinutes}, *actor);
        agency.recordAudit(currentSession.getUserId(), "UPDATE", "TASK", taskId, title);
        window.persistData();
    }))
        return;

    refreshTasks();
    controller.refreshCalendar();
    controller.refreshReports();
}

// Отображает подробную информацию о выбранной задаче.
void MainWindowTasksController::showSelectedTaskDetails()
{
    const int taskId = window.selectedId(widgets.table);
    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    if (!task)
        return;

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Информация о задаче №%1").arg(taskId));
    dialog.resize(620, 520);
    auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();

    const Project* project = agency.getManagers().projectManager.findProjectById(task->getProjectId());
    const Specialist* specialist = task->getAssignedSpecialistId().has_value()
        ? agency.getManagers().specialistManager.findSpecialistById(*task->getAssignedSpecialistId()) : nullptr;

    auto* details = new QLabel(&dialog);
    details->setWordWrap(true);
    details->setTextFormat(Qt::PlainText);
    details->setText(QStringLiteral(
        "Задача: %1\nПроект: %2\nИсполнитель: %3\n"
        "Статус: %4\nПриоритет: %5\nНачало: %6\n"
        "Срок: %7\nПланируемое время: %8 ч.\nФактическое время: %9 ч.\n\nОписание:\n%10")
        .arg(QString::fromUtf8(task->getTitle().data(), static_cast<qsizetype>(task->getTitle().size())))
        .arg(project ? QString::fromUtf8(project->getName().data(), static_cast<qsizetype>(project->getName().size())) : QStringLiteral("—"))
        .arg(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("Не назначен"))
        .arg(taskStatusText(task->getStatus()))
        .arg(taskPriorityText(task->getPriority()))
        .arg(toQDateValue(task->getStartDate()).toString(QStringLiteral("dd.MM.yyyy")))
        .arg(toQDateValue(task->getDueDate()).toString(QStringLiteral("dd.MM.yyyy")))
        .arg(static_cast<double>(task->getEstimatedMinutes()) / 60.0, 0, 'f', 1)
        .arg(static_cast<double>(agency.getManagers().timeEntryManager.getTaskRecordedMinutes(taskId)) / 60.0, 0, 'f', 1)
        .arg(QString::fromUtf8(task->getDescription().data(), static_cast<qsizetype>(task->getDescription().size()))));
    layout->addWidget(details);

    auto* history = new QTextEdit(&dialog);
    history->setReadOnly(true);
    QString historyText;
    for (const auto& comment : agency.getManagers().taskCommentManager.getComments())
    {
        if (comment.getTaskId() != taskId)
            continue;
        const User* author = agency.getManagers().userManager.findUserById(comment.getAuthorUserId());
        historyText += QStringLiteral("[%1] %2: %3\n")
            .arg(toQDateValue(comment.getCreatedDate()).toString(QStringLiteral("dd.MM.yyyy")))
            .arg(author ? QString::fromUtf8(author->getUsername().data(), static_cast<qsizetype>(author->getUsername().size()))
                        : QStringLiteral("Неизвестный пользователь"))
            .arg(QString::fromUtf8(comment.getText().data(), static_cast<qsizetype>(comment.getText().size())));
    }
    for (const auto& entry : agency.getManagers().timeEntryManager.getEntries())
    {
        if (entry.getTaskId() != taskId)
            continue;
        const Specialist* author = agency.getManagers().specialistManager.findSpecialistById(entry.getSpecialistId());
        historyText += QStringLiteral("[%1] Учёт времени: %2 ч. — %3 (%4)\n")
            .arg(toQDateValue(entry.getWorkDate()).toString(QStringLiteral("dd.MM.yyyy")))
            .arg(static_cast<double>(entry.getDurationMinutes()) / 60.0, 0, 'f', 1)
            .arg(QString::fromUtf8(entry.getDescription().data(), static_cast<qsizetype>(entry.getDescription().size())))
            .arg(author ? QString::fromUtf8(author->getName().data(), static_cast<qsizetype>(author->getName().size()))
                        : QStringLiteral("Неизвестный специалист"));
    }
    history->setPlainText(historyText.isEmpty() ? QStringLiteral("Комментарии и записи рабочего времени отсутствуют.") : historyText);
    layout->addWidget(history);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    dialog.exec();
}

// Назначает выбранной задаче исполнителя, выбранного пользователем.
void MainWindowTasksController::assignSelectedTask()
{
    controller.requireCurrentPermission(Permission::ManageTasks);
    const int taskId = window.selectedId(widgets.table);
    if (taskId <= 0)
        return;
    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    if (task == nullptr)
        return;
    const Project* project = agency.getManagers().projectManager.findProjectById(task->getProjectId());
    if (project == nullptr)
        return;
    const Service* service = task->getServiceId().has_value()
        ? project->findServiceById(*task->getServiceId()) : nullptr;

    QStringList specialistNames;
    std::vector<int> specialistIds;
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive() || !hasActiveSpecialistAccount(agency, specialist.getId()))
            continue;
        if (service != nullptr && !isSpecialistEligibleForService(specialist, *service))
            continue;
        specialistNames.append(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())));
        specialistIds.push_back(specialist.getId());
    }
    if (specialistNames.isEmpty())
    {
        QMessageBox::information(&window, QStringLiteral("Назначение задачи"),
            QStringLiteral("Нет активных специалистов с действующими учётными записями. Сначала создайте учётную запись специалиста."));
        return;
    }
    bool accepted = false;
    const QString selected = QInputDialog::getItem(&window, QStringLiteral("Исполнитель"),
        QStringLiteral("Выберите специалиста:"), specialistNames, 0, false, &accepted);
    if (!accepted) return;
    const int index = specialistNames.indexOf(selected);
    if (index < 0) return;

    if (!window.runSafely(QStringLiteral("Назначение задачи"), [this, taskId, specialistId = specialistIds[static_cast<std::size_t>(index)]]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskManager.assignSpecialist(taskId, specialistId, *actor);
        agency.recordAudit(currentSession.getUserId(), "ASSIGN", "TASK", taskId,
                           std::format("specialistId={}", specialistId));
        notifyAssignedTask(agency, specialistId, taskId);
        window.persistData();
    }))
        return;
    refreshTasks();
}

// Изменяет статус выбранной задачи с учётом прав и допустимых переходов.
void MainWindowTasksController::changeSelectedTaskStatus(TaskStatus status)
{
    const int taskId = window.selectedId(widgets.table);
    if (taskId <= 0)
        return;

    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    if (task == nullptr)
        return;

    if (const TaskStatus previousStatus = task->getStatus();
        !window.runSafely(QStringLiteral("Изменение состояния задачи"),
        [this, taskId, status, previousStatus]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");

        agency.getManagers().taskManager.changeStatus(taskId, status, *actor);
        agency.recordAudit(currentSession.getUserId(), "STATUS", "TASK", taskId,
                           std::format("status={}", std::to_underlying(status)));

        const Task* updated = agency.getManagers().taskManager.findTaskById(taskId);
        if (updated == nullptr)
            return;

        notifyTaskStatusChanged(agency, *updated, status, previousStatus);
        if (status == TaskStatus::OnReview)
            notifyManagersAboutReview(agency, taskId);
        window.persistData();
    }))
        return;

    refreshTasks();
}

// Добавляет комментарий к выбранной задаче от имени текущего пользователя.
void MainWindowTasksController::addCommentToSelectedTask()
{
    const int taskId = window.selectedId(widgets.table);
    if (taskId <= 0) return;
    bool accepted = false;
    const QString text = QInputDialog::getMultiLineText(&window, QStringLiteral("Комментарий"),
        QStringLiteral("Введите комментарий к задаче:"), {}, &accepted);
    if (!accepted || text.trimmed().isEmpty()) return;
    if (!window.runSafely(QStringLiteral("Добавление комментария"), [this, taskId, text]
    {
        const User* author = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!author)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().taskCommentManager.addComment(taskId, *author, fromQDate(QDate::currentDate()),
                                                  text.toUtf8().toStdString());
        agency.recordAudit(currentSession.getUserId(), "COMMENT", "TASK", taskId, "Task comment added");
        window.persistData();
    }))
        return;
}

// Регистрирует время, затраченное текущим специалистом на выбранную задачу.
void MainWindowTasksController::recordTimeForSelectedTask()
{
    const int taskId = window.selectedId(widgets.table);
    if (taskId <= 0) return;
    bool accepted = false;
    const int minutes = QInputDialog::getInt(&window, QStringLiteral("Учёт времени"),
        QStringLiteral("Сколько минут было затрачено?"), 60, 1, 1440, 15, &accepted);
    if (!accepted) return;
    const QString description = QInputDialog::getText(&window, QStringLiteral("Учёт времени"),
        QStringLiteral("Кратко опишите выполненную работу:"), QLineEdit::Normal, {}, &accepted);
    if (!accepted) return;
    if (!window.runSafely(QStringLiteral("Запись рабочего времени"), [this, taskId, minutes, description]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().timeEntryManager.addEntry(taskId, *actor, fromQDate(QDate::currentDate()),
                                              minutes, description.toUtf8().toStdString());
        agency.recordAudit(currentSession.getUserId(), "TIME", "TASK", taskId,
                           std::format("minutes={}", minutes));
        window.persistData();
    }))
        return;
}

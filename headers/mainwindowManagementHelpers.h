#pragma once

#include "../headers/campaignExpense.h"
#include "../headers/clientInteraction.h"
#include "../headers/date.h"
#include "../headers/notification.h"
#include "../headers/projectIntelligenceEngine.h"
#include "../headers/role.h"
#include "../headers/task.h"

#include <QDate>
#include <QString>

#include <filesystem>
#include <optional>
#include <string>

class AgencySystem;
class QComboBox;
class QTableWidget;
class QTableWidgetItem;
class QWidget;

namespace MainWindowManagementHelpers
{
Date fromQDate(const QDate& value);
QString projectRiskColor(ProjectIntelligence::RiskLevel level);
QString taskStatusText(TaskStatus status);
QString taskPriorityText(TaskPriority priority);
QString roleText(Role role);
QString interactionTypeText(InteractionType type);
QString notificationTypeText(NotificationType type);
QString expenseCategoryText(ExpenseCategory category);
std::filesystem::path pathFromQString(const QString& value);
QDate toQDateValue(const Date& date);
bool hasActiveSpecialistAccount(const AgencySystem& agency, int specialistId);
void prepareManagementTable(QTableWidget* table);
QTableWidgetItem* makeCell(const QString& text, int id = -1);

struct DeadlineNotification
{
    NotificationType type{};
    std::string message;
    Date date;
    int taskId{};
    QDate comparisonDate;
};

bool hasNotificationForTask(const AgencySystem& agency, int userId,
                            const DeadlineNotification& notification);
void addNotificationIfMissing(AgencySystem& agency, int userId,
                              const DeadlineNotification& notification, bool& hasNewNotifications);
void notifyManagersAboutDeadline(AgencySystem& agency,
                                 const DeadlineNotification& notification, bool& hasNewNotifications);
void notifyAssignedSpecialist(AgencySystem& agency, int specialistId,
                              const DeadlineNotification& notification, bool& hasNewNotifications);
void notifyAssignedTask(AgencySystem& agency, int specialistId, int taskId);
void notifyTaskStatusChanged(AgencySystem& agency, const Task& task,
                             TaskStatus status, TaskStatus previousStatus);
void notifyManagersAboutReview(AgencySystem& agency, int taskId);

void addCalendarEvent(QTableWidget* table, const QString& type, const QString& event,
                      const QString& name, const QString& responsible, const QString& status);
void appendTaskCalendarEvents(const AgencySystem& agency, QTableWidget* table,
                              const QDate& selectedDate, bool specialistView,
                              const std::optional<int>& specialistId);
void appendProjectCalendarEvents(const AgencySystem& agency, QTableWidget* table,
                                 const QDate& selectedDate);
void appendCampaignCalendarEvents(const AgencySystem& agency, QTableWidget* table,
                                  const QDate& selectedDate);
void populateTaskServiceCombo(const AgencySystem& agency, QComboBox* serviceCombo, int projectId);
void populateTaskAssigneeCombo(const AgencySystem& agency, QComboBox* assigneeCombo);

struct NewTaskDialogResult
{
    Task::CreateData taskData;
    int assigneeId{};
};

std::optional<NewTaskDialogResult> showNewTaskDialog(
    QWidget* parent, AgencySystem& agency, int creatorUserId);
}

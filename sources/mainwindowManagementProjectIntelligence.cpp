#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementController.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"

#include "../headers/serviceEligibility.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"

#include <QComboBox>
#include <QDate>
#include <QLabel>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QWidget>

#include <algorithm>
#include <cstddef>
#include <format>
#include <memory>
#include <optional>
#include <ranges>
#include <string>
#include <utility>

using namespace MainWindowUtils;
using namespace MainWindowManagementHelpers;

void MainWindowManagementController::refreshProjectIntelligence()
{
    if (!intelligence.projectCombo || !intelligence.riskLabel || !intelligence.risksTable ||
        !currentSession.isValid() ||
        !AuthorizationManager::hasPermission(currentSession.getRole(), Permission::ViewAgencyReports))
        return;

    const int selectedProjectId = intelligence.projectCombo->currentData().toInt();
    {
        const QSignalBlocker blocker(intelligence.projectCombo);
        intelligence.projectCombo->clear();
        for (const Project& project : agency.getManagers().projectManager.getProjects())
        {
            intelligence.projectCombo->addItem(fromUtf8(project.getName()), project.getId());
        }
        const int selectedIndex = intelligence.projectCombo->findData(selectedProjectId);
        intelligence.projectCombo->setCurrentIndex(selectedIndex >= 0 ? selectedIndex : 0);
    }

    const int projectId = intelligence.projectCombo->currentData().toInt();
    const bool hasProject = projectId > 0;
    for (QWidget* widget : {static_cast<QWidget*>(intelligence.projectCombo),
                            static_cast<QWidget*>(intelligence.simulateButton),
                            static_cast<QWidget*>(intelligence.deadlineChangeSpinBox),
                            static_cast<QWidget*>(intelligence.budgetReductionSpinBox),
                            static_cast<QWidget*>(intelligence.capacityReductionSpinBox),
                            static_cast<QWidget*>(intelligence.unavailableSpecialistCombo)})
    {
        if (widget)
            widget->setEnabled(hasProject);
    }

    const QSignalBlocker specialistBlocker(intelligence.unavailableSpecialistCombo);
    const int unavailableSpecialistId = intelligence.unavailableSpecialistCombo->currentData().toInt();
    intelligence.unavailableSpecialistCombo->clear();
    intelligence.unavailableSpecialistCombo->addItem(QStringLiteral("Никто не отсутствует"), 0);
    for (const Specialist& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (!specialist.isActive() || !hasActiveSpecialistAccount(agency, specialist.getId()))
            continue;
        intelligence.unavailableSpecialistCombo->addItem(fromUtf8(specialist.getName()), specialist.getId());
    }
    const int unavailableIndex = intelligence.unavailableSpecialistCombo->findData(unavailableSpecialistId);
    intelligence.unavailableSpecialistCombo->setCurrentIndex(unavailableIndex >= 0 ? unavailableIndex : 0);

    const TableRefreshGuard risksTableGuard(intelligence.risksTable);
    const TableRefreshGuard assignmentsTableGuard(intelligence.assignmentsTable);
    intelligence.risksTable->clearSpans();
    intelligence.risksTable->setRowCount(0);
    intelligence.assignmentsTable->setRowCount(0);
    intelligence.applyAssignmentButton->setEnabled(false);
    intelligence.simulationResultLabel->clear();

    if (!hasProject)
    {
        intelligence.riskLabel->setText(QStringLiteral("Нет проектов для анализа."));
        intelligence.overviewLabel->clear();
        intelligence.assignmentsSummaryLabel->setText(QStringLiteral("Для анализа необходим хотя бы один проект."));
        return;
    }

    const Date today = fromQDate(QDate::currentDate());
    const auto analysis = agency.getServices().projectIntelligenceService.analyzeProject(projectId, today);
    const QString riskColor = projectRiskColor(analysis.riskLevel);
    intelligence.riskLabel->setText(QStringLiteral("Индекс риска: %1/100 — %2")
        .arg(analysis.riskScore)
        .arg(QString::fromUtf8(ProjectIntelligence::riskLevelName(analysis.riskLevel))));
    intelligence.riskLabel->setStyleSheet(QStringLiteral(
        "QLabel { background-color: %1; color: #FFFFFF; border: 1px solid #8050A0; "
        "border-radius: 8px; padding: 10px; font-size: 12pt; font-weight: bold; }").arg(riskColor));

    const QString remainingHours = QString::number(analysis.remainingEstimatedMinutes / 60.0, 'f', 1);
    intelligence.overviewLabel->setText(
        QStringLiteral("Готовность по задачам: %1%    Активные: %2    Выполненные: %3    "
                       "Просроченные: %4    Заблокированные: %5    Без исполнителя: %6\n"
                       "До планового завершения: %7 дн.    Осталось работ: %8 ч.    "
                       "Бюджет: %9%    Перегруженные специалисты: %10    Превышение оценок: %11")
            .arg(analysis.completionPercent).arg(analysis.activeTaskCount)
            .arg(analysis.completedTaskCount).arg(analysis.overdueTaskCount)
            .arg(analysis.blockedTaskCount).arg(analysis.unassignedTaskCount)
            .arg(analysis.daysUntilDeadline).arg(remainingHours)
            .arg(QString::number(analysis.budgetPressurePercent, 'f', 1))
            .arg(analysis.overloadedSpecialistCount).arg(analysis.timeOverrunTaskCount));

    for (const auto& factor : analysis.riskFactors)
    {
        const int row = intelligence.risksTable->rowCount();
        intelligence.risksTable->insertRow(row);
        intelligence.risksTable->setItem(row, 0, makeCell(QString::fromUtf8(
            ProjectIntelligence::riskCategoryName(factor.category))));
        intelligence.risksTable->setItem(row, 1, makeCell(QStringLiteral("%1/100").arg(factor.severity)));
        intelligence.risksTable->setItem(row, 2, makeCell(fromUtf8(factor.title)));
        intelligence.risksTable->setItem(row, 3, makeCell(fromUtf8(factor.details)));
        intelligence.risksTable->setItem(row, 4, makeCell(fromUtf8(factor.recommendation)));
    }
    if (analysis.riskFactors.empty())
    {
        intelligence.risksTable->setRowCount(1);
        intelligence.risksTable->setItem(0, 0, makeCell(QStringLiteral("—")));
        intelligence.risksTable->setItem(0, 1, makeCell(QStringLiteral("0/100")));
        intelligence.risksTable->setItem(0, 2, makeCell(QStringLiteral("Существенные риски не обнаружены")));
        intelligence.risksTable->setItem(0, 3, makeCell(QStringLiteral(
            "Текущие показатели не превышают пороговые значения системы.")));
        intelligence.risksTable->setItem(0, 4, makeCell(QStringLiteral(
            "Продолжайте контролировать сроки, бюджет и загрузку команды.")));
    }

    for (const auto& suggestion : analysis.assignmentSuggestions)
    {
        const int row = intelligence.assignmentsTable->rowCount();
        intelligence.assignmentsTable->insertRow(row);
        auto* taskItem = makeCell(fromUtf8(suggestion.taskTitle), suggestion.taskId);
        taskItem->setData(Qt::UserRole, suggestion.taskId);
        intelligence.assignmentsTable->setItem(row, 0, taskItem);
        intelligence.assignmentsTable->setItem(row, 1, makeCell(fromUtf8(suggestion.currentSpecialistName)));
        auto* specialistItem = makeCell(fromUtf8(suggestion.recommendedSpecialistName),
                                        suggestion.recommendedSpecialistId);
        specialistItem->setData(Qt::UserRole, suggestion.recommendedSpecialistId);
        intelligence.assignmentsTable->setItem(row, 2, specialistItem);
        intelligence.assignmentsTable->setItem(row, 3, makeCell(
            QStringLiteral("%1%").arg(QString::number(suggestion.projectedUtilizationPercent, 'f', 1))));
        intelligence.assignmentsTable->setItem(row, 4, makeCell(fromUtf8(suggestion.reason)));
    }
    intelligence.assignmentsSummaryLabel->setText(analysis.assignmentSuggestions.empty()
        ? QStringLiteral("Автоматическое распределение не нашло назначений, которые заметно улучшили бы загрузку. "
                         "Проверьте специализации и доступность исполнителей.")
        : QStringLiteral("Найдено предложений по перераспределению: %1. Предложения не применяются автоматически.")
            .arg(static_cast<qulonglong>(analysis.assignmentSuggestions.size())));
}

void MainWindowManagementController::simulateProjectScenario()
{
    requireCurrentPermission(Permission::ViewAgencyReports);
    const int projectId = intelligence.projectCombo->currentData().toInt();
    if (projectId <= 0)
        return;

    ProjectIntelligence::Scenario scenario;
    scenario.deadlineChangeDays = intelligence.deadlineChangeSpinBox->value();
    scenario.budgetReductionPercent = intelligence.budgetReductionSpinBox->value();
    scenario.capacityReductionPercent = intelligence.capacityReductionSpinBox->value();
    if (const int unavailableSpecialistId = intelligence.unavailableSpecialistCombo->currentData().toInt();
        unavailableSpecialistId > 0)
        scenario.unavailableSpecialistId = unavailableSpecialistId;

    const auto result = agency.getServices().projectIntelligenceService.simulateProject(
        projectId, fromQDate(QDate::currentDate()), scenario);
    const QString changeText = result.riskChange > 0
        ? QStringLiteral("+%1").arg(result.riskChange)
        : QString::number(result.riskChange);
    QString text = QStringLiteral(
        "Базовый риск: %1/100 (%2).\nРиск в выбранном сценарии: %3/100 (%4).\n"
        "Изменение: %5 пунктов.\n\n")
        .arg(result.baselineRiskScore)
        .arg(QString::fromUtf8(ProjectIntelligence::riskLevelName(result.baselineRiskLevel)))
        .arg(result.simulatedRiskScore)
        .arg(QString::fromUtf8(ProjectIntelligence::riskLevelName(result.simulatedRiskLevel)))
        .arg(changeText);

    if (result.simulatedAnalysis.riskFactors.empty())
        text += QStringLiteral("Сценарий не выявил существенных рисков.");
    else
    {
        text += QStringLiteral("Наиболее значимые факторы:\n");
        const std::size_t visibleFactors = std::min<std::size_t>(3, result.simulatedAnalysis.riskFactors.size());
        for (std::size_t index = 0; index < visibleFactors; ++index)
        {
            const auto& factor = result.simulatedAnalysis.riskFactors[index];
            text += QStringLiteral("• %1 — %2\n")
                .arg(fromUtf8(factor.title), fromUtf8(factor.recommendation));
        }
    }

    const QString resultColor = projectRiskColor(result.simulatedRiskLevel);
    intelligence.simulationResultLabel->setText(text);
    intelligence.simulationResultLabel->setStyleSheet(QStringLiteral(
        "QLabel { background-color: #41467e; color: #FFFFFF; border: 2px solid %1; "
        "border-radius: 8px; padding: 10px; }").arg(resultColor));
}

void MainWindowManagementController::applySelectedAssignmentSuggestion()
{
    requireCurrentPermission(Permission::ManageTasks);
    const int row = intelligence.assignmentsTable->currentRow();
    if (row < 0)
        return;

    const QTableWidgetItem* taskItem = intelligence.assignmentsTable->item(row, 0);
    const QTableWidgetItem* specialistItem = intelligence.assignmentsTable->item(row, 2);
    if (taskItem == nullptr || specialistItem == nullptr)
        throw ValidationException("The selected assignment recommendation is incomplete");

    const int taskId = taskItem->data(Qt::UserRole).toInt();
    const int specialistId = specialistItem->data(Qt::UserRole).toInt();
    const Task* task = agency.getManagers().taskManager.findTaskById(taskId);
    const Specialist* specialist = agency.getManagers().specialistManager.findSpecialistById(specialistId);
    if (task == nullptr || specialist == nullptr)
        throw EntityNotFoundException("The task or recommended specialist no longer exists");

    const int projectId = intelligence.projectCombo->currentData().toInt();
    if (task->getProjectId() != projectId)
        throw ValidationException("The selected task no longer belongs to the analyzed project");

    const auto currentAnalysis = agency.getServices().projectIntelligenceService.analyzeProject(
        projectId, fromQDate(QDate::currentDate()));
    if (const auto currentSuggestion = std::ranges::find_if(currentAnalysis.assignmentSuggestions,
        [taskId, specialistId](const ProjectIntelligence::AssignmentSuggestion& suggestion)
        {
            return suggestion.taskId == taskId && suggestion.recommendedSpecialistId == specialistId;
        });
        currentSuggestion == currentAnalysis.assignmentSuggestions.end() ||
        task->getAssignedSpecialistId() != currentSuggestion->currentSpecialistId)
        throw ValidationException("The recommendation is no longer current. Refresh the project analysis and try again");

    if (const QString confirmation = QStringLiteral(
        "Назначить задачу «%1» специалисту «%2»?\n\n"
        "При переназначении статус задачи будет установлен в «Назначена» согласно правилам Task::assignSpecialist.")
        .arg(fromUtf8(task->getTitle()), fromUtf8(specialist->getName()));
        QMessageBox::question(&window, QStringLiteral("Подтверждение назначения"), confirmation,
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (actor == nullptr)
        throw AuthorizationException("Current user account was not found");

    const int previousSpecialistId = task->getAssignedSpecialistId().value_or(0);
    agency.getManagers().taskManager.assignSpecialist(taskId, specialistId, *actor);
    notifyAssignedTask(agency, specialistId, taskId);
    agency.recordAudit(currentSession.getUserId(), "REASSIGN", "TASK", taskId,
        std::format("Task reassigned from specialist ID {} to specialist ID {} by project intelligence recommendation",
                    previousSpecialistId, specialistId));
    window.persistData();
    refreshTasks();
    refreshCalendar();
    refreshNotifications();
    refreshReports();
    refreshProjectIntelligence();
    QMessageBox::information(&window, QStringLiteral("Назначение обновлено"),
                             QStringLiteral("Исполнитель задачи успешно изменён."));
}

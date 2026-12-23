#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/projectDialogHelpers.h"
#include "../exceptions/entityNotFoundException.h"
#include "ui_mainwindow.h"
#include "ui_addProjectDialog.h"

#include <QAbstractItemView>
#include <QDateEdit>
#include <QDialog>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>

#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace MainWindowUtils;
using namespace ProjectDialogHelpers;

namespace
{
struct ProjectFormData
{
    int campaignId{};
    std::string name;
    std::string description;
    Date startDate;
    Date plannedEndDate;
    ProjectStatus status{ProjectStatus::Planned};
};

// Заполняет проект диалог в соответствии с текущими данными и действиями пользователя.
void populateProjectDialog(Ui::AddProjectDialog& form,
                           QDialog& dialog,
                           const Collection<AdvertisingCampaign>& campaigns,
                           bool editing,
                           const Project* existing)
{
    const QString title = editing ? QStringLiteral("Редактирование проекта") : QStringLiteral("Новый проект");
    form.dialogTitleLabel->setText(title);
    dialog.setWindowTitle(title);
    form.addButton->setText(editing ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));

    form.campaignComboBox->clear();
    form.campaignComboBox->addItem(QStringLiteral("Выберите рекламную кампанию"), -1);
    for (const auto& campaign : campaigns)
        form.campaignComboBox->addItem(fromUtf8(campaign.getName()), campaign.getId());

    form.projectStatusComboBox->clear();
    form.projectStatusComboBox->addItem(QStringLiteral("Запланирован"), std::to_underlying(ProjectStatus::Planned));
    if (editing)
    {
        form.projectStatusComboBox->addItem(QStringLiteral("В процессе"), std::to_underlying(ProjectStatus::InProgress));
        form.projectStatusComboBox->addItem(QStringLiteral("Завершён"), std::to_underlying(ProjectStatus::Completed));
    }
    form.projectStatusComboBox->addItem(QStringLiteral("Приостановлен"), std::to_underlying(ProjectStatus::Suspended));

    if (!existing)
    {
        form.startDateEdit->setDate(QDate::currentDate());
        form.plannedEndDateEdit->setDate(QDate::currentDate().addDays(14));
        form.projectStatusComboBox->setCurrentIndex(form.projectStatusComboBox->findData(std::to_underlying(ProjectStatus::Planned)));
        return;
    }

    form.projectNameEdit->setText(fromUtf8(existing->getName()));
    form.projectDescriptionEdit->setPlainText(fromUtf8(existing->getDescription()));
    form.campaignComboBox->setCurrentIndex(form.campaignComboBox->findData(existing->getCampaignId()));
    form.campaignComboBox->setEnabled(false);
    form.startDateEdit->setDate(toQDate(existing->getStartDate()));
    form.plannedEndDateEdit->setDate(toQDate(existing->getPlannedEndDate()));
    form.projectStatusComboBox->setCurrentIndex(form.projectStatusComboBox->findData(std::to_underlying(existing->getStatus())));
}

// Включает или отключает действия с услугами в зависимости от состояния формы и прав пользователя.
void updateServiceActionAvailability(Ui::AddProjectDialog& form)
{
    const bool hasSelection = form.projectServicesTable->currentRow() >= 0;
    form.editServiceButton->setEnabled(hasSelection);
    form.removeServiceButton->setEnabled(hasSelection);
}

// Настраивает обработчики изменения дат проекта и немедленную проверку их корректности.
void connectProjectDateAndValidation(QDialog& dialog, Ui::AddProjectDialog& form)
{
    QObject::connect(form.startDateEdit, &QDateEdit::dateChanged, &dialog,
                     [&plannedEndDate = *form.plannedEndDateEdit](const QDate& startDate)
    {
        if (plannedEndDate.date() < startDate)
            plannedEndDate.setDate(startDate);
        plannedEndDate.setMinimumDate(startDate);
    });

    QObject::connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(form.addButton, &QPushButton::clicked, &dialog, [&dialog, &form]
    {
        if (form.projectNameEdit->text().trimmed().isEmpty() || form.campaignComboBox->currentData().toInt() <= 0)
        {
            QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"),
                                 QStringLiteral("Введите название проекта и выберите рекламную кампанию."));
            form.projectNameEdit->setFocus();
            return;
        }
        if (form.plannedEndDateEdit->date() < form.startDateEdit->date())
        {
            QMessageBox::warning(&dialog, QStringLiteral("Проверка дат"),
                                 QStringLiteral("Планируемое завершение не может быть раньше даты начала."));
            return;
        }
        dialog.accept();
    });
}

// Считывает введённые пользователем значения проекта и формирует структуру данных формы.
ProjectFormData readProjectForm(const Ui::AddProjectDialog& form)
{
    return ProjectFormData{
        form.campaignComboBox->currentData().toInt(),
        toStdString(form.projectNameEdit->text()),
        form.projectDescriptionEdit->toPlainText().toStdString(),
        toDate(form.startDateEdit->date()),
        toDate(form.plannedEndDateEdit->date()),
        static_cast<ProjectStatus>(form.projectStatusComboBox->currentData().toInt())
    };
}

// Создаёт проект на основе проверенных данных формы и переданного набора услуг.
int createProject(AgencySystem& agency, const ProjectFormData& data, ServiceList services)
{
    Project project(data.campaignId, data.name, data.description, data.startDate,
                    data.plannedEndDate, data.status, std::move(services));
    return agency.getManagers().projectManager.addProject(std::move(project));
}

// Заменяет данные существующего проекта с сохранением необходимых связей.
bool replaceProject(QWidget* parent,
                    AgencySystem& agency,
                    int projectId,
                    const ProjectFormData& data,
                    ServiceList services,
                    const std::optional<Date>& previousActualEndDate)
{
    auto& manager = agency.getManagers().projectManager;
    const Project* current = manager.findProjectById(projectId);
    if (!current)
        throw EntityNotFoundException("Project not found");

    std::optional<Date> actualEndDate;
    if (data.status == ProjectStatus::Completed)
    {
        actualEndDate = askForActualEndDate(parent, previousActualEndDate, data.startDate);
        if (!actualEndDate)
            return false;
    }

    Project::RestoreData replacementData{
        projectId,
        current->getCampaignId(),
        data.name,
        data.description,
        data.startDate,
        data.plannedEndDate,
        actualEndDate,
        data.status,
        std::move(services)
    };
    manager.replaceProject(Project::restore(std::move(replacementData)));
    return true;
}

// Проверяет данные формы проекта и передаёт их менеджеру для создания или обновления проекта.
std::optional<int> applyProjectForm(QWidget* parent,
                                   AgencySystem& agency,
                                   bool editing,
                                   int projectId,
                                   const ProjectFormData& data,
                                   ServiceList services,
                                   const std::optional<Date>& previousActualEndDate)
{
    if (editing)
    {
        if (!replaceProject(parent, agency, projectId, data, std::move(services), previousActualEndDate))
            return std::nullopt;
        return projectId;
    }
    return createProject(agency, data, std::move(services));
}

// Показывает пользователю список замечаний проверки готовности проекта.
void showReadinessWarnings(QWidget* parent,
                           bool editing,
                           bool saved,
                           const std::vector<std::string>& issues)
{
    if (issues.empty())
        return;

    QString details;
    for (const auto& issue : issues)
        details += QStringLiteral("• %1\n").arg(QString::fromStdString(issue));

    const QString title = editing ? QStringLiteral("Проект изменён, есть замечания")
                                  : QStringLiteral("Проект создан, есть замечания");
    QString state;
    if (saved)
        state = QStringLiteral("сохранён");
    else if (editing)
        state = QStringLiteral("изменён в памяти, но не сохранён на диск");
    else
        state = QStringLiteral("создан в памяти, но не сохранён на диск");
    QMessageBox::information(parent, title,
                             QStringLiteral("Проект %1, но пока не готов:\n\n%2").arg(state, details));
}
} // анонимное пространство имён

// Открывает форму проекта и выполняет создание нового проекта либо редактирование выбранного.
void MainWindow::addOrEditProject(bool edit)
{
    requireCurrentPermission(Permission::ManageProjects);
    const int id = edit ? selectedId(ui->projectsTable) : -1;
    const Project* existing = edit ? agency.getManagers().projectManager.findProjectById(id) : nullptr;
    if (edit && !existing)
    {
        QMessageBox::information(this, QStringLiteral("Проекты"), QStringLiteral("Сначала выберите проект в таблице."));
        return;
    }

    const auto& campaigns = agency.getManagers().campaignManager.getCampaigns();
    if (campaigns.empty())
    {
        QMessageBox::information(this, QStringLiteral("Проекты"), QStringLiteral("Сначала создайте рекламную кампанию."));
        return;
    }

    ServiceList workingServices;
    std::optional<Date> oldActualDate;
    if (existing)
    {
        oldActualDate = existing->getActualEndDate();
        for (const auto& service : existing->getServices())
            workingServices.push_back(cloneService(*service));
    }

    QDialog dialog(this);
    Ui::AddProjectDialog form;
    form.setupUi(&dialog);
    populateProjectDialog(form, dialog, campaigns, edit, existing);

    prepareDataTable(form.projectServicesTable);

    const auto refreshServiceTable = [this, &form, &workingServices]
    {
        refreshProjectServiceTable(form.projectServicesTable, form.totalCostValueLabel, workingServices);
        updateServiceActionAvailability(form);
    };
    QObject::connect(form.projectServicesTable, &QTableWidget::itemSelectionChanged, &dialog,
                     [&form] { updateServiceActionAvailability(form); });
    connectProjectServiceActions(&dialog, form, workingServices, refreshServiceTable);
    connectProjectDateAndValidation(dialog, form);

    refreshServiceTable();
    if (dialog.exec() != QDialog::Accepted)
        return;

    const bool completed = runSafely(QStringLiteral("Сохранение проекта"), [this, edit, id, &form, &workingServices, &oldActualDate]
    {
        const ProjectFormData data = readProjectForm(form);
        const auto projectId = applyProjectForm(this, agency, edit, id, data,
                                                std::move(workingServices), oldActualDate);
        if (!projectId.has_value())
            return;

        const auto* savedProject = agency.getManagers().projectManager.findProjectById(*projectId);
        const std::string details = savedProject ? std::string(savedProject->getName()) : std::string{};
        agency.recordAudit(currentSession.getUserId(), edit ? "UPDATE" : "CREATE", "PROJECT", *projectId, details);
        const auto issues = agency.getManagers().projectManager.checkProjectReadiness(*projectId);
        const bool saved = saveData();
        refreshAll();
        showReadinessWarnings(this, edit, saved, issues);
    });

    if (!completed)
        runSafely(QStringLiteral("Обновление интерфейса после ошибки проекта"), [this] { refreshAll(); });
}

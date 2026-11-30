#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/projectDialogHelpers.h"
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
#include <QStringList>
#include <algorithm>
#include <memory>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>

using namespace MainWindowUtils;
using namespace ProjectDialogHelpers;
void MainWindow::addOrEditProject(bool edit)
{
    const int id = edit ? selectedId(ui->projectsTable) : -1;
    const Project* existing = edit ? agency.getProjectManager().findProjectById(id) : nullptr;
    if (edit && !existing)
    {
        QMessageBox::information(this, QStringLiteral("Проекты"), QStringLiteral("Сначала выберите проект в таблице."));
        return;
    }
    if (agency.getCampaignManager().getCampaigns().empty())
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
        {
            auto copy = cloneService(*service);
            if (copy)
                workingServices.push_back(std::move(copy));
        }
    }

    QDialog dialog(this);
    Ui::AddProjectDialog form;
    form.setupUi(&dialog);
    form.dialogTitleLabel->setText(edit ? QStringLiteral("Редактирование проекта") : QStringLiteral("Новый проект"));
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование проекта") : QStringLiteral("Новый проект"));
    form.addButton->setText(edit ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));

    form.campaignComboBox->clear();
    form.campaignComboBox->addItem(QStringLiteral("Выберите рекламную кампанию"), -1);
    for (const auto& campaign : agency.getCampaignManager().getCampaigns())
        form.campaignComboBox->addItem(fromUtf8(campaign.getName()), campaign.getId());

    form.projectStatusComboBox->clear();
    form.projectStatusComboBox->addItem(QStringLiteral("Запланирован"), static_cast<int>(ProjectStatus::Planned));
    form.projectStatusComboBox->addItem(QStringLiteral("В процессе"), static_cast<int>(ProjectStatus::InProgress));
    if (edit)
        form.projectStatusComboBox->addItem(QStringLiteral("Завершён"), static_cast<int>(ProjectStatus::Completed));
    form.projectStatusComboBox->addItem(QStringLiteral("Приостановлен"), static_cast<int>(ProjectStatus::Suspended));

    if (existing)
    {
        form.projectNameEdit->setText(fromUtf8(existing->getName()));
        form.projectDescriptionEdit->setPlainText(fromUtf8(existing->getDescription()));
        form.campaignComboBox->setCurrentIndex(form.campaignComboBox->findData(existing->getCampaignId()));
        form.campaignComboBox->setEnabled(false); // У ProjectManager нет операции переноса проекта в другую кампанию.
        form.startDateEdit->setDate(toQDate(existing->getStartDate()));
        form.plannedEndDateEdit->setDate(toQDate(existing->getPlannedEndDate()));
        form.projectStatusComboBox->setCurrentIndex(form.projectStatusComboBox->findData(static_cast<int>(existing->getStatus())));
    }
    else
    {
        form.startDateEdit->setDate(QDate::currentDate());
        form.plannedEndDateEdit->setDate(QDate::currentDate().addDays(14));
        form.projectStatusComboBox->setCurrentIndex(form.projectStatusComboBox->findData(static_cast<int>(ProjectStatus::Planned)));
    }

    auto refreshServiceTable = [&]()
    {
        auto* table = form.projectServicesTable;
        table->setRowCount(0);
        double total = 0.0;
        for (const auto& service : workingServices)
        {
            if (!service)
                continue;
            const int row = table->rowCount();
            table->insertRow(row);
            QStringList assigned;
            for (int specialistId : service->getSpecialistIds())
            {
                const auto* specialist = agency.getSpecialistManager().findSpecialistById(specialistId);
                if (specialist)
                    assigned.push_back(fromUtf8(specialist->getName()));
            }
            setCell(table, row, 0, serviceTypeText(*service), service->getId());
            setCell(table, row, 1, fromUtf8(service->getName()));
            setCell(table, row, 2, assigned.isEmpty() ? QStringLiteral("Не назначены") : assigned.join(QStringLiteral(", ")));
            setCell(table, row, 3, money(service->calculateCost()));
            total += service->calculateCost();
        }
        form.totalCostValueLabel->setText(money(total));
        const bool hasSelection = table->currentRow() >= 0;
        form.editServiceButton->setEnabled(hasSelection);
        form.removeServiceButton->setEnabled(hasSelection);
    };
    form.projectServicesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    form.projectServicesTable->setSelectionMode(QAbstractItemView::SingleSelection);
    form.projectServicesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    connect(form.projectServicesTable, &QTableWidget::itemSelectionChanged, &dialog, [this, &form]()
    {
        runSafely(QStringLiteral("Обновление выбора услуг проекта"), [&]()
        {
            const bool hasSelection = form.projectServicesTable->currentRow() >= 0;
            form.editServiceButton->setEnabled(hasSelection);
            form.removeServiceButton->setEnabled(hasSelection);
        });
    });

    connect(form.addServiceButton, &QPushButton::clicked, &dialog, [&]()
    {
        try
        {
            ServicePtr service = showServiceDialog(&dialog, agency.getSpecialistManager().getSpecialists());
            if (service)
            {
                workingServices.push_back(std::move(service));
                refreshServiceTable();
            }
        }
        catch (const std::exception& error)
        {
            reportException(&dialog, QStringLiteral("Услуги проекта"), error);
        }
    catch (...)
    {
        reportUnknownException(&dialog, QStringLiteral("Услуги проекта"));
    }
    });
    connect(form.editServiceButton, &QPushButton::clicked, &dialog, [&]()
    {
        const int row = form.projectServicesTable->currentRow();
        if (row < 0 || row >= form.projectServicesTable->rowCount())
            return;
        const int serviceId = form.projectServicesTable->item(row, 0)->data(Qt::UserRole).toInt();
        auto it = std::ranges::find_if(workingServices, [serviceId](const ServicePtr& service) { return service && service->getId() == serviceId; });
        if (it == workingServices.end())
            return;
        try
        {
            ServicePtr replacement = showServiceDialog(&dialog, agency.getSpecialistManager().getSpecialists(), it->get());
            if (replacement)
            {
                *it = std::move(replacement);
                refreshServiceTable();
            }
        }
        catch (const std::exception& error)
        {
            reportException(&dialog, QStringLiteral("Редактирование услуги"), error);
        }
    catch (...)
    {
        reportUnknownException(&dialog, QStringLiteral("Редактирование услуги"));
    }
    });
    connect(form.removeServiceButton, &QPushButton::clicked, &dialog, [this, &dialog, &form, &workingServices, &refreshServiceTable]()
    {
        runSafely(QStringLiteral("Удаление услуги из проекта"), [&]()
        {
            const int row = form.projectServicesTable->currentRow();
            if (row < 0)
                return;
            const int serviceId = form.projectServicesTable->item(row, 0)->data(Qt::UserRole).toInt();
            const auto answer = QMessageBox::question(&dialog, QStringLiteral("Удаление услуги"),
                                                      QStringLiteral("Удалить выбранную услугу из проекта?"),
                                                      QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (answer != QMessageBox::Yes)
                return;
            std::erase_if(workingServices, [serviceId](const ServicePtr& service) { return service && service->getId() == serviceId; });
            refreshServiceTable();
        });
    });

    connect(form.startDateEdit, &QDateEdit::dateChanged, &dialog, [this, end = form.plannedEndDateEdit](const QDate& date)
    {
        runSafely(QStringLiteral("Проверка дат проекта"), [end, date]
        {
            if (end->date() < date)
                end->setDate(date);
            end->setMinimumDate(date);
        });
    });

    connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(form.addButton, &QPushButton::clicked, &dialog, [this, &dialog, &form]()
    {
        runSafely(QStringLiteral("Проверка данных проекта"), [&]()
        {
            if (form.projectNameEdit->text().trimmed().isEmpty() || form.campaignComboBox->currentData().toInt() <= 0)
            {
                QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"), QStringLiteral("Введите название проекта и выберите рекламную кампанию."));
                return;
            }
            if (form.plannedEndDateEdit->date() < form.startDateEdit->date())
            {
                QMessageBox::warning(&dialog, QStringLiteral("Проверка дат"), QStringLiteral("Планируемое завершение не может быть раньше даты начала."));
                return;
            }
            dialog.accept();
        });
    });

    refreshServiceTable();
    if (dialog.exec() != QDialog::Accepted)
        return;

    try
    {
        const auto name = toStdString(form.projectNameEdit->text());
        const auto description = form.projectDescriptionEdit->toPlainText().toStdString();
        const Date startDate = toDate(form.startDateEdit->date());
        const Date plannedEndDate = toDate(form.plannedEndDateEdit->date());
        const auto status = static_cast<ProjectStatus>(form.projectStatusComboBox->currentData().toInt());

        if (!edit)
        {
            ServiceList services;
            services.reserve(workingServices.size());
            for (auto& service : workingServices)
                services.push_back(std::move(service));
            Project project(form.campaignComboBox->currentData().toInt(), name, description,
                            startDate, plannedEndDate, status, std::move(services));
            const int newProjectId = agency.getProjectManager().addProject(std::move(project));
            const auto issues = agency.getProjectManager().checkProjectReadiness(newProjectId);
            const bool saved = saveData();
            runSafely(QStringLiteral("Обновление интерфейса после создания проекта"), [this] { refreshAll(); });
            if (!issues.empty())
            {
                QString details;
                for (const auto& issue : issues)
                    details += QStringLiteral("• %1\n").arg(QString::fromStdString(issue));
                QMessageBox::information(this, QStringLiteral("Проект создан, есть замечания"),
                                         QStringLiteral("Проект %1, но пока не готов:\n\n%2")
                                             .arg(saved ? QStringLiteral("сохранён") : QStringLiteral("создан в памяти, но не сохранён на диск"), details));
            }
        }
        else
        {
            auto& manager = agency.getProjectManager();
            const Project* current = manager.findProjectById(id);
            if (!current)
                throw std::runtime_error("Project not found");

            std::optional<Date> actualDate;
            if (status == ProjectStatus::Completed)
            {
                actualDate = askForActualEndDate(this, oldActualDate, startDate);
                if (!actualDate)
                    return; // Отмена даты не должна менять сам проект.
            }

            // Build a fully validated replacement before touching the stored
            // project. A failure leaves the original project and all its services intact.
            Project::RestoreData replacementData{
                id,
                current->getCampaignId(),
                name,
                description,
                startDate,
                plannedEndDate,
                status == ProjectStatus::Completed ? actualDate : std::optional<Date>{},
                status,
                std::move(workingServices)
            };
            manager.replaceProject(Project::restore(std::move(replacementData)));

            const auto issues = manager.checkProjectReadiness(id);
            const bool saved = saveData();
            runSafely(QStringLiteral("Обновление интерфейса после редактирования проекта"), [this] { refreshAll(); });
            if (!issues.empty())
            {
                QString details;
                for (const auto& issue : issues)
                    details += QStringLiteral("• %1\n").arg(QString::fromStdString(issue));
                QMessageBox::information(this, QStringLiteral("Проект изменён, есть замечания"),
                                         QStringLiteral("Проект %1, но пока не готов:\n\n%2")
                                             .arg(saved ? QStringLiteral("сохранён") : QStringLiteral("изменён в памяти, но не сохранён на диск"), details));
            }
        }
    }
    catch (const std::exception& error)
    {
        reportException(this, QStringLiteral("Проекты"), error);
        runSafely(QStringLiteral("Обновление интерфейса после ошибки проекта"), [this] { refreshAll(); });
    }
    catch (...)
    {
        reportUnknownException(this, QStringLiteral("Проекты"));
        runSafely(QStringLiteral("Обновление интерфейса после неизвестной ошибки проекта"), [this] { refreshAll(); });
    }
}


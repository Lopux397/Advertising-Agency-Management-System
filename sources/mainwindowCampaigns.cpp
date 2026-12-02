#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/projectReadinessChecker.h"
#include "ui_mainwindow.h"
#include "ui_addCampaignDialog.h"
#include "ui_addCampaignExpenseDialog.h"
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <utility>

using namespace MainWindowUtils;

namespace
{
void populateCampaignDialog(Ui::AddCampaignDialog& form,
                            QDialog& dialog,
                            const Collection<Client>& clients,
                            bool editing,
                            const AdvertisingCampaign* existing)
{
    const QString title = editing ? QStringLiteral("Редактирование кампании")
                                  : QStringLiteral("Новая рекламная кампания");
    form.dialogTitleLabel->setText(title);
    dialog.setWindowTitle(title);
    form.addButton->setText(editing ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));

    form.clientComboBox->clear();
    form.clientComboBox->addItem(QStringLiteral("Выберите клиента"), -1);
    for (const auto& client : clients)
        form.clientComboBox->addItem(fromUtf8(client.getName()), client.getId());

    if (!existing)
    {
        form.startDateEdit->setDate(QDate::currentDate());
        form.endDateEdit->setDate(QDate::currentDate().addDays(30));
        form.campaignStatusComboBox->setCurrentIndex(std::to_underlying(CampaignStatus::Planned));
        return;
    }

    form.campaignNameEdit->setText(fromUtf8(existing->getName()));
    form.campaignDescriptionEdit->setPlainText(fromUtf8(existing->getDescription()));
    form.startDateEdit->setDate(toQDate(existing->getStartDate()));
    form.endDateEdit->setDate(toQDate(existing->getEndDate()));
    form.campaignBudgetSpinBox->setValue(existing->getBudget().getAllocatedAmount());
    form.clientComboBox->setCurrentIndex(form.clientComboBox->findData(existing->getClientId()));
    form.campaignStatusComboBox->setCurrentIndex(std::to_underlying(existing->getStatus()));
}

bool validateCampaignForm(QWidget* parent, const Ui::AddCampaignDialog& form)
{
    if (form.campaignNameEdit->text().trimmed().isEmpty() || form.clientComboBox->currentData().toInt() <= 0)
    {
        QMessageBox::warning(parent, QStringLiteral("Проверка данных"),
                             QStringLiteral("Введите название кампании и выберите клиента."));
        return false;
    }
    if (form.endDateEdit->date() < form.startDateEdit->date())
    {
        QMessageBox::warning(parent, QStringLiteral("Проверка дат"),
                             QStringLiteral("Дата завершения не может быть раньше даты начала."));
        return false;
    }
    return true;
}

void connectCampaignDialog(QDialog& dialog, Ui::AddCampaignDialog& form)
{
    QObject::connect(form.startDateEdit, &QDateEdit::dateChanged, &dialog,
                     [&endDate = *form.endDateEdit](const QDate& startDate)
    {
        if (endDate.date() < startDate)
            endDate.setDate(startDate);
        endDate.setMinimumDate(startDate);
    });
    QObject::connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(form.addButton, &QPushButton::clicked, &dialog, [&dialog, &form]
    {
        if (validateCampaignForm(&dialog, form))
            dialog.accept();
    });
}

int applyCampaignForm(AgencySystem& agency,
                      bool editing,
                      int campaignId,
                      const Ui::AddCampaignDialog& form)
{
    const int clientId = form.clientComboBox->currentData().toInt();
    const auto name = toStdString(form.campaignNameEdit->text());
    const auto description = form.campaignDescriptionEdit->toPlainText().toStdString();
    const Date startDate = toDate(form.startDateEdit->date());
    const Date endDate = toDate(form.endDateEdit->date());
    const auto status = static_cast<CampaignStatus>(form.campaignStatusComboBox->currentIndex());
    const double allocated = form.campaignBudgetSpinBox->value();

    if (editing)
    {
        agency.getCampaignManager().updateCampaignDetails(campaignId, CampaignUpdateData{
            clientId, name, description, startDate, endDate, status, allocated
        });
        return campaignId;
    }

    Budget budget(allocated, 0.0);
    return agency.getCampaignManager().addCampaign(clientId, budget, name, description,
                                                   startDate, endDate, status);
}

bool campaignCostsExceedBudget(const AgencySystem& agency, int campaignId)
{
    const auto* campaign = agency.getCampaignManager().findCampaignById(campaignId);
    if (!campaign)
        return false;

    return ProjectReadinessUtils::recordedExpensesExceedBudget(campaign->getBudget()) ||
           ProjectReadinessUtils::projectCostsExceedBudget(agency.getProjectManager().getProjects(),
                                                           campaignId, campaign->getBudget());
}

void warnAboutCampaignBudget(QWidget* parent, const AgencySystem& agency, int campaignId)
{
    if (campaignCostsExceedBudget(agency, campaignId))
    {
        QMessageBox::warning(parent, QStringLiteral("Превышен бюджет"),
                             QStringLiteral("Фактические расходы или суммарная стоимость проектов превышают выделенный бюджет кампании. Показатели проверяются отдельно."));
    }
}
} // анонимное пространство имён

void MainWindow::refreshCampaigns(const QString& filter)
{
    auto* table = ui->campaignsTable;
    TableRefreshGuard tableUpdate(table);
    table->setRowCount(0);
    const QString needle = filter.trimmed();
    for (const auto& campaign : agency.getCampaignManager().getCampaigns())
    {
        const auto* client = agency.getClientManager().findClientById(campaign.getClientId());
        const QString name = fromUtf8(campaign.getName());
        const QString description = fromUtf8(campaign.getDescription());
        const QString clientName = client ? fromUtf8(client->getName()) : QStringLiteral("—");
        if (!needle.isEmpty() && !name.contains(needle, Qt::CaseInsensitive) && !description.contains(needle, Qt::CaseInsensitive) &&
            !clientName.contains(needle, Qt::CaseInsensitive))
            continue;

        const int row = table->rowCount();
        table->insertRow(row);
        setCell(table, row, 0, QString::number(campaign.getId()), campaign.getId(), campaign.getId());
        setCell(table, row, 1, name);
        setCell(table, row, 2, clientName);
        setCell(table, row, 3, toQDate(campaign.getStartDate()).toString(QStringLiteral("dd.MM.yyyy")), -1, toQDate(campaign.getStartDate()));
        setCell(table, row, 4, toQDate(campaign.getEndDate()).toString(QStringLiteral("dd.MM.yyyy")), -1, toQDate(campaign.getEndDate()));
        setCell(table, row, 5, campaignStatusText(campaign.getStatus()));
        setCell(table, row, 6, money(campaign.getBudget().getAllocatedAmount()), -1, campaign.getBudget().getAllocatedAmount());
    }
}


void MainWindow::addOrEditCampaign(bool edit)
{
    const int id = edit ? selectedId(ui->campaignsTable) : -1;
    const AdvertisingCampaign* existing = edit ? agency.getCampaignManager().findCampaignById(id) : nullptr;
    if (edit && !existing)
    {
        QMessageBox::information(this, QStringLiteral("Кампании"), QStringLiteral("Сначала выберите кампанию в таблице."));
        return;
    }
    const auto& clients = agency.getClientManager().getClients();
    if (clients.empty())
    {
        QMessageBox::information(this, QStringLiteral("Кампании"), QStringLiteral("Сначала добавьте хотя бы одного клиента."));
        return;
    }

    QDialog dialog(this);
    Ui::AddCampaignDialog form;
    form.setupUi(&dialog);
    populateCampaignDialog(form, dialog, clients, edit, existing);
    connectCampaignDialog(dialog, form);

    if (dialog.exec() != QDialog::Accepted)
        return;

    runSafely(QStringLiteral("Рекламные кампании"), [this, edit, id, &form]
    {
        const int savedCampaignId = applyCampaignForm(agency, edit, id, form);
        saveData();
        refreshAll();
        warnAboutCampaignBudget(this, agency, savedCampaignId);
    });
}

void MainWindow::addCampaignExpense()
{
    const int id = selectedId(ui->campaignsTable);
    const AdvertisingCampaign* campaign = agency.getCampaignManager().findCampaignById(id);
    if (!campaign)
    {
        QMessageBox::information(this, QStringLiteral("Расход кампании"), QStringLiteral("Сначала выберите кампанию в таблице."));
        return;
    }

    QDialog dialog(this);
    Ui::AddCampaignExpenseDialog form;
    form.setupUi(&dialog);
    form.campaignNameValueLabel->setText(fromUtf8(campaign->getName()));
    form.allocatedAmountValueLabel->setText(money(campaign->getBudget().getAllocatedAmount()));
    form.spentAmountValueLabel->setText(money(campaign->getBudget().getSpentAmount()));
    form.remainingAmountValueLabel->setText(money(campaign->getBudget().getRemainingAmount()));
    form.expenseAmountSpinBox->setMinimum(0.01);
    form.expenseAmountSpinBox->setValue(0.01);

    connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(form.addExpenseButton, &QPushButton::clicked, &dialog, [this, &dialog, &form]()
    {
        runSafely(QStringLiteral("Проверка суммы расхода"), [&]()
        {
            if (form.expenseAmountSpinBox->value() <= 0.0)
            {
                QMessageBox::warning(&dialog, QStringLiteral("Проверка суммы"), QStringLiteral("Сумма расхода должна быть положительной."));
                return;
            }
            dialog.accept();
        });
    });

    if (dialog.exec() != QDialog::Accepted)
        return;

    runSafely(QStringLiteral("Добавление расхода"), [this, id, &form]
    {
        agency.getCampaignManager().addCampaignExpense(id, form.expenseAmountSpinBox->value());
        const auto* updated = agency.getCampaignManager().findCampaignById(id);
        if (updated && (ProjectReadinessUtils::recordedExpensesExceedBudget(updated->getBudget()) ||
                        ProjectReadinessUtils::projectCostsExceedBudget(agency.getProjectManager().getProjects(), id, updated->getBudget())))
            QMessageBox::warning(this, QStringLiteral("Превышен бюджет"),
                                 QStringLiteral("Расход записан, но фактические расходы или суммарная стоимость проектов превышают выделенный бюджет кампании. Показатели проверяются отдельно."));
        saveData();
        refreshAll();
    });
}


void MainWindow::removeSelectedCampaign()
{
    const int id = selectedId(ui->campaignsTable);
    if (id < 0) return;
    if (QMessageBox::question(this, QStringLiteral("Удаление кампании"), QStringLiteral("Удалить выбранную кампанию? Если с ней связаны проекты, удаление будет запрещено."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    runSafely(QStringLiteral("Удаление кампании"), [this, id]
    {
        agency.getCampaignManager().removeCampaign(id);
        saveData();
        refreshAll();
    });
}


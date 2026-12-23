#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "../headers/projectReadinessChecker.h"
#include "../exceptions/authorizationException.h"
#include "ui_mainwindow.h"
#include "ui_addCampaignDialog.h"
#include "ui_addCampaignExpenseDialog.h"
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <utility>
#include <format>
#include <stdexcept>
#include <memory>

using namespace MainWindowUtils;

namespace
{
// Заполняет кампания диалог в соответствии с текущими данными и действиями пользователя.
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

// Проверяет корректность суммы, даты и остальных полей вводимого расхода кампании.
bool validateCampaignExpenseInput(QDialog& dialog, const Ui::AddCampaignExpenseDialog& form,
                                  const QLineEdit& descriptionEdit)
{
    if (form.expenseAmountSpinBox->value() <= 0.0)
    {
        QMessageBox::warning(&dialog, QStringLiteral("Проверка суммы"),
                             QStringLiteral("Сумма расхода должна быть положительной."));
        return false;
    }
    if (descriptionEdit.text().trimmed().isEmpty())
    {
        QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"),
                             QStringLiteral("Укажите описание расхода."));
        return false;
    }
    return true;
}

// Проверяет обязательные поля и взаимную корректность данных формы рекламной кампании.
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

// Подключает сигналы элементов диалога рекламной кампании к соответствующим обработчикам.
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

// Применяет данные заполненной формы: создаёт новую кампанию или обновляет существующую.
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
        agency.getManagers().campaignManager.updateCampaignDetails(campaignId, CampaignUpdateData{
            clientId, name, description, startDate, endDate, status, allocated
        });
        return campaignId;
    }

    Budget budget(allocated, 0.0);
    return agency.getManagers().campaignManager.addCampaign(clientId, budget, name, description,
                                                   startDate, endDate, status);
}

// Проверяет, превышает ли суммарная стоимость проектов кампании доступный бюджет.
bool campaignCostsExceedBudget(const AgencySystem& agency, int campaignId)
{
    const auto* campaign = agency.getManagers().campaignManager.findCampaignById(campaignId);
    if (!campaign)
        return false;

    return ProjectReadinessUtils::recordedExpensesExceedBudget(campaign->getBudget()) ||
           ProjectReadinessUtils::projectCostsExceedBudget(agency.getManagers().projectManager.getProjects(),
                                                           campaignId, campaign->getBudget());
}

// Предупреждает пользователя, если плановые затраты могут превысить бюджет кампании.
void warnAboutCampaignBudget(QWidget* parent, const AgencySystem& agency, int campaignId)
{
    if (campaignCostsExceedBudget(agency, campaignId))
    {
        QMessageBox::warning(parent, QStringLiteral("Превышен бюджет"),
                             QStringLiteral("Фактические расходы или суммарная стоимость проектов превышают выделенный бюджет кампании. Показатели проверяются отдельно."));
    }
}
} // анонимное пространство имён

// Сохраняет новый фактический расход кампании после проверки введённых данных.
void MainWindow::saveCampaignExpense(int campaignId, double amount, ExpenseCategory category,
                                     const QDate& expenseDate, const QString& description)
{
    runSafely(QStringLiteral("Добавление расхода"), [this, campaignId, amount, category, expenseDate, description]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");

        const int expenseId = agency.getManagers().campaignExpenseManager.addExpense(
            campaignId, amount, category, description.toUtf8().toStdString(), toDate(expenseDate), *actor);
        agency.recordAudit(currentSession.getUserId(), "CREATE", "CAMPAIGN_EXPENSE", expenseId,
                           std::format("campaignId={}, amount={}", campaignId, amount));
        saveData();
        const auto* updated = agency.getManagers().campaignManager.findCampaignById(campaignId);
        if (updated && (ProjectReadinessUtils::recordedExpensesExceedBudget(updated->getBudget()) ||
                        ProjectReadinessUtils::projectCostsExceedBudget(
                            agency.getManagers().projectManager.getProjects(), campaignId, updated->getBudget())))
        {
            QMessageBox::warning(this, QStringLiteral("Превышен бюджет"),
                                 QStringLiteral("Фактические расходы или суммарная стоимость проектов превышают выделенный бюджет кампании."));
        }
        refreshCampaigns(ui->campaignsSearchEdit->text());
    });
}

// Обновляет таблицу кампаний после изменения их данных.
void MainWindow::refreshCampaigns(const QString& filter)
{
    auto* table = ui->campaignsTable;
    TableRefreshGuard tableUpdate(table);
    table->setRowCount(0);
    const QString needle = filter.trimmed();
    for (const auto& campaign : agency.getManagers().campaignManager.getCampaigns())
    {
        const auto* client = agency.getManagers().clientManager.findClientById(campaign.getClientId());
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


// Открывает диалог кампании и применяет введённые данные для создания или редактирования.
void MainWindow::addOrEditCampaign(bool edit)
{
    requireCurrentPermission(Permission::ManageCampaigns);
    const int id = edit ? selectedId(ui->campaignsTable) : -1;
    const AdvertisingCampaign* existing = edit ? agency.getManagers().campaignManager.findCampaignById(id) : nullptr;
    if (edit && !existing)
    {
        QMessageBox::information(this, QStringLiteral("Кампании"), QStringLiteral("Сначала выберите кампанию в таблице."));
        return;
    }
    const auto& clients = agency.getManagers().clientManager.getClients();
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
        const auto* savedCampaign = agency.getManagers().campaignManager.findCampaignById(savedCampaignId);
        const std::string details = savedCampaign ? std::string(savedCampaign->getName()) : std::string{};
        agency.recordAudit(currentSession.getUserId(), edit ? "UPDATE" : "CREATE", "CAMPAIGN",
                           savedCampaignId, details);
        saveData();
        refreshAll();
        warnAboutCampaignBudget(this, agency, savedCampaignId);
    });
}

// Открывает форму регистрации расхода и передаёт проверенные значения менеджеру кампаний.
void MainWindow::addCampaignExpense()
{
    const int id = selectedId(ui->campaignsTable);
    const AdvertisingCampaign* campaign = agency.getManagers().campaignManager.findCampaignById(id);
    if (!campaign)
    {
        QMessageBox::information(this, QStringLiteral("Расход кампании"),
                                 QStringLiteral("Сначала выберите кампанию в таблице."));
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

    auto* detailsForm = std::make_unique<QFormLayout>().release();
    auto* categoryCombo = new QComboBox(&dialog);
    categoryCombo->addItem(QStringLiteral("Размещение рекламы"), std::to_underlying(ExpenseCategory::AdvertisingPlacement));
    categoryCombo->addItem(QStringLiteral("Производство материалов"), std::to_underlying(ExpenseCategory::Production));
    categoryCombo->addItem(QStringLiteral("Оплата подрядчиков"), std::to_underlying(ExpenseCategory::Contractor));
    categoryCombo->addItem(QStringLiteral("Продвижение"), std::to_underlying(ExpenseCategory::Promotion));
    categoryCombo->addItem(QStringLiteral("Прочие расходы"), std::to_underlying(ExpenseCategory::Other));
    auto* expenseDate = new QDateEdit(QDate::currentDate(), &dialog);
    expenseDate->setCalendarPopup(true);
    auto* descriptionEdit = new QLineEdit(&dialog);
    descriptionEdit->setPlaceholderText(QStringLiteral("Краткое описание расхода"));
    detailsForm->addRow(QStringLiteral("Категория:"), categoryCombo);
    detailsForm->addRow(QStringLiteral("Дата расхода:"), expenseDate);
    detailsForm->addRow(QStringLiteral("Описание:"), descriptionEdit);
    form.verticalLayout->insertLayout(8, detailsForm);

    connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(form.addExpenseButton, &QPushButton::clicked, &dialog, [this, &dialog, &form, descriptionEdit]()
    {
        runSafely(QStringLiteral("Проверка суммы расхода"), [&]()
        {
            if (validateCampaignExpenseInput(dialog, form, *descriptionEdit))
                dialog.accept();
        });
    });

    if (dialog.exec() != QDialog::Accepted)
        return;

    const double amount = form.expenseAmountSpinBox->value();
    const auto category = static_cast<ExpenseCategory>(categoryCombo->currentData().toInt());
    const QDate date = expenseDate->date();
    const QString description = descriptionEdit->text().trimmed();

    saveCampaignExpense(id, amount, category, date, description);
}

// Удаляет выбранную кампанию после проверки связанных проектов и расходов.
void MainWindow::removeSelectedCampaign()
{
    requireCurrentPermission(Permission::ManageCampaigns);
    const int id = selectedId(ui->campaignsTable);
    if (id < 0) return;
    if (QMessageBox::question(this, QStringLiteral("Удаление кампании"), QStringLiteral("Удалить выбранную кампанию? Если с ней связаны проекты, удаление будет запрещено."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    runSafely(QStringLiteral("Удаление кампании"), [this, id]
    {
        agency.getManagers().campaignManager.removeCampaign(id);
        agency.recordAudit(currentSession.getUserId(), "DELETE", "CAMPAIGN", id, "Campaign removed");
        saveData();
        refreshAll();
    });
}


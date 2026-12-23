#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"
#include "ui_addClientDialog.h"
#include <QDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>

using namespace MainWindowUtils;
// Обновляет таблицу клиентов актуальными данными.
void MainWindow::refreshClients(const QString& filter)
{
    auto* table = ui->clientsTable;
    TableRefreshGuard tableUpdate(table);
    table->setRowCount(0);
    const QString needle = filter.trimmed();
    for (const auto& client : agency.getManagers().clientManager.getClients())
    {
        const QString name = fromUtf8(client.getName());
        const QString contact = fromUtf8(client.getContactPerson());
        const QString phone = fromUtf8(client.getPhone());
        const QString email = fromUtf8(client.getEmail());
        if (!needle.isEmpty() && !name.contains(needle, Qt::CaseInsensitive) &&
            !contact.contains(needle, Qt::CaseInsensitive) && !phone.contains(needle, Qt::CaseInsensitive) &&
            !email.contains(needle, Qt::CaseInsensitive))
            continue;

        const int row = table->rowCount();
        table->insertRow(row);
        setCell(table, row, 0, QString::number(client.getId()), client.getId(), client.getId());
        setCell(table, row, 1, name);
        setCell(table, row, 2, contact);
        setCell(table, row, 3, phone);
        setCell(table, row, 4, email);
    }
}


// Открывает диалог клиента и выполняет создание или редактирование записи.
void MainWindow::addOrEditClient(bool edit)
{
    requireCurrentPermission(Permission::ManageClients);
    const int id = edit ? selectedId(ui->clientsTable) : -1;
    const Client* existing = edit ? agency.getManagers().clientManager.findClientById(id) : nullptr;
    if (edit && !existing)
    {
        QMessageBox::information(this, QStringLiteral("Клиенты"), QStringLiteral("Сначала выберите клиента в таблице."));
        return;
    }

    QDialog dialog(this);
    Ui::AddClientDialog form;
    form.setupUi(&dialog);
    form.dialogTitleLabel->setText(edit ? QStringLiteral("Редактирование клиента") : QStringLiteral("Новый клиент"));
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование клиента") : QStringLiteral("Новый клиент"));
    form.addButton->setText(edit ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));

    if (existing)
    {
        form.clientNameEdit->setText(fromUtf8(existing->getName()));
        form.contactPersonEdit->setText(fromUtf8(existing->getContactPerson()));
        form.phoneEdit->setText(fromUtf8(existing->getPhone()));
        form.emailEdit->setText(fromUtf8(existing->getEmail()));
    }

    connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(form.addButton, &QPushButton::clicked, &dialog, [this, &dialog, &form]()
    {
        runSafely(QStringLiteral("Проверка данных клиента"), [&]()
        {
            if (form.clientNameEdit->text().trimmed().isEmpty() || form.contactPersonEdit->text().trimmed().isEmpty())
            {
                QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"), QStringLiteral("Укажите название организации и контактное лицо."));
                return;
            }
            dialog.accept();
        });
    });

    if (dialog.exec() != QDialog::Accepted)
        return;

    runSafely(QStringLiteral("Клиенты"), [this, edit, id, &form]
    {
        const auto name = toStdString(form.clientNameEdit->text());
        const auto contact = toStdString(form.contactPersonEdit->text());
        const auto phone = toStdString(form.phoneEdit->text());
        const auto email = toStdString(form.emailEdit->text());
        const int savedId = edit ? id : agency.getManagers().clientManager.addClient(name, contact, phone, email);
        if (edit)
            agency.getManagers().clientManager.updateClient(id, name, contact, phone, email);
        agency.recordAudit(currentSession.getUserId(), edit ? "UPDATE" : "CREATE", "CLIENT", savedId, name);
        saveData();
        refreshAll();
    });
}


// Удаляет выбранного клиента при отсутствии запрещающих связанных объектов.
void MainWindow::removeSelectedClient()
{
    requireCurrentPermission(Permission::ManageClients);
    const int id = selectedId(ui->clientsTable);
    if (id < 0) return;
    if (QMessageBox::question(this, QStringLiteral("Удаление клиента"), QStringLiteral("Удалить выбранного клиента? Если у него есть кампании, удаление будет запрещено."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    runSafely(QStringLiteral("Удаление клиента"), [this, id]
    {
        agency.getManagers().clientManager.removeClient(id);
        agency.recordAudit(currentSession.getUserId(), "DELETE", "CLIENT", id, "Client removed");
        saveData();
        refreshAll();
    });
}


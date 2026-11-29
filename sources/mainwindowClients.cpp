#include "../headers/mainwindow.h"
#include "../headers/agencySystem.h"
#include "../forms/ui_mainwindow.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <exception>
#include <string>

QWidget* MainWindow::createClientsPage()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 0, 0);
    layout->setSpacing(14);

    auto* toolbar = new QHBoxLayout;
    clientSearch = new QLineEdit;
    clientSearch->setPlaceholderText("Поиск клиента по имени...");
    clientSearch->setClearButtonEnabled(true);
    toolbar->addWidget(clientSearch, 1);

    auto* addButton = new QPushButton("Добавить клиента");
    addButton->setObjectName("primaryButton");
    auto* editButton = new QPushButton("Изменить");
    editButton->setObjectName("secondaryButton");
    auto* removeButton = new QPushButton("Удалить");
    removeButton->setObjectName("secondaryButton");
    toolbar->addWidget(addButton);
    toolbar->addWidget(editButton);
    toolbar->addWidget(removeButton);
    layout->addLayout(toolbar);

    clientsTable = new QTableWidget(0, 5);
    clientsTable->setHorizontalHeaderLabels({"ID", "Клиент", "Контактное лицо", "Телефон", "Email"});
    clientsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    clientsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    clientsTable->verticalHeader()->setVisible(false);
    clientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    clientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    clientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    clientsTable->setAlternatingRowColors(true);
    layout->addWidget(clientsTable, 1);

    connect(clientSearch, &QLineEdit::textChanged, this, &MainWindow::refreshClientsTable);
    connect(addButton, &QPushButton::clicked, this, [this] { showClientDialog(); });
    connect(editButton, &QPushButton::clicked, this, [this]
    {
        if (clientsTable->currentRow() < 0)
        {
            QMessageBox::information(this, "Клиенты", "Сначала выбери клиента в таблице.");
            return;
        }
        const int clientId = clientsTable->item(clientsTable->currentRow(), 0)->text().toInt();
        showClientDialog(clientId);
    });
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeSelectedClient);
    connect(clientsTable, &QTableWidget::cellDoubleClicked, this, [this](int row, int)
    {
        if (row >= 0)
            showClientDialog(clientsTable->item(row, 0)->text().toInt());
    });

    return page;
}

void MainWindow::refreshClientsTable()
{
    if (!agencySystem || !clientsTable)
        return;

    clientsTable->setRowCount(0);
    const QString searchText = clientSearch->text().trimmed();

    const auto appendClient = [this](const Client& client)
    {
        const int row = clientsTable->rowCount();
        clientsTable->insertRow(row);
        clientsTable->setItem(row, 0, new QTableWidgetItem(QString::number(client.getId())));
        clientsTable->setItem(row, 1, new QTableWidgetItem(toQString(client.getName())));
        clientsTable->setItem(row, 2, new QTableWidgetItem(toQString(client.getContactPerson())));
        clientsTable->setItem(row, 3, new QTableWidgetItem(toQString(client.getPhone())));
        clientsTable->setItem(row, 4, new QTableWidgetItem(toQString(client.getEmail())));
    };

    if (searchText.isEmpty())
    {
        for (const auto& client : agencySystem->getClientManager().getClients())
            appendClient(client);
    }
    else
    {
        const auto matches = agencySystem->getClientManager().findClientsByName(searchText.toStdString());

        for (const Client* client : matches)
            appendClient(*client);
    }
}

void MainWindow::showClientDialog(int clientId)
{
    if (!agencySystem || !dataReady)
        return;

    const Client* existingClient = clientId == 0 ? nullptr : agencySystem->getClientManager().findClientById(clientId);

    if (clientId != 0 && existingClient == nullptr)
    {
        QMessageBox::warning(this, "Клиенты", "Клиент не найден.");
        refreshClientsTable();
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(existingClient ? "Редактирование клиента" : "Новый клиент");
    dialog.setMinimumWidth(420);

    auto* layout = new QVBoxLayout(&dialog);
    auto* form = new QFormLayout;
    auto* nameEdit = new QLineEdit;
    auto* contactEdit = new QLineEdit;
    auto* phoneEdit = new QLineEdit;
    auto* emailEdit = new QLineEdit;

    if (existingClient)
    {
        nameEdit->setText(toQString(existingClient->getName()));
        contactEdit->setText(toQString(existingClient->getContactPerson()));
        phoneEdit->setText(toQString(existingClient->getPhone()));
        emailEdit->setText(toQString(existingClient->getEmail()));
    }

    form->addRow("Название / ФИО:", nameEdit);
    form->addRow("Контактное лицо:", contactEdit);
    form->addRow("Телефон:", phoneEdit);
    form->addRow("Email:", emailEdit);
    layout->addLayout(form);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Save)->setText("Сохранить");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (nameEdit->text().trimmed().isEmpty() || contactEdit->text().trimmed().isEmpty())
    {
        QMessageBox::warning(this, "Проверка данных", "Заполни название клиента и контактное лицо.");
        return;
    }

    try
    {
        if (existingClient)
        {
            agencySystem->getClientManager().updateClient(
                clientId,
                nameEdit->text().toStdString(),
                contactEdit->text().toStdString(),
                phoneEdit->text().toStdString(),
                emailEdit->text().toStdString()
            );
        }
        else
        {
            agencySystem->getClientManager().addClient(
                nameEdit->text().toStdString(),
                contactEdit->text().toStdString(),
                phoneEdit->text().toStdString(),
                emailEdit->text().toStdString()
            );
        }

        refreshClientsTable();
        refreshDashboard();
        statusBar()->showMessage(existingClient ? "Данные клиента обновлены" : "Клиент добавлен", 4000);
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(e.what()));
    }
}

void MainWindow::removeSelectedClient()
{
    if (!agencySystem || !dataReady)
        return;

    const int row = clientsTable->currentRow();
    if (row < 0)
    {
        QMessageBox::information(this, "Клиенты", "Сначала выбери клиента в таблице.");
        return;
    }

    const int clientId = clientsTable->item(row, 0)->text().toInt();
    const QString clientName = clientsTable->item(row, 1)->text();
    const auto answer = QMessageBox::question(
        this,
        "Удаление клиента",
        QString("Удалить клиента «%1»?").arg(clientName),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (answer != QMessageBox::Yes)
        return;

    try
    {
        agencySystem->getClientManager().removeClient(clientId);
        refreshClientsTable();
        refreshDashboard();
        statusBar()->showMessage("Клиент удалён", 4000);
    }
    catch (const std::exception& e)
    {
        QMessageBox::warning(this, "Невозможно удалить клиента", QString::fromUtf8(e.what()));
    }
}

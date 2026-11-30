#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"
#include "ui_addSpecialistDialog.h"
#include <QComboBox>
#include <QDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>

using namespace MainWindowUtils;
void MainWindow::refreshSpecialists(const QString& filter)
{
    auto* table = ui->specialistsTable;
    table->setRowCount(0);
    const QString needle = filter.trimmed();
    for (const auto& specialist : agency.getSpecialistManager().getSpecialists())
    {
        const QString name = fromUtf8(specialist.getName());
        const QString type = specialistTypeText(specialist.getSpecialization());
        const QString phone = fromUtf8(specialist.getPhone());
        const QString email = fromUtf8(specialist.getEmail());
        if (!needle.isEmpty() && !name.contains(needle, Qt::CaseInsensitive) && !type.contains(needle, Qt::CaseInsensitive) &&
            !phone.contains(needle, Qt::CaseInsensitive) && !email.contains(needle, Qt::CaseInsensitive))
            continue;

        const int row = table->rowCount();
        table->insertRow(row);
        setCell(table, row, 0, QString::number(specialist.getId()), specialist.getId());
        setCell(table, row, 1, name);
        setCell(table, row, 2, type);
        setCell(table, row, 3, phone);
        setCell(table, row, 4, email);
    }
}


void MainWindow::addOrEditSpecialist(bool edit)
{
    const int id = edit ? selectedId(ui->specialistsTable) : -1;
    const Specialist* existing = edit ? agency.getSpecialistManager().findSpecialistById(id) : nullptr;
    if (edit && !existing)
    {
        QMessageBox::information(this, QStringLiteral("Специалисты"), QStringLiteral("Сначала выберите специалиста в таблице."));
        return;
    }

    QDialog dialog(this);
    Ui::AddSpecialistDialog form;
    form.setupUi(&dialog);
    form.dialogTitleLabel->setText(edit ? QStringLiteral("Редактирование специалиста") : QStringLiteral("Новый специалист"));
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование специалиста") : QStringLiteral("Новый специалист"));
    form.addButton->setText(edit ? QStringLiteral("Сохранить") : QStringLiteral("Добавить"));

    if (existing)
    {
        form.specialistNameEdit->setText(fromUtf8(existing->getName()));
        form.phoneEdit->setText(fromUtf8(existing->getPhone()));
        form.emailEdit->setText(fromUtf8(existing->getEmail()));
        form.specializationComboBox->setCurrentIndex(static_cast<int>(existing->getSpecialization()));
    }

    connect(form.cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(form.addButton, &QPushButton::clicked, &dialog, [this, &dialog, &form]()
    {
        runSafely(QStringLiteral("Проверка данных специалиста"), [&]()
        {
            if (form.specialistNameEdit->text().trimmed().isEmpty() || form.specializationComboBox->currentIndex() <= 0)
            {
                QMessageBox::warning(&dialog, QStringLiteral("Проверка данных"), QStringLiteral("Введите имя и выберите специализацию специалиста."));
                return;
            }
            dialog.accept();
        });
    });

    if (dialog.exec() != QDialog::Accepted)
        return;

    try
    {
        const auto name = toStdString(form.specialistNameEdit->text());
        const auto phone = toStdString(form.phoneEdit->text());
        const auto email = toStdString(form.emailEdit->text());
        const auto type = static_cast<SpecialistType>(form.specializationComboBox->currentIndex());
        if (edit)
            agency.getSpecialistManager().updateSpecialist(id, name, type, phone, email);
        else
            agency.getSpecialistManager().addSpecialist(name, type, phone, email);
        saveData();
        refreshAll();
    }
    catch (const std::exception& error)
    {
        reportException(this, QStringLiteral("Специалисты"), error);
    }
    catch (...)
    {
        reportUnknownException(this, QStringLiteral("Специалисты"));
    }
}


void MainWindow::removeSelectedSpecialist()
{
    const int id = selectedId(ui->specialistsTable);
    if (id < 0) return;
    if (QMessageBox::question(this, QStringLiteral("Удаление специалиста"), QStringLiteral("Удалить выбранного специалиста? Назначенного на услугу специалиста удалить нельзя."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    try
    {
        agency.getSpecialistManager().removeSpecialist(id);
        saveData();
        refreshAll();
    }
    catch (const std::exception& error) { reportException(this, QStringLiteral("Удаление специалиста"), error); }
    catch (...) { reportUnknownException(this, QStringLiteral("Удаление специалиста")); }
}


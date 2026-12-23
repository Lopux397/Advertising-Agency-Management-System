#include "../headers/mainwindow.h"
#include "../headers/mainwindowUtils.h"
#include "../exceptions/authorizationException.h"
#include "ui_mainwindow.h"
#include "ui_addSpecialistDialog.h"
#include <QComboBox>
#include <QCheckBox>
#include <QDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QFormLayout>
#include <QSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <utility>
#include <algorithm>
#include <memory>

using namespace MainWindowUtils;
// Обновляет таблицу специалистов актуальными данными.
void MainWindow::refreshSpecialists(const QString& filter)
{
    auto* table = ui->specialistsTable;
    TableRefreshGuard tableUpdate(table);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({QStringLiteral("ID"), QStringLiteral("Имя"),
        QStringLiteral("Специализация"), QStringLiteral("Телефон"), QStringLiteral("Электронная почта"),
        QStringLiteral("Состояние")});
    table->setRowCount(0);
    const QString needle = filter.trimmed();
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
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
        setCell(table, row, 0, QString::number(specialist.getId()), specialist.getId(), specialist.getId());
        setCell(table, row, 1, name);
        setCell(table, row, 2, type);
        setCell(table, row, 3, phone);
        setCell(table, row, 4, email);
        setCell(table, row, 5, specialist.isActive() ? QStringLiteral("Активен") : QStringLiteral("Неактивен"));
    }
}


// Открывает диалог специалиста и сохраняет новый или изменённый профиль.
void MainWindow::addOrEditSpecialist(bool edit)
{
    requireCurrentPermission(Permission::ManageSpecialists);
    const int id = edit ? selectedId(ui->specialistsTable) : -1;
    const Specialist* existing = edit ? agency.getManagers().specialistManager.findSpecialistById(id) : nullptr;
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

    auto* capacityForm = std::make_unique<QFormLayout>().release();
    auto* weeklyCapacity = new QSpinBox(&dialog);
    weeklyCapacity->setRange(1, 280);
    weeklyCapacity->setSuffix(QStringLiteral(" ч/нед."));
    weeklyCapacity->setValue(40);
    capacityForm->addRow(QStringLiteral("Рабочее время:"), weeklyCapacity);
    form.verticalLayout->insertLayout(form.verticalLayout->count() - 1, capacityForm);
    auto* activeCheck = new QCheckBox(QStringLiteral("Специалист активен"), &dialog);
    activeCheck->setChecked(true);
    form.verticalLayout->insertWidget(form.verticalLayout->count() - 1, activeCheck);

    if (existing)
    {
        form.specialistNameEdit->setText(fromUtf8(existing->getName()));
        form.phoneEdit->setText(fromUtf8(existing->getPhone()));
        form.emailEdit->setText(fromUtf8(existing->getEmail()));
        form.specializationComboBox->setCurrentIndex(std::to_underlying(existing->getSpecialization()));
        weeklyCapacity->setValue(std::max(1, existing->getWeeklyCapacityMinutes() / 60));
        activeCheck->setChecked(existing->isActive());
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

    runSafely(QStringLiteral("Специалисты"), [this, edit, id, &form, weeklyCapacity, activeCheck]
    {
        const auto name = toStdString(form.specialistNameEdit->text());
        const auto phone = toStdString(form.phoneEdit->text());
        const auto email = toStdString(form.emailEdit->text());
        const auto type = static_cast<SpecialistType>(form.specializationComboBox->currentIndex());
        const int weeklyCapacityMinutes = weeklyCapacity->value() * 60;
        const int savedId = edit ? id : agency.getManagers().specialistManager.addSpecialist(
            name, type, phone, email, weeklyCapacityMinutes, activeCheck->isChecked());
        if (edit)
            agency.getManagers().specialistManager.updateSpecialist(id, name, type, phone, email,
                                                           weeklyCapacityMinutes, activeCheck->isChecked());
        agency.recordAudit(currentSession.getUserId(), edit ? "UPDATE" : "CREATE", "SPECIALIST", savedId,
                           activeCheck->isChecked() ? "Specialist profile saved as active" : "Specialist profile saved as inactive");
        saveData();
        refreshAll();
    });
}


// Деактивирует выбранный профиль специалиста и связанные с ним возможности входа.
void MainWindow::deactivateSelectedSpecialist()
{
    requireCurrentPermission(Permission::ManageSpecialists);
    const int id = selectedId(ui->specialistsTable);
    if (id < 0) return;
    const Specialist* specialist = agency.getManagers().specialistManager.findSpecialistById(id);
    if (specialist == nullptr || !specialist->isActive())
    {
        QMessageBox::information(this, QStringLiteral("Специалисты"),
            QStringLiteral("Выбранный профиль уже деактивирован."));
        return;
    }

    if (QMessageBox::question(this, QStringLiteral("Деактивация специалиста"),
        QStringLiteral("Деактивировать выбранного специалиста? Его история и назначения сохранятся. "
                       "После деактивации можно отдельно удалить профиль, если он больше нигде не используется."),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;
    runSafely(QStringLiteral("Деактивация специалиста"), [this, id]
    {
        agency.getManagers().specialistManager.deactivateSpecialist(id);
        agency.recordAudit(currentSession.getUserId(), "DEACTIVATE", "SPECIALIST", id, "Specialist profile deactivated");
        refreshAll();
        saveData();
    });
}

// Удаляет выбранный профиль специалиста после проверки его связей и истории работы.
void MainWindow::deleteSelectedSpecialistProfile()
{
    requireCurrentPermission(Permission::ManageSpecialists);
    const int id = selectedId(ui->specialistsTable);
    if (id < 0)
        return;

    const Specialist* specialist = agency.getManagers().specialistManager.findSpecialistById(id);
    if (specialist == nullptr)
        return;

    const QString name = fromUtf8(specialist->getName());
    if (QMessageBox::warning(this, QStringLiteral("Удаление профиля специалиста"),
        QStringLiteral("Вы собираетесь безвозвратно удалить профиль «%1».\n\n"
                       "Удаление возможно только после деактивации профиля, удаления связанной учётной записи "
                       "и снятия всех назначений. Исторические записи не удаляются.\n\nПродолжить?").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    bool saved = false;
    if (!runSafely(QStringLiteral("Удаление профиля специалиста"), [this, id, &saved]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (actor == nullptr)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().specialistManager.deleteSpecialist(id, *actor);
        refreshAll();
        saved = saveData();
    }))
        return;
    if (!saved)
        return;

    QMessageBox::information(this, QStringLiteral("Удаление профиля специалиста"),
        QStringLiteral("Профиль специалиста удалён."));
}

#include "../headers/mainwindow.h"
#include "../headers/mainwindowManagementSubcontrollers.h"
#include "../headers/mainwindowManagementHelpers.h"
#include "../headers/mainwindowUtils.h"
#include "ui_mainwindow.h"
#include "../headers/authorizationUtils.h"

#include "../exceptions/authenticationException.h"
#include "../exceptions/authorizationException.h"
#include "../exceptions/validationException.h"

#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QObject>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextEdit>
#include <QVBoxLayout>

#include <format>
#include <memory>
#include <string>
#include <utility>

using namespace MainWindowUtils;
using namespace MainWindowManagementHelpers;


// Связывает интерфейс управления пользователями с основной системой и текущей сессией.
MainWindowUsersController::MainWindowUsersController(MainWindowManagementController& controllerTemp)
    : controller(controllerTemp), window(controllerTemp.window), agency(controllerTemp.agency),
      currentSession(controllerTemp.currentSession), dataLoaded(controllerTemp.dataLoaded),
      widgets(controllerTemp.users)
{
}


// Обновляет таблицу пользователей и сведения об их ролях и активности.
void MainWindowUsersController::refreshUsers()
{
    if (!currentSession.isValid() || currentSession.getRole() != Role::Admin)
        return;
    if (!widgets.table)
        return;
    widgets.table->setSortingEnabled(false);
    widgets.table->setRowCount(0);
    for (const auto& user : agency.getData().users)
    {
        const Specialist* specialist = user.getSpecialistId().has_value()
            ? agency.getManagers().specialistManager.findSpecialistById(*user.getSpecialistId()) : nullptr;
        const int row = widgets.table->rowCount();
        widgets.table->insertRow(row);
        widgets.table->setItem(row, 0, makeCell(QString::number(user.getId()), user.getId()));
        widgets.table->setItem(row, 1, makeCell(QString::fromUtf8(user.getUsername().data(), static_cast<qsizetype>(user.getUsername().size()))));
        widgets.table->setItem(row, 2, makeCell(roleText(user.getRole())));
        widgets.table->setItem(row, 3, makeCell(specialist ? QString::fromUtf8(specialist->getName().data(), static_cast<qsizetype>(specialist->getName().size())) : QStringLiteral("—")));
        QString accountState = user.isActive() ? QStringLiteral("Активна") : QStringLiteral("Заблокирована");
        if (user.isActive() && user.getRole() == Role::Specialist && (!specialist || !specialist->isActive()))
            accountState = QStringLiteral("Профиль специалиста неактивен");
        widgets.table->setItem(row, 4, makeCell(accountState));
    }
    widgets.table->setSortingEnabled(true);
    widgets.removeButton->setEnabled(false);
}

// Добавляет пользователь.
void MainWindowUsersController::addUser()
{
    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Новая учётная запись"));
    dialog.setMinimumWidth(420);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* usernameEdit = new QLineEdit(&dialog);
    auto* passwordEdit = new QLineEdit(&dialog);
    passwordEdit->setEchoMode(QLineEdit::Password);
    auto* roleCombo = new QComboBox(&dialog);
    roleCombo->addItem(QStringLiteral("Администратор"), std::to_underlying(Role::Admin));
    roleCombo->addItem(QStringLiteral("Менеджер"), std::to_underlying(Role::Manager));
    roleCombo->addItem(QStringLiteral("Специалист"), std::to_underlying(Role::Specialist));
    auto* specialistCombo = new QComboBox(&dialog);
    specialistCombo->addItem(QStringLiteral("Выберите специалиста"), -1);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
        if (specialist.isActive())
            specialistCombo->addItem(QString::fromUtf8(specialist.getName().data(), static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    specialistCombo->setEnabled(false);
    QObject::connect(roleCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog, [roleCombo, specialistCombo](int)
    {
        specialistCombo->setEnabled(roleCombo->currentData().toInt() == std::to_underlying(Role::Specialist));
    });
    form->addRow(QStringLiteral("Логин:"), usernameEdit);
    form->addRow(QStringLiteral("Пароль:"), passwordEdit);
    form->addRow(QStringLiteral("Роль:"), roleCombo);
    form->addRow(QStringLiteral("Профиль специалиста:"), specialistCombo);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) return;

    const auto role = static_cast<Role>(roleCombo->currentData().toInt());
    const int specialistValue = specialistCombo->currentData().toInt();
    const std::optional<int> specialistId = role == Role::Specialist && specialistValue > 0
        ? std::optional<int>(specialistValue) : std::nullopt;
    const std::string username = usernameEdit->text().trimmed().toUtf8().toStdString();
    const std::string password = passwordEdit->text().toUtf8().toStdString();
    if (int userId = 0;
        !window.runSafely(QStringLiteral("Создание пользователя"), [this, &userId, &username, &password, role, specialistId]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        userId = agency.getManagers().userManager.createUser(username, password, role, *actor, specialistId);
        agency.recordAudit(currentSession.getUserId(), "CREATE", "USER", userId,
                           std::format("role={}", roleToString(role)));
        window.persistData();
    }))
        return;
    refreshUsers();
}

// Изменяет состояние активности выбранной учётной записи.
void MainWindowUsersController::toggleSelectedUser()
{
    const int userId = window.selectedId(widgets.table);
    if (userId <= 0) return;
    const User* user = agency.getManagers().userManager.findUserById(userId);
    if (!user) return;
    if (const bool newActive = !user->isActive();
        !window.runSafely(QStringLiteral("Изменение состояния пользователя"), [this, userId, newActive]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (!actor)
            throw AuthorizationException("Current user account was not found");
        agency.getManagers().userManager.setActive(userId, newActive, *actor);
        agency.recordAudit(currentSession.getUserId(), newActive ? "UNBLOCK" : "BLOCK", "USER", userId, {});
        window.persistData();
    }))
        return;
    refreshUsers();
}

// Удаляет выбранную учётную запись с проверкой связанных ограничений.
void MainWindowUsersController::removeSelectedUser()
{
    const int userId = window.selectedId(widgets.table);
    if (userId <= 0)
        return;

    const User* selectedUser = agency.getManagers().userManager.findUserById(userId);
    if (selectedUser == nullptr)
        return;

    if (userId == currentSession.getUserId())
    {
        QMessageBox::warning(&window, QStringLiteral("Удаление учётной записи"),
            QStringLiteral("Нельзя удалить учётную запись, под которой выполнен текущий вход."));
        return;
    }

    if (selectedUser->isActive())
    {
        QMessageBox::information(&window, QStringLiteral("Удаление учётной записи"),
            QStringLiteral("Сначала заблокируйте учётную запись. После этого система проверит, можно ли удалить её без потери истории."));
        return;
    }

    const QString username = QString::fromUtf8(selectedUser->getUsername().data(),
        static_cast<qsizetype>(selectedUser->getUsername().size()));
    if (const auto answer = QMessageBox::warning(&window, QStringLiteral("Удаление учётной записи"),
            QStringLiteral("Вы собираетесь безвозвратно удалить учётную запись «%1».\n\n"
                           "Удаление разрешается только для заблокированной учётной записи, которая не имеет истории работы. "
                           "Если пользователь создавал задачи, был назначен на услуги или задачи, выполнял работы, "
                           "оставлял комментарии, учитывал время, регистрировал расходы или взаимодействовал с клиентами, "
                           "система запретит удаление. "
                           "Персональные уведомления будут удалены вместе с учётной записью, связанный профиль специалиста "
                           "будет деактивирован, а журнал аудита сохранится.\n\nПродолжить?").arg(username),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        answer != QMessageBox::Yes)
        return;

    if (!window.runSafely(QStringLiteral("Удаление учётной записи"), [this, userId]
    {
        const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
        if (actor == nullptr)
            throw AuthorizationException("Current user account was not found");

        agency.getManagers().userManager.removeUser(userId, *actor);
        window.persistData();
    }))
        return;

    window.refreshAll();
    QMessageBox::information(&window, QStringLiteral("Удаление учётной записи"),
        QStringLiteral("Учётная запись «%1» удалена.").arg(username));
}

// Изменяет роль выбранного пользователя после проверки прав администратора.
void MainWindowUsersController::changeSelectedUserRole()
{
    const int userId = window.selectedId(widgets.table);
    const User* existing = agency.getManagers().userManager.findUserById(userId);
    if (!existing)
        return;
    if (userId == currentSession.getUserId())
    {
        QMessageBox::information(&window, QStringLiteral("Изменение роли"),
                                 QStringLiteral("Нельзя изменить роль текущей учётной записи."));
        return;
    }

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Изменение роли пользователя"));
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* roleCombo = new QComboBox(&dialog);
    roleCombo->addItem(QStringLiteral("Администратор"), std::to_underlying(Role::Admin));
    roleCombo->addItem(QStringLiteral("Менеджер"), std::to_underlying(Role::Manager));
    roleCombo->addItem(QStringLiteral("Специалист"), std::to_underlying(Role::Specialist));
    roleCombo->setCurrentIndex(roleCombo->findData(std::to_underlying(existing->getRole())));
    auto* specialistCombo = new QComboBox(&dialog);
    specialistCombo->addItem(QStringLiteral("Выберите специалиста"), -1);
    for (const auto& specialist : agency.getManagers().specialistManager.getSpecialists())
    {
        if (specialist.isActive())
            specialistCombo->addItem(QString::fromUtf8(specialist.getName().data(),
                static_cast<qsizetype>(specialist.getName().size())), specialist.getId());
    }
    if (existing->getSpecialistId().has_value())
        specialistCombo->setCurrentIndex(specialistCombo->findData(*existing->getSpecialistId()));
    specialistCombo->setEnabled(existing->getRole() == Role::Specialist);
    QObject::connect(roleCombo, qOverload<int>(&QComboBox::currentIndexChanged), &dialog,
            [roleCombo, specialistCombo](int)
    {
        specialistCombo->setEnabled(roleCombo->currentData().toInt() == std::to_underlying(Role::Specialist));
    });
    form->addRow(QStringLiteral("Новая роль:"), roleCombo);
    form->addRow(QStringLiteral("Профиль специалиста:"), specialistCombo);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const auto role = static_cast<Role>(roleCombo->currentData().toInt());
    const int specialistValue = specialistCombo->currentData().toInt();
    const std::optional<int> specialistId = role == Role::Specialist && specialistValue > 0
        ? std::optional<int>(specialistValue) : std::nullopt;
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().userManager.setRole(userId, role, *actor, specialistId);
    agency.recordAudit(currentSession.getUserId(), "ROLE", "USER", userId, roleToString(role));
    window.persistData();
    window.refreshAll();
}

// Сбрасывает пароль выбранной учётной записи в соответствии с правилами системы.
void MainWindowUsersController::resetSelectedUserPassword()
{
    const int userId = window.selectedId(widgets.table);
    if (userId <= 0 || !agency.getManagers().userManager.findUserById(userId))
        return;

    bool accepted = false;
    const QString password = QInputDialog::getText(&window, QStringLiteral("Сброс пароля"),
        QStringLiteral("Введите новый пароль (не менее 8 символов):"), QLineEdit::Password, {}, &accepted);
    if (!accepted)
        return;

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().userManager.changePassword(userId, password.toUtf8().toStdString(), *actor);
    agency.recordAudit(currentSession.getUserId(), "PASSWORD", "USER", userId, "Administrator reset the password");
    window.persistData();
    QMessageBox::information(&window, QStringLiteral("Сброс пароля"),
                             QStringLiteral("Пароль пользователя успешно изменён."));
}

// Открывает журнал аудита и отображает последние действия пользователей.
void MainWindowUsersController::viewAuditLog()
{
    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    Authorization::requirePermission(*actor, Permission::ViewAuditLog);

    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Журнал действий пользователей"));
    dialog.resize(760, 520);
    auto* layout = std::make_unique<QVBoxLayout>(&dialog).release();
    auto* entries = new QTextEdit(&dialog);
    entries->setReadOnly(true);
    const auto lines = agency.getAuditManager().readRecentEntries(200);
    QString text;
    for (const auto& line : lines)
        text += QString::fromUtf8(line.data(), static_cast<qsizetype>(line.size())) + QLatin1Char('\n');
    entries->setPlainText(text.isEmpty() ? QStringLiteral("Записей в журнале пока нет.") : text);
    layout->addWidget(entries);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    dialog.exec();
}

// Изменяет пароль текущего пользователя после проверки введённых значений.
void MainWindowUsersController::changeOwnPassword()
{
    QDialog dialog(&window);
    dialog.setWindowTitle(QStringLiteral("Смена пароля"));
    dialog.setMinimumWidth(390);
    auto* form = std::make_unique<QFormLayout>(&dialog).release();
    auto* oldPassword = new QLineEdit(&dialog);
    auto* newPassword = new QLineEdit(&dialog);
    auto* confirmPassword = new QLineEdit(&dialog);
    oldPassword->setEchoMode(QLineEdit::Password);
    newPassword->setEchoMode(QLineEdit::Password);
    confirmPassword->setEchoMode(QLineEdit::Password);
    form->addRow(QStringLiteral("Текущий пароль:"), oldPassword);
    form->addRow(QStringLiteral("Новый пароль:"), newPassword);
    form->addRow(QStringLiteral("Повторите пароль:"), confirmPassword);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (newPassword->text() != confirmPassword->text())
        throw ValidationException("The new passwords do not match");

    const std::string currentPassword = oldPassword->text().toUtf8().toStdString();
    if (const UserSession verifiedSession = agency.getAuthManager().authenticate(currentSession.getUsername(), currentPassword);
        !verifiedSession.isValid() || verifiedSession.getUserId() != currentSession.getUserId())
        throw AuthenticationException("The current password is incorrect");

    const User* actor = agency.getManagers().userManager.findUserById(currentSession.getUserId());
    if (!actor)
        throw AuthorizationException("Current user account was not found");
    agency.getManagers().userManager.changePassword(currentSession.getUserId(),
        newPassword->text().toUtf8().toStdString(), *actor);
    agency.recordAudit(currentSession.getUserId(), "PASSWORD", "USER", currentSession.getUserId(),
                       "User changed their own password");
    window.persistData();
    QMessageBox::information(&window, QStringLiteral("Смена пароля"),
                             QStringLiteral("Пароль успешно изменён."));
}

// Завершает текущую пользовательскую сессию и возвращает приложение к экрану входа.
void MainWindowUsersController::logout()
{
    if (const auto answer = QMessageBox::question(&window, QStringLiteral("Выход из системы"),
            QStringLiteral("Завершить текущий сеанс?"), QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        answer != QMessageBox::Yes)
        return;

    if (!window.saveData())
        return;
    agency.recordAudit(currentSession.getUserId(), "LOGOUT", "USER", currentSession.getUserId(),
                       "User session ended");
    if (!window.runSafely(QStringLiteral("Сохранение журнала выхода"), [this] { window.persistData(); }))
        return;
    currentSession.clear();
    if (!controller.initializeUsersAndAuthenticate())
    {
        window.close();
        return;
    }

    if (!controller.isGuestMode())
        window.setDataActionsEnabled(dataLoaded);
    controller.configureRoleAccess();
    if (!controller.isGuestMode())
        window.refreshAll();
}

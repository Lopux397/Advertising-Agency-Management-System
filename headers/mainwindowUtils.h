#pragma once

#include "../headers/advertisingCampaign.h"
#include "../headers/date.h"
#include "../headers/project.h"
#include "../headers/service.h"
#include "../headers/specialist.h"

#include <QAbstractItemView>
#include <QDate>
#include <QHeaderView>
#include <QLocale>
#include <QMessageBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QString>
#include <QWidget>

#include <exception>
#include <string>
#include <string_view>

namespace MainWindowUtils
{
inline QString fromUtf8(std::string_view value)
{
    return QString::fromUtf8(value.data(), static_cast<qsizetype>(value.size()));
}

inline std::string toStdString(const QString& value)
{
    return value.trimmed().toStdString();
}

inline QString money(double value)
{
    const QLocale locale(QLocale::Russian, QLocale::Belarus);
    return locale.toString(value, 'f', 2) + QStringLiteral(" BYN");
}

inline QDate toQDate(const Date& value)
{
    return QDate(value.getYear(), value.getMonth(), value.getDay());
}

inline Date toDate(const QDate& value)
{
    return Date(value.day(), value.month(), value.year());
}

inline QString campaignStatusText(CampaignStatus status)
{
    switch (status)
    {
    case CampaignStatus::Planned: return QStringLiteral("Запланирована");
    case CampaignStatus::Active: return QStringLiteral("Активна");
    case CampaignStatus::Completed: return QStringLiteral("Завершена");
    case CampaignStatus::Suspended: return QStringLiteral("Приостановлена");
    }
    return QStringLiteral("Неизвестно");
}

inline QString projectStatusText(ProjectStatus status)
{
    switch (status)
    {
    case ProjectStatus::Planned: return QStringLiteral("Запланирован");
    case ProjectStatus::InProgress: return QStringLiteral("В процессе");
    case ProjectStatus::Completed: return QStringLiteral("Завершён");
    case ProjectStatus::Suspended: return QStringLiteral("Приостановлен");
    }
    return QStringLiteral("Неизвестно");
}

inline QString specialistTypeText(SpecialistType type)
{
    switch (type)
    {
    case SpecialistType::Designer: return QStringLiteral("Дизайнер");
    case SpecialistType::Marketer: return QStringLiteral("Маркетолог");
    case SpecialistType::Copywriter: return QStringLiteral("Копирайтер");
    case SpecialistType::Unspecified: return QStringLiteral("Не указана");
    }
    return QStringLiteral("Не указана");
}

inline QString serviceTypeText(const Service& service)
{
    const std::string_view type = service.getType();
    if (type == "DesignService") return QStringLiteral("Дизайн");
    if (type == "CopywritingService") return QStringLiteral("Копирайтинг");
    if (type == "PromotionService") return QStringLiteral("Продвижение");
    return fromUtf8(type);
}

inline void setCell(QTableWidget* table, int row, int column, const QString& text, int id = -1)
{
    auto* item = new QTableWidgetItem(text);
    if (column == 0 && id >= 0)
        item->setData(Qt::UserRole, id);
    table->setItem(row, column, item);
}

inline void prepareDataTable(QTableWidget* table)
{
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setSortingEnabled(false);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    if (table->columnCount() > 0)
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
}
} // namespace MainWindowUtils

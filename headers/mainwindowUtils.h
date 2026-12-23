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
#include <QMetaType>
#include <QVariant>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QString>
#include <QWidget>
#include <QDate>

#include <exception>
#include <memory>
#include <string>
#include <string_view>

namespace MainWindowUtils
{
// Преобразует строку UTF-8 в строковый тип Qt.
inline QString fromUtf8(std::string_view value)
{
    return QString::fromUtf8(value.data(), static_cast<qsizetype>(value.size()));
}

// Преобразует строку Qt в стандартную строку std::string.
inline std::string toStdString(const QString& value)
{
    return value.trimmed().toStdString();
}

// Форматирует денежное значение для отображения в интерфейсе.
inline QString money(double value)
{
    const QLocale locale(QLocale::Russian, QLocale::Belarus);
    return locale.toString(value, 'f', 2) + QStringLiteral(" BYN");
}

// Преобразует дату модели в формат QDate библиотеки Qt.
inline QDate toQDate(const Date& value)
{
    return QDate(value.getYear(), value.getMonth(), value.getDay());
}

// Преобразует значение QDate в дату предметной области.
inline Date toDate(const QDate& value)
{
    return Date(value.day(), value.month(), value.year());
}

// Возвращает текстовое представление статуса рекламной кампании.
inline QString campaignStatusText(CampaignStatus status)
{
    using enum CampaignStatus;
    switch (status)
    {
    case Planned: return QStringLiteral("Запланирована");
    case Active: return QStringLiteral("Активна");
    case Completed: return QStringLiteral("Завершена");
    case Suspended: return QStringLiteral("Приостановлена");
    }
    return QStringLiteral("Неизвестно");
}

// Возвращает текстовое представление статуса проекта.
inline QString projectStatusText(ProjectStatus status)
{
    using enum ProjectStatus;
    switch (status)
    {
    case Planned: return QStringLiteral("Запланирован");
    case InProgress: return QStringLiteral("В процессе");
    case Completed: return QStringLiteral("Завершён");
    case Suspended: return QStringLiteral("Приостановлен");
    }
    return QStringLiteral("Неизвестно");
}

// Возвращает текстовое представление специализации специалиста.
inline QString specialistTypeText(SpecialistType type)
{
    using enum SpecialistType;
    switch (type)
    {
    case Designer: return QStringLiteral("Дизайнер");
    case Marketer: return QStringLiteral("Маркетолог");
    case Copywriter: return QStringLiteral("Копирайтер");
    case Unspecified: return QStringLiteral("Не указана");
    }
    return QStringLiteral("Не указана");
}

// Возвращает текстовое представление типа услуги.
inline QString serviceTypeText(const Service& service)
{
    const std::string_view type = service.getType();
    if (type == "DesignService") return QStringLiteral("Дизайн");
    if (type == "CopywritingService") return QStringLiteral("Копирайтинг");
    if (type == "PromotionService") return QStringLiteral("Продвижение");
    return fromUtf8(type);
}

inline constexpr int TableSortRole = Qt::UserRole + 1;

class SortableTableWidgetItem final : public QTableWidgetItem
{
public:
    using QTableWidgetItem::QTableWidgetItem;

    // Qt выполняет пользовательскую сортировку QTableWidget через виртуальный operator<.
    // Заменить его на operator<=> нельзя: это не переопределит интерфейс QTableWidgetItem.
    // Сравнивает объекты по значению сортировочного ключа или их основных полей.
    bool operator<(const QTableWidgetItem& other) const override // NOSONAR
    {
        const QVariant left = data(TableSortRole);
        const QVariant right = other.data(TableSortRole);
        if (!left.isValid() || !right.isValid())
            return QString::localeAwareCompare(text(), other.text()) < 0;

        const int leftType = left.metaType().id();
        const int rightType = right.metaType().id();
        if (leftType == QMetaType::QDate && rightType == QMetaType::QDate)
            return left.toDate() < right.toDate();

        const bool leftNumeric = leftType == QMetaType::Int || leftType == QMetaType::LongLong ||
                                 leftType == QMetaType::UInt || leftType == QMetaType::ULongLong ||
                                 leftType == QMetaType::Double || leftType == QMetaType::Float;
        if (const bool rightNumeric = rightType == QMetaType::Int || rightType == QMetaType::LongLong ||
                                     rightType == QMetaType::UInt || rightType == QMetaType::ULongLong ||
                                     rightType == QMetaType::Double || rightType == QMetaType::Float;
            leftNumeric && rightNumeric)
        {
            return left.toDouble() < right.toDouble();
        }

        return QString::localeAwareCompare(left.toString(), right.toString()) < 0;
    }
};

class TableRefreshGuard final
{
private:
    QTableWidget* table{};
    bool sortingWasEnabled{};
    int sortColumn{-1};
    Qt::SortOrder sortOrder{Qt::AscendingOrder};

public:
    // Временно отключает сортировку таблицы на время обновления и восстанавливает её после завершения операции.
    explicit TableRefreshGuard(QTableWidget* tableWidget) noexcept
        : table(tableWidget),
          sortingWasEnabled(tableWidget && tableWidget->isSortingEnabled())
    {
        if (!table)
            return;
        sortColumn = table->horizontalHeader()->sortIndicatorSection();
        sortOrder = table->horizontalHeader()->sortIndicatorOrder();
        table->setSortingEnabled(false);
    }

    TableRefreshGuard(const TableRefreshGuard&) = delete;
    TableRefreshGuard& operator=(const TableRefreshGuard&) = delete;

    // Освобождает ресурсы объекта и выполняет необходимые завершающие действия.
    ~TableRefreshGuard() noexcept
    {
        if (!table)
            return;
        table->setSortingEnabled(sortingWasEnabled);
        if (sortingWasEnabled && sortColumn >= 0 && sortColumn < table->columnCount())
            table->sortItems(sortColumn, sortOrder);
    }
};

// Устанавливает или изменяет значение: ячейка.
inline void setCell(QTableWidget* table,
                    int row,
                    int column,
                    const QString& text,
                    int id = -1,
                    const QVariant& sortKey = QVariant())
{
    auto item = std::make_unique<SortableTableWidgetItem>(text);
    if (column == 0 && id >= 0)
        item->setData(Qt::UserRole, id);
    item->setData(TableSortRole, sortKey.isValid() ? sortKey : QVariant(text));
    table->setItem(row, column, item.release());
}

// Применяет единое оформление к таблице агентства.
inline void applyAgencyTableStyle(QTableWidget* table)
{
    if (!table)
        return;

    table->setStyleSheet(QStringLiteral(R"(
        QTableWidget {
            background-color: #363b74;
            alternate-background-color: #41467e;
            color: #FFFFFF;
            gridline-color: #673888;
            border: 1px solid #8050A0;
            border-radius: 8px;
            selection-background-color: #ef4f91;
            selection-color: #FFFFFF;
        }
        QTableWidget::item {
            padding: 7px;
            border-bottom: 1px solid #4d1b7b;
        }
        QTableWidget::item:hover {
            background-color: #4d1b7b;
        }
        QTableWidget::item:selected {
            background-color: #ef4f91;
            color: #FFFFFF;
        }
        QHeaderView::section {
            background-color: #673888;
            color: #FFFFFF;
            padding: 9px 8px;
            border: none;
            border-right: 1px solid #8050A0;
            border-bottom: 1px solid #8050A0;
            font-weight: bold;
        }
        QTableCornerButton::section {
            background-color: #673888;
            border: 1px solid #8050A0;
        }
    )"));
    table->setShowGrid(true);
}

// Настраивает таблицу данных: заголовки, сортировку, выделение и отображение столбцов.
inline void prepareDataTable(QTableWidget* table)
{
    applyAgencyTableStyle(table);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setSortingEnabled(true);
    table->horizontalHeader()->setSectionsClickable(true);
    table->horizontalHeader()->setToolTip(QStringLiteral("Нажмите на заголовок столбца, чтобы отсортировать таблицу."));
    table->horizontalHeader()->setSortIndicatorShown(true);
    table->setToolTip(QStringLiteral("Для сортировки нажмите на заголовок нужного столбца."));
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    if (table->columnCount() > 0)
        table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
}
} // пространство имён MainWindowUtils

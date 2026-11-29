#include "../headers/mainwindow.h"
#include "../headers/agencySystem.h"
#include "../forms/ui_mainwindow.h"

#include <QAction>
#include <QFrame>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

#include <array>
#include <vector>

void MainWindow::setupWindow()
{
    setWindowTitle("Advertising Agency — Система управления агентством");
    setMinimumSize(1080, 680);
    resize(1320, 820);

    setStyleSheet(R"(
        QMainWindow, QWidget#centralwidget {
            background: #0b1120;
            color: #e5e7eb;
            font-family: "Segoe UI";
            font-size: 10pt;
        }
        QFrame#sidebar {
            background: #111827;
            border-right: 1px solid #263244;
        }
        QLabel#brandMark {
            background: #2563eb;
            color: white;
            border-radius: 10px;
            font-size: 16pt;
            font-weight: 700;
            min-width: 42px;
            max-width: 42px;
            min-height: 42px;
            max-height: 42px;
        }
        QLabel#brandTitle { color: #f9fafb; font-size: 12pt; font-weight: 700; }
        QLabel#brandSubtitle { color: #94a3b8; font-size: 8pt; }
        QLabel#navCaption { color: #64748b; font-size: 8pt; font-weight: 700; padding-left: 10px; }
        QPushButton#navButton {
            text-align: left;
            color: #aab6c8;
            background: transparent;
            border: none;
            border-radius: 8px;
            padding: 11px 12px;
            font-weight: 600;
        }
        QPushButton#navButton:hover { background: #1e293b; color: #f8fafc; }
        QPushButton#navButton:checked { background: #1d4ed8; color: white; }
        QLabel#pageTitle { color: #f8fafc; font-size: 22pt; font-weight: 700; }
        QLabel#pageSubtitle { color: #94a3b8; font-size: 9pt; }
        QPushButton#primaryButton {
            background: #2563eb;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 10px 16px;
            font-weight: 600;
        }
        QPushButton#primaryButton:hover { background: #1d4ed8; }
        QPushButton#primaryButton:disabled { background: #334155; color: #94a3b8; }
        QPushButton#secondaryButton {
            background: #1e293b;
            color: #dbeafe;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 9px 14px;
        }
        QPushButton#secondaryButton:hover { background: #26364c; }
        QPushButton#secondaryButton:disabled { color: #64748b; }
        QFrame#metricCard, QFrame#panel, QFrame#placeholderCard {
            background: #111c2e;
            border: 1px solid #26364b;
            border-radius: 12px;
        }
        QLabel#metricTitle { color: #94a3b8; font-size: 9pt; }
        QLabel#metricValue { color: #f8fafc; font-size: 24pt; font-weight: 700; }
        QLabel#panelTitle { color: #f1f5f9; font-size: 11pt; font-weight: 700; }
        QLineEdit {
            background: #111c2e;
            color: #f1f5f9;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 9px 11px;
            selection-background-color: #2563eb;
        }
        QLineEdit:focus { border: 1px solid #3b82f6; }
        QTableWidget {
            background: #111c2e;
            alternate-background-color: #142137;
            color: #e2e8f0;
            gridline-color: #26364b;
            border: 1px solid #26364b;
            border-radius: 8px;
            selection-background-color: #1d4ed8;
            selection-color: white;
        }
        QHeaderView::section {
            background: #1a2940;
            color: #aebbd0;
            border: none;
            border-bottom: 1px solid #334155;
            padding: 10px 8px;
            font-weight: 700;
        }
        QTableWidget::item { padding: 7px; }
        QStatusBar { background: #111827; color: #94a3b8; border-top: 1px solid #263244; }
        QMenuBar { background: #111827; color: #cbd5e1; }
        QMenuBar::item:selected, QMenu::item:selected { background: #1d4ed8; }
        QMenu { background: #111827; color: #e2e8f0; border: 1px solid #334155; }
        QDialog { background: #0f172a; color: #e2e8f0; }
        QMessageBox { background: #0f172a; }
    )");

    auto* centralWidget = ui->centralwidget;
    auto* rootLayout = new QHBoxLayout(centralWidget);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto* sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(238);
    auto* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(16, 22, 16, 18);
    sidebarLayout->setSpacing(8);

    auto* brandLayout = new QHBoxLayout;
    auto* brandMark = new QLabel("AA");
    brandMark->setObjectName("brandMark");
    brandMark->setAlignment(Qt::AlignCenter);

    auto* brandTextLayout = new QVBoxLayout;
    auto* brandTitle = new QLabel("AdAgency");
    brandTitle->setObjectName("brandTitle");
    auto* brandSubtitle = new QLabel("MANAGEMENT SYSTEM");
    brandSubtitle->setObjectName("brandSubtitle");
    brandTextLayout->addWidget(brandTitle);
    brandTextLayout->addWidget(brandSubtitle);
    brandLayout->addWidget(brandMark);
    brandLayout->addSpacing(10);
    brandLayout->addLayout(brandTextLayout);
    brandLayout->addStretch();
    sidebarLayout->addLayout(brandLayout);
    sidebarLayout->addSpacing(28);

    auto* navCaption = new QLabel("РАБОЧЕЕ ПРОСТРАНСТВО");
    navCaption->setObjectName("navCaption");
    sidebarLayout->addWidget(navCaption);

    auto* contentLayout = new QVBoxLayout;
    contentLayout->setContentsMargins(26, 22, 28, 22);
    contentLayout->setSpacing(18);

    pageTitle = new QLabel("Обзор");
    pageTitle->setObjectName("pageTitle");
    pageSubtitle = new QLabel("Сводная информация о работе рекламного агентства");
    pageSubtitle->setObjectName("pageSubtitle");

    auto* headingLayout = new QHBoxLayout;
    auto* headingTextLayout = new QVBoxLayout;
    headingTextLayout->setSpacing(4);
    headingTextLayout->addWidget(pageTitle);
    headingTextLayout->addWidget(pageSubtitle);

    auto* headingRightLayout = new QHBoxLayout;
    saveButton = new QPushButton("Сохранить данные");
    saveButton->setObjectName("primaryButton");
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveData);
    headingRightLayout->addWidget(saveButton);

    headingLayout->addLayout(headingTextLayout);
    headingLayout->addStretch();
    headingLayout->addLayout(headingRightLayout);
    contentLayout->addLayout(headingLayout);

    pages = new QStackedWidget;
    pages->addWidget(createDashboardPage());
    pages->addWidget(createClientsPage());
    pages->addWidget(createPlaceholderPage("Специалисты", "Управление сотрудниками и их специализациями будет подключено следующим этапом."));
    pages->addWidget(createPlaceholderPage("Рекламные кампании", "Создание кампаний, управление сроками и бюджетами будет подключено следующим этапом."));
    pages->addWidget(createPlaceholderPage("Проекты", "Управление проектами, услугами и назначением специалистов будет подключено следующим этапом."));
    pages->addWidget(createPlaceholderPage("Журнал событий", "Просмотр истории действий приложения будет подключён следующим этапом."));
    contentLayout->addWidget(pages, 1);

    const std::array<QString, 6> navNames = {
        "Обзор", "Клиенты", "Специалисты", "Кампании", "Проекты", "Журнал событий"
    };
    const std::array<QString, 6> navDescriptions = {
        "Сводная информация о работе рекламного агентства",
        "Управление клиентами рекламного агентства",
        "Управление специалистами и их специализациями",
        "Управление рекламными кампаниями и бюджетами",
        "Управление проектами и рекламными услугами",
        "История действий и событий приложения"
    };

    for (int i = 0; i < static_cast<int>(navNames.size()); ++i)
    {
        auto* button = new QPushButton(navNames[static_cast<std::size_t>(i)]);
        button->setObjectName("navButton");
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);
        navigationButtons.push_back(button);
        sidebarLayout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, i, navNames, navDescriptions]
        {
            showPage(i, navNames[static_cast<std::size_t>(i)], navDescriptions[static_cast<std::size_t>(i)]);
        });
    }

    sidebarLayout->addStretch();

    auto* workspacePanel = new QFrame;
    workspacePanel->setObjectName("panel");
    auto* workspaceLayout = new QVBoxLayout(workspacePanel);
    workspaceLayout->setContentsMargins(12, 12, 12, 12);
    auto* workspaceTitle = new QLabel("Локальное рабочее пространство");
    workspaceTitle->setWordWrap(true);
    workspaceTitle->setStyleSheet("font-weight: 600; color: #cbd5e1;");
    auto* workspaceSubtitle = new QLabel("Данные хранятся на этом компьютере");
    workspaceSubtitle->setWordWrap(true);
    workspaceSubtitle->setStyleSheet("color: #94a3b8; font-size: 8pt;");
    workspaceLayout->addWidget(workspaceTitle);
    workspaceLayout->addWidget(workspaceSubtitle);
    sidebarLayout->addWidget(workspacePanel);

    rootLayout->addWidget(sidebar);
    rootLayout->addLayout(contentLayout, 1);

    auto* fileMenu = menuBar()->addMenu("Файл");
    auto* saveAction = fileMenu->addAction("Сохранить данные");
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveData);
    fileMenu->addSeparator();
    auto* exitAction = fileMenu->addAction("Выход");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    statusBar()->showMessage("Готово");
    showPage(0, "Обзор", "Сводная информация о работе рекламного агентства");
}

QWidget* MainWindow::createPlaceholderPage(const QString& title, const QString& description)
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 0, 0);

    auto* card = new QFrame;
    card->setObjectName("placeholderCard");
    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(34, 34, 34, 34);
    cardLayout->setSpacing(12);

    auto* titleLabel = new QLabel(title);
    titleLabel->setStyleSheet("font-size: 16pt; font-weight: 700; color: #f8fafc;");
    auto* descriptionLabel = new QLabel(description);
    descriptionLabel->setWordWrap(true);
    descriptionLabel->setStyleSheet("color: #94a3b8;");
    auto* stateLabel = new QLabel("Раздел будет реализован следующим этапом разработки.");
    stateLabel->setStyleSheet("color: #60a5fa; font-weight: 600;");

    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(descriptionLabel);
    cardLayout->addSpacing(8);
    cardLayout->addWidget(stateLabel);
    cardLayout->addStretch();
    layout->addWidget(card);
    layout->addStretch();

    return page;
}

void MainWindow::showPage(int pageIndex, const QString& title, const QString& description)
{
    if (pageIndex < 0 || pageIndex >= pages->count())
        return;

    pages->setCurrentIndex(pageIndex);
    pageTitle->setText(title);
    pageSubtitle->setText(description);

    for (std::size_t i = 0; i < navigationButtons.size(); ++i)
        navigationButtons[i]->setChecked(static_cast<int>(i) == pageIndex);

    if (pageIndex == 1)
        refreshClientsTable();
}

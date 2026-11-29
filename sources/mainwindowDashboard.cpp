#include "../headers/mainwindow.h"
#include "../headers/agencySystem.h"
#include "../forms/ui_mainwindow.h"

#include <QFrame>
#include <QLabel>
#include <QHeaderView>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFont>
#include <QWidget>

static QString projectStatusToString(ProjectStatus status)
{
    switch (status)
    {
        case ProjectStatus::Planned:
            return "Запланирован";
        case ProjectStatus::InProgress:
            return "В работе";
        case ProjectStatus::Completed:
            return "Завершён";
        case ProjectStatus::Suspended:
            return "Приостановлен";
        default:
            return "Неизвестен";
    }
}

static QFrame* createMetricCard(const QString& title, QLabel*& valueLabel)
{
    auto* card = new QFrame;
    card->setObjectName("metricCard");

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(8);

    auto* titleLabel = new QLabel(title);
    titleLabel->setObjectName("metricTitle");

    valueLabel = new QLabel("0");
    valueLabel->setObjectName("metricValue");
    QFont valueFont = valueLabel->font();
    valueFont.setPointSize(24);
    valueFont.setBold(true);
    valueLabel->setFont(valueFont);

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);
    layout->addStretch();

    return card;
}

static QFrame* createPanel(const QString& title, QWidget* content)
{
    auto* panel = new QFrame;
    panel->setObjectName("panel");

    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(12);

    auto* titleLabel = new QLabel(title);
    titleLabel->setObjectName("panelTitle");
    layout->addWidget(titleLabel);
    layout->addWidget(content);

    return panel;
}

QWidget* MainWindow::createDashboardPage()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 0, 0);
    layout->setSpacing(18);

    auto* metricsLayout = new QGridLayout;
    metricsLayout->setHorizontalSpacing(14);
    metricsLayout->setVerticalSpacing(14);

    metricsLayout->addWidget(createMetricCard("Клиенты", metricValues[0]), 0, 0);
    metricsLayout->addWidget(createMetricCard("Специалисты", metricValues[1]), 0, 1);
    metricsLayout->addWidget(createMetricCard("Кампании", metricValues[2]), 0, 2);
    metricsLayout->addWidget(createMetricCard("Проекты", metricValues[3]), 0, 3);
    layout->addLayout(metricsLayout);

    auto* projectsContent = new QWidget;
    auto* projectsLayout = new QVBoxLayout(projectsContent);
    projectsLayout->setContentsMargins(0, 0, 0, 0);
    dashboardProjectsTable = new QTableWidget(0, 3);
    dashboardProjectsTable->setHorizontalHeaderLabels({"Проект", "Статус", "Плановое завершение"});
    dashboardProjectsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    dashboardProjectsTable->verticalHeader()->setVisible(false);
    dashboardProjectsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    dashboardProjectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    dashboardProjectsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    dashboardProjectsTable->setMinimumHeight(250);
    projectsLayout->addWidget(dashboardProjectsTable);
    layout->addWidget(createPanel("Последние проекты", projectsContent), 1);

    return page;
}

void MainWindow::refreshDashboard()
{
    if (!agencySystem)
        return;

    metricValues[0]->setText(QString::number(static_cast<qulonglong>(agencySystem->getClientManager().getClients().size())));
    metricValues[1]->setText(QString::number(static_cast<qulonglong>(agencySystem->getSpecialistManager().getSpecialists().size())));
    metricValues[2]->setText(QString::number(static_cast<qulonglong>(agencySystem->getCampaignManager().getCampaigns().size())));
    metricValues[3]->setText(QString::number(static_cast<qulonglong>(agencySystem->getProjectManager().getProjects().size())));

    const auto& projects = agencySystem->getProjectManager().getProjects();
    dashboardProjectsTable->setRowCount(0);

    for (const auto& project : projects)
    {
        const int row = dashboardProjectsTable->rowCount();
        dashboardProjectsTable->insertRow(row);
        dashboardProjectsTable->setItem(row, 0, new QTableWidgetItem(toQString(project.getName())));
        dashboardProjectsTable->setItem(row, 1, new QTableWidgetItem(projectStatusToString(project.getStatus())));
        const Date& deadline = project.getPlannedEndDate();
        const QString dateText = QString("%1.%2.%3")
            .arg(deadline.getDay(), 2, 10, QChar('0'))
            .arg(deadline.getMonth(), 2, 10, QChar('0'))
            .arg(deadline.getYear(), 4, 10, QChar('0'));
        dashboardProjectsTable->setItem(row, 2, new QTableWidgetItem(dateText));
    }
}

#include "../headers/mainwindow.h"
#include "../forms/ui_mainwindow.h"

#include <QHeaderView>
#include <QPushButton>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(std::make_unique<Ui::MainWindow>())
{
    ui->setupUi(this);

    ui->recentProjectsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->clientsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    for (int column = 1; column < ui->clientsTable->columnCount(); ++column)
        ui->clientsTable->horizontalHeader()->setSectionResizeMode(column, QHeaderView::Stretch);


    ui->specialistsTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    ui->specialistsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    for (int column = 1; column < ui->specialistsTable->columnCount(); ++column)
        ui->specialistsTable->horizontalHeader()->setSectionResizeMode(column, QHeaderView::Stretch);


    ui->campaignsTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    ui->campaignsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    for (int column = 1; column < ui->specialistsTable->columnCount(); ++column)
        ui->campaignsTable->horizontalHeader()->setSectionResizeMode(column, QHeaderView::Stretch);

    ui->projectsTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    ui->projectsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    for (int column = 1; column < ui->specialistsTable->columnCount(); ++column)
        ui->projectsTable->horizontalHeader()->setSectionResizeMode(column, QHeaderView::Stretch);

    // Функция переключения страниц и изменения заголовка
    auto navigateTo = [this](QWidget* page, const QString& title)
    {
        ui->contentStack->setCurrentWidget(page);
        ui->pageTitleLabel->setText(title);
    };

    // Главная
    connect(ui->dashboardButton, &QPushButton::clicked,
            this, [this, navigateTo]()
            {
                navigateTo(ui->dashboardPage, "Главная");
            });

    // Клиенты
    connect(ui->clientsButton, &QPushButton::clicked,
            this, [this, navigateTo]()
            {
                navigateTo(ui->clientsPage, "Клиенты");
            });

    // Специалисты
    connect(ui->specialistsButton, &QPushButton::clicked,
            this, [this, navigateTo]()
            {
                navigateTo(ui->specialistsPage, "Специалисты");
            });

    // Кампании
    connect(ui->campaignsButton, &QPushButton::clicked,
            this, [this, navigateTo]()
            {
                navigateTo(ui->campaignsPage, "Кампании");
            });

    // Проекты
    connect(ui->projectsButton, &QPushButton::clicked,
            this, [this, navigateTo]()
            {
                navigateTo(ui->projectsPage, "Проекты");
            });

    // При запуске открываем главную страницу
    navigateTo(ui->dashboardPage, "Главная");
}

MainWindow::~MainWindow() = default;

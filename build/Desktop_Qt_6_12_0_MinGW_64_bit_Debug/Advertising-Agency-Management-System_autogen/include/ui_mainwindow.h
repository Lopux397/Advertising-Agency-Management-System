/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QWidget *left;
    QVBoxLayout *verticalLayout;
    QLabel *agencyTitleLabel;
    QPushButton *dashboardButton;
    QPushButton *clientsButton;
    QPushButton *specialistsButton;
    QPushButton *campaignsButton;
    QPushButton *projectsButton;
    QSpacerItem *verticalSpacer;
    QWidget *central;
    QVBoxLayout *verticalLayout_2;
    QWidget *topBar;
    QHBoxLayout *horizontalLayout_2;
    QLabel *pageTitleLabel;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton;
    QStackedWidget *contentStack;
    QWidget *dashboardPage;
    QVBoxLayout *verticalLayout_3;
    QWidget *dashboardCards;
    QGridLayout *gridLayout;
    QFrame *clientsCard;
    QVBoxLayout *verticalLayout_6;
    QLabel *clientsCountLabel;
    QLabel *clientsTitleLabel;
    QFrame *projectsCard;
    QVBoxLayout *verticalLayout_5;
    QLabel *projectsCountLabel;
    QLabel *projectsTitleLabel;
    QFrame *specialistsCard;
    QVBoxLayout *verticalLayout_4;
    QLabel *specialistsCountLabel;
    QLabel *specialistsTitleLabel;
    QFrame *campaignsCard;
    QVBoxLayout *verticalLayout_7;
    QLabel *campaignsCountLabel;
    QLabel *campaignsTitleLabel;
    QWidget *recentProjectsPanel;
    QVBoxLayout *verticalLayout_8;
    QLabel *recentProjectsTitleLabel;
    QTableWidget *recentProjectsTable;
    QWidget *clientsPage;
    QVBoxLayout *verticalLayout_9;
    QWidget *clientsToolbar;
    QGridLayout *gridLayout_2;
    QLabel *clientsPageTitleLabel;
    QPushButton *addClientButton;
    QSpacerItem *horizontalSpacer_2;
    QLineEdit *clientsSearchEdit;
    QPushButton *editClientButton;
    QPushButton *removeClientButton;
    QTableWidget *clientsTable;
    QWidget *specialistsPage;
    QVBoxLayout *verticalLayout_10;
    QWidget *specialistsToolbar;
    QGridLayout *gridLayout_3;
    QLabel *specialistsPageTitleLabel;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *addSpecialistsButton;
    QLineEdit *specialistsSearchEdit;
    QPushButton *editSpecialistButton;
    QPushButton *removeSpecialistButton;
    QTableWidget *specialistsTable;
    QWidget *campaignsPage;
    QVBoxLayout *verticalLayout_11;
    QWidget *campaignsToolbar;
    QGridLayout *gridLayout_4;
    QLabel *campaignsPageTitleLabel;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *addCampaignsButton;
    QLineEdit *campaignsSearchEdit;
    QPushButton *addCampaignExpenseButton;
    QPushButton *editCampaignButton;
    QPushButton *removeCampaignButton;
    QTableWidget *campaignsTable;
    QWidget *projectsPage;
    QVBoxLayout *verticalLayout_12;
    QWidget *projectsToolbar;
    QGridLayout *gridLayout_5;
    QLabel *projectsPageTitleLabel;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *addProjectButton;
    QLineEdit *projectsSearchEdit;
    QPushButton *editProjectButton;
    QPushButton *removeProjectButton;
    QTableWidget *projectsTable;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        MainWindow->setMinimumSize(QSize(0, 220));
        MainWindow->setAutoFillBackground(false);
        MainWindow->setStyleSheet(QString::fromUtf8("QWidget#centralwidget {\n"
"    background-color: #363b74;\n"
"}\n"
"\n"
"QWidget#left {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #673888;\n"
"    border-radius: 14px;\n"
"}\n"
"\n"
"QWidget#left QLabel#agencyTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"}\n"
"\n"
"QWidget#left QPushButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 6px;\n"
"    padding: 6px 8px;\n"
"    min-height: 34px;\n"
"    max-height: 38px;\n"
"    font-size: 10pt;\n"
"    font-weight: normal;\n"
"}\n"
"\n"
"QWidget#left QPushButton:hover {\n"
"    background-color: #8050A0;\n"
"    border: 1px solid #c79dd7;\n"
"}\n"
"\n"
"QWidget#left QPushButton:pressed {\n"
"    background-color: #ef4f91;\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QWidget#topBar {\n"
"    background-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 10px;\n"
"}\n"
"\n"
"QStackedWidget#con"
                        "tentStack {\n"
"    background-color: #363b74;\n"
"    border: none;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable::item {\n"
"    padding: 8px;\n"
"    border-bottom: 1px solid #4d1b7b;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable::item:hover {\n"
"    background-color: #4d1b7b;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable QHeaderView::section {\n"
"    background-color: #4d1b7b;\n"
"    color: #FFFFFF;\n"
"    padding: 10px 8px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    border-bottom: 1px solid #8050A0;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QWidget#recentProjectsPanel {\n"
"    background-color: #4d1b7b;\n"
"    border: "
                        "1px solid #673888;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"QLabel#recentProjectsTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"    padding: 4px 0px 8px 2px;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable::item {\n"
"    padding: 8px;\n"
"    border-bottom: 1px solid #673888;\n"
"}\n"
"\n"
"QTableWidget#recentProjectsTable QHeaderView::section {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    padding: 10px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QWidget#dashboardCards {\n"
""
                        "    background-color: #4d1b7b;\n"
"    border: 1px solid #673888;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"QLabel#clientsPageTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"    padding: 4px 0px;\n"
"}\n"
"\n"
"QLineEdit#clientsSearchEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 8px 12px;\n"
"    font-size: 10pt;\n"
"    min-height: 22px;\n"
"}\n"
"\n"
"QLineEdit#clientsSearchEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QPushButton#addClientButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 7px;\n"
"    padding: 8px 16px;\n"
"    min-height: 32px;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addClientButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addClientButton:pr"
                        "essed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"QTableWidget#clientsTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QTableWidget#clientsTable::item {\n"
"    padding: 8px;\n"
"    border-bottom: 1px solid #673888;\n"
"}\n"
"\n"
"QTableWidget#clientsTable QHeaderView::section {\n"
"    background-color: #4d1b7b;\n"
"    color: #FFFFFF;\n"
"    padding: 10px 8px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    border-bottom: 1px solid #8050A0;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QWidget#clientsPage {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #673888;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*          \320\241\320\242\320\240\320"
                        "\220\320\235\320\230\320\246\320\220 \320\241\320\237\320\225\320\246\320\230\320\220\320\233\320\230\320\241\320\242\320\236\320\222            */\n"
"/* ========================================= */\n"
"\n"
"/* \320\236\321\201\320\275\320\276\320\262\320\275\320\260\321\217 \320\277\320\260\320\275\320\265\320\273\321\214 */\n"
"QWidget#specialistsPage {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #673888;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"/* \320\222\320\265\321\200\321\205\320\275\321\217\321\217 \320\277\320\260\320\275\320\265\320\273\321\214 */\n"
"QWidget#specialistsToolbar {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 */\n"
"QLabel#specialistsPageTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"    padding: 4px 0px;\n"
"}\n"
"\n"
"/* ================================"
                        "========= */\n"
"/*                \320\237\320\236\320\230\320\241\320\232                      */\n"
"/* ========================================= */\n"
"\n"
"QLineEdit#specialistsSearchEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 8px 12px;\n"
"    min-height: 22px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QLineEdit#specialistsSearchEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QLineEdit#specialistsSearchEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*          \320\232\320\235\320\236\320\237\320\232\320\220 \320\224\320\236\320\221\320\220\320\222\320\233\320\225\320\235\320\230\320\257                */\n"
"/* ========================================= */\n"
"\n"
"QPushButton#addSpecialistsButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 7px;\n"
"    padding: 8"
                        "px 16px;\n"
"    min-height: 32px;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addSpecialistsButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addSpecialistsButton:pressed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                 \320\242\320\220\320\221\320\233\320\230\320\246\320\220                   */\n"
"/* ========================================= */\n"
"\n"
"QTableWidget#specialistsTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\241\320\276\320\264\320\265\321\200\320\266\320\270\320\274\320\276\320\265 \321\217\321\207\320\265\320\265\320\272 */\n"
"QTableWidget#specialistsTable::item {\n"
"    padding: 8px;\n"
"    bor"
                        "der-bottom: 1px solid #673888;\n"
"}\n"
"\n"
"/* \320\222\321\213\320\264\320\265\320\273\320\265\320\275\320\275\320\260\321\217 \321\201\321\202\321\200\320\276\320\272\320\260 */\n"
"QTableWidget#specialistsTable::item:selected {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\272\320\270 \321\201\321\202\320\276\320\273\320\261\321\206\320\276\320\262 */\n"
"QTableWidget#specialistsTable QHeaderView::section {\n"
"    background-color: #4d1b7b;\n"
"    color: #FFFFFF;\n"
"    padding: 10px 8px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    border-bottom: 1px solid #8050A0;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\272\320\270 \321\201\321\202\321\200\320\276\320\272 */\n"
"QTableWidget#specialistsTable QHeaderView {\n"
"    background-color: #4d1b7b;\n"
"    border: none;\n"
"}\n"
"\n"
"/* ================"
                        "========================= */\n"
"/*             \320\241\320\242\320\240\320\220\320\235\320\230\320\246\320\220 \320\232\320\220\320\234\320\237\320\220\320\235\320\230\320\231             */\n"
"/* ========================================= */\n"
"\n"
"/* \320\236\321\201\320\275\320\276\320\262\320\275\320\260\321\217 \320\277\320\260\320\275\320\265\320\273\321\214 */\n"
"QWidget#campaignsPage {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #673888;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"/* \320\222\320\265\321\200\321\205\320\275\321\217\321\217 \320\277\320\260\320\275\320\265\320\273\321\214 */\n"
"QWidget#campaignsToolbar {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 */\n"
"QLabel#campaignsPageTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"    padding: 4px 0px;\n"
"}\n"
"\n"
""
                        "/* ========================================= */\n"
"/*                  \320\237\320\236\320\230\320\241\320\232                    */\n"
"/* ========================================= */\n"
"\n"
"QLineEdit#campaignsSearchEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 8px 12px;\n"
"    min-height: 22px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QLineEdit#campaignsSearchEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QLineEdit#campaignsSearchEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*              \320\232\320\235\320\236\320\237\320\232\320\220 \320\224\320\236\320\221\320\220\320\222\320\233\320\225\320\235\320\230\320\257            */\n"
"/* ========================================= */\n"
"\n"
"QPushButton#addCampaignsButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radi"
                        "us: 7px;\n"
"    padding: 8px 16px;\n"
"    min-height: 32px;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addCampaignsButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addCampaignsButton:pressed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                  \320\242\320\220\320\221\320\233\320\230\320\246\320\220                  */\n"
"/* ========================================= */\n"
"\n"
"QTableWidget#campaignsTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\241\320\276\320\264\320\265\321\200\320\266\320\270\320\274\320\276\320\265 \321\217\321\207\320\265\320\265\320\272 */\n"
"QTableWidget#campaignsTable::item {\n"
"    paddin"
                        "g: 8px;\n"
"    border-bottom: 1px solid #673888;\n"
"}\n"
"\n"
"/* \320\222\321\213\320\264\320\265\320\273\320\265\320\275\320\275\320\260\321\217 \321\201\321\202\321\200\320\276\320\272\320\260 */\n"
"QTableWidget#campaignsTable::item:selected {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\272\320\270 \321\201\321\202\320\276\320\273\320\261\321\206\320\276\320\262 */\n"
"QTableWidget#campaignsTable QHeaderView::section {\n"
"    background-color: #4d1b7b;\n"
"    color: #FFFFFF;\n"
"    padding: 10px 8px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    border-bottom: 1px solid #8050A0;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 \321\202\320\260\320\261\320\273\320\270\321\206\321\213 */\n"
"QTableWidget#campaignsTable QHeaderView {\n"
"    background-color: #4d1b7b;\n"
"    border: none;\n"
"}"
                        "\n"
"\n"
"/* ========================================= */\n"
"/*              \320\241\320\242\320\240\320\220\320\235\320\230\320\246\320\220 \320\237\320\240\320\236\320\225\320\232\320\242\320\236\320\222            */\n"
"/* ========================================= */\n"
"\n"
"/* \320\236\321\201\320\275\320\276\320\262\320\275\320\260\321\217 \320\277\320\260\320\275\320\265\320\273\321\214 */\n"
"QWidget#projectsPage {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #673888;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"/* \320\222\320\265\321\200\321\205\320\275\321\217\321\217 \320\277\320\260\320\275\320\265\320\273\321\214 */\n"
"QWidget#projectsToolbar {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 */\n"
"QLabel#projectsPageTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"    pad"
                        "ding: 4px 0px;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                  \320\237\320\236\320\230\320\241\320\232                    */\n"
"/* ========================================= */\n"
"\n"
"QLineEdit#projectsSearchEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 8px 12px;\n"
"    min-height: 22px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QLineEdit#projectsSearchEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QLineEdit#projectsSearchEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*              \320\232\320\235\320\236\320\237\320\232\320\220 \320\224\320\236\320\221\320\220\320\222\320\233\320\225\320\235\320\230\320\257            */\n"
"/* ========================================= */\n"
"\n"
"QPushButton#addProjectButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: "
                        "none;\n"
"    border-radius: 7px;\n"
"    padding: 8px 16px;\n"
"    min-height: 32px;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addProjectButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addProjectButton:pressed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                  \320\242\320\220\320\221\320\233\320\230\320\246\320\220                  */\n"
"/* ========================================= */\n"
"\n"
"QTableWidget#projectsTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\241\320\276\320\264\320\265\321\200\320\266\320\270\320\274\320\276\320\265 \321\217\321\207\320\265\320\265\320\272 */\n"
"QTableWidget#projectsTable::it"
                        "em {\n"
"    padding: 8px;\n"
"    border-bottom: 1px solid #673888;\n"
"}\n"
"\n"
"/* \320\222\321\213\320\264\320\265\320\273\320\265\320\275\320\275\320\260\321\217 \321\201\321\202\321\200\320\276\320\272\320\260 */\n"
"QTableWidget#projectsTable::item:selected {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\272\320\270 \321\201\321\202\320\276\320\273\320\261\321\206\320\276\320\262 */\n"
"QTableWidget#projectsTable QHeaderView::section {\n"
"    background-color: #4d1b7b;\n"
"    color: #FFFFFF;\n"
"    padding: 10px 8px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    border-bottom: 1px solid #8050A0;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 \321\202\320\260\320\261\320\273\320\270\321\206\321\213 */\n"
"QTableWidget#projectsTable QHeaderView {\n"
"    background-color: #4d1b7b;\n"
"    bor"
                        "der: none;\n"
"}\n"
"\n"
"/* \320\224\320\270\320\260\320\273\320\276\320\263\320\276\320\262\321\213\320\265 \320\276\320\277\320\265\321\200\320\260\321\206\320\270\320\270 \320\275\320\260 \321\201\321\202\321\200\320\260\320\275\320\270\321\206\320\260\321\205 */\n"
"QPushButton#editClientButton,\n"
"QPushButton#removeClientButton,\n"
"QPushButton#editSpecialistButton,\n"
"QPushButton#removeSpecialistButton,\n"
"QPushButton#editCampaignButton,\n"
"QPushButton#removeCampaignButton,\n"
"QPushButton#addCampaignExpenseButton,\n"
"QPushButton#editProjectButton,\n"
"QPushButton#removeProjectButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px 10px;\n"
"    min-height: 32px;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QPushButton#editClientButton:hover,\n"
"QPushButton#removeClientButton:hover,\n"
"QPushButton#editSpecialistButton:hover,\n"
"QPushButton#removeSpecialistButton:hover,\n"
"QPushButton#editCampaignButton:hov"
                        "er,\n"
"QPushButton#removeCampaignButton:hover,\n"
"QPushButton#addCampaignExpenseButton:hover,\n"
"QPushButton#editProjectButton:hover,\n"
"QPushButton#removeProjectButton:hover {\n"
"    background-color: #8050A0;\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QPushButton#editClientButton:pressed,\n"
"QPushButton#removeClientButton:pressed,\n"
"QPushButton#editSpecialistButton:pressed,\n"
"QPushButton#removeSpecialistButton:pressed,\n"
"QPushButton#editCampaignButton:pressed,\n"
"QPushButton#removeCampaignButton:pressed,\n"
"QPushButton#addCampaignExpenseButton:pressed,\n"
"QPushButton#editProjectButton:pressed,\n"
"QPushButton#removeProjectButton:pressed {\n"
"    background-color: #4d1b7b;\n"
"}\n"
"\n"
"QPushButton#editClientButton:disabled,\n"
"QPushButton#removeClientButton:disabled,\n"
"QPushButton#editSpecialistButton:disabled,\n"
"QPushButton#removeSpecialistButton:disabled,\n"
"QPushButton#editCampaignButton:disabled,\n"
"QPushButton#removeCampaignButton:disabled,\n"
"QPushButton#addCampaignExpen"
                        "seButton:disabled,\n"
"QPushButton#editProjectButton:disabled,\n"
"QPushButton#removeProjectButton:disabled {\n"
"    color: #a9a4b4;\n"
"    background-color: #4b4167;\n"
"    border-color: #625078;\n"
"}\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(centralwidget->sizePolicy().hasHeightForWidth());
        centralwidget->setSizePolicy(sizePolicy1);
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName("horizontalLayout");
        left = new QWidget(centralwidget);
        left->setObjectName("left");
        sizePolicy.setHeightForWidth(left->sizePolicy().hasHeightForWidth());
        left->setSizePolicy(sizePolicy);
        left->setMinimumSize(QSize(200, 0));
        left->setMaximumSize(QSize(230, 16777215));
        left->setStyleSheet(QString::fromUtf8(""));
        verticalLayout = new QVBoxLayout(left);
        verticalLayout->setSpacing(8);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 12, 12, 12);
        agencyTitleLabel = new QLabel(left);
        agencyTitleLabel->setObjectName("agencyTitleLabel");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(agencyTitleLabel->sizePolicy().hasHeightForWidth());
        agencyTitleLabel->setSizePolicy(sizePolicy2);
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        agencyTitleLabel->setFont(font);
        agencyTitleLabel->setStyleSheet(QString::fromUtf8(""));
        agencyTitleLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        agencyTitleLabel->setWordWrap(false);

        verticalLayout->addWidget(agencyTitleLabel);

        dashboardButton = new QPushButton(left);
        dashboardButton->setObjectName("dashboardButton");

        verticalLayout->addWidget(dashboardButton);

        clientsButton = new QPushButton(left);
        clientsButton->setObjectName("clientsButton");

        verticalLayout->addWidget(clientsButton);

        specialistsButton = new QPushButton(left);
        specialistsButton->setObjectName("specialistsButton");

        verticalLayout->addWidget(specialistsButton);

        campaignsButton = new QPushButton(left);
        campaignsButton->setObjectName("campaignsButton");

        verticalLayout->addWidget(campaignsButton);

        projectsButton = new QPushButton(left);
        projectsButton->setObjectName("projectsButton");

        verticalLayout->addWidget(projectsButton);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(left);

        central = new QWidget(centralwidget);
        central->setObjectName("central");
        sizePolicy1.setHeightForWidth(central->sizePolicy().hasHeightForWidth());
        central->setSizePolicy(sizePolicy1);
        central->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_2 = new QVBoxLayout(central);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(-1, 1, -1, -1);
        topBar = new QWidget(central);
        topBar->setObjectName("topBar");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(topBar->sizePolicy().hasHeightForWidth());
        topBar->setSizePolicy(sizePolicy3);
        topBar->setMinimumSize(QSize(0, 65));
        topBar->setMaximumSize(QSize(16777215, 65));
        topBar->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout_2 = new QHBoxLayout(topBar);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        pageTitleLabel = new QLabel(topBar);
        pageTitleLabel->setObjectName("pageTitleLabel");
        QFont font1;
        font1.setPointSize(18);
        font1.setBold(true);
        pageTitleLabel->setFont(font1);
        pageTitleLabel->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    padding-bottom: 4px;\n"
"}"));

        horizontalLayout_2->addWidget(pageTitleLabel, 0, Qt::AlignmentFlag::AlignVCenter);

        horizontalSpacer = new QSpacerItem(252, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        pushButton = new QPushButton(topBar);
        pushButton->setObjectName("pushButton");
        pushButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 8px 18px;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #b8326b;\n"
"}"));

        horizontalLayout_2->addWidget(pushButton);


        verticalLayout_2->addWidget(topBar);

        contentStack = new QStackedWidget(central);
        contentStack->setObjectName("contentStack");
        sizePolicy1.setHeightForWidth(contentStack->sizePolicy().hasHeightForWidth());
        contentStack->setSizePolicy(sizePolicy1);
        dashboardPage = new QWidget();
        dashboardPage->setObjectName("dashboardPage");
        verticalLayout_3 = new QVBoxLayout(dashboardPage);
        verticalLayout_3->setObjectName("verticalLayout_3");
        dashboardCards = new QWidget(dashboardPage);
        dashboardCards->setObjectName("dashboardCards");
        dashboardCards->setStyleSheet(QString::fromUtf8("QFrame#clientsCard,\n"
"QFrame#specialistsCard,\n"
"QFrame#campaignsCard,\n"
"QFrame#projectsCard {\n"
"    background-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"QFrame#clientsCard QLabel,\n"
"QFrame#specialistsCard QLabel,\n"
"QFrame#campaignsCard QLabel,\n"
"QFrame#projectsCard QLabel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"QLabel#clientsCountLabel,\n"
"QLabel#specialistsCountLabel,\n"
"QLabel#campaignsCountLabel,\n"
"QLabel#projectsCountLabel {\n"
"    color: #FFFFFF;\n"
"    font-size: 22pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#clientsTitleLabel,\n"
"QLabel#specialistsTitleLabel,\n"
"QLabel#campaignsTitleLabel,\n"
"QLabel#projectsTitleLabel {\n"
"    color: #c79dd7;\n"
"    font-size: 10pt;\n"
"}"));
        gridLayout = new QGridLayout(dashboardCards);
        gridLayout->setObjectName("gridLayout");
        clientsCard = new QFrame(dashboardCards);
        clientsCard->setObjectName("clientsCard");
        clientsCard->setFrameShape(QFrame::Shape::StyledPanel);
        clientsCard->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_6 = new QVBoxLayout(clientsCard);
        verticalLayout_6->setSpacing(3);
        verticalLayout_6->setObjectName("verticalLayout_6");
        verticalLayout_6->setContentsMargins(14, 14, 14, 14);
        clientsCountLabel = new QLabel(clientsCard);
        clientsCountLabel->setObjectName("clientsCountLabel");
        sizePolicy2.setHeightForWidth(clientsCountLabel->sizePolicy().hasHeightForWidth());
        clientsCountLabel->setSizePolicy(sizePolicy2);
        QFont font2;
        font2.setPointSize(22);
        font2.setBold(true);
        clientsCountLabel->setFont(font2);
        clientsCountLabel->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));

        verticalLayout_6->addWidget(clientsCountLabel);

        clientsTitleLabel = new QLabel(clientsCard);
        clientsTitleLabel->setObjectName("clientsTitleLabel");
        sizePolicy2.setHeightForWidth(clientsTitleLabel->sizePolicy().hasHeightForWidth());
        clientsTitleLabel->setSizePolicy(sizePolicy2);
        QFont font3;
        font3.setPointSize(10);
        clientsTitleLabel->setFont(font3);
        clientsTitleLabel->setStyleSheet(QString::fromUtf8("color: #c79dd7;\n"
"background-color: transparent;"));

        verticalLayout_6->addWidget(clientsTitleLabel);


        gridLayout->addWidget(clientsCard, 0, 0, 1, 1);

        projectsCard = new QFrame(dashboardCards);
        projectsCard->setObjectName("projectsCard");
        projectsCard->setFrameShape(QFrame::Shape::StyledPanel);
        projectsCard->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_5 = new QVBoxLayout(projectsCard);
        verticalLayout_5->setSpacing(3);
        verticalLayout_5->setObjectName("verticalLayout_5");
        verticalLayout_5->setContentsMargins(14, 14, 14, 14);
        projectsCountLabel = new QLabel(projectsCard);
        projectsCountLabel->setObjectName("projectsCountLabel");
        sizePolicy2.setHeightForWidth(projectsCountLabel->sizePolicy().hasHeightForWidth());
        projectsCountLabel->setSizePolicy(sizePolicy2);
        projectsCountLabel->setFont(font2);
        projectsCountLabel->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));

        verticalLayout_5->addWidget(projectsCountLabel);

        projectsTitleLabel = new QLabel(projectsCard);
        projectsTitleLabel->setObjectName("projectsTitleLabel");
        sizePolicy2.setHeightForWidth(projectsTitleLabel->sizePolicy().hasHeightForWidth());
        projectsTitleLabel->setSizePolicy(sizePolicy2);
        projectsTitleLabel->setFont(font3);
        projectsTitleLabel->setStyleSheet(QString::fromUtf8("color: #c79dd7;\n"
"background-color: transparent;"));

        verticalLayout_5->addWidget(projectsTitleLabel);


        gridLayout->addWidget(projectsCard, 0, 1, 1, 1);

        specialistsCard = new QFrame(dashboardCards);
        specialistsCard->setObjectName("specialistsCard");
        specialistsCard->setFrameShape(QFrame::Shape::StyledPanel);
        specialistsCard->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_4 = new QVBoxLayout(specialistsCard);
        verticalLayout_4->setSpacing(3);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(14, 14, 14, 14);
        specialistsCountLabel = new QLabel(specialistsCard);
        specialistsCountLabel->setObjectName("specialistsCountLabel");
        sizePolicy2.setHeightForWidth(specialistsCountLabel->sizePolicy().hasHeightForWidth());
        specialistsCountLabel->setSizePolicy(sizePolicy2);
        specialistsCountLabel->setFont(font2);
        specialistsCountLabel->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));

        verticalLayout_4->addWidget(specialistsCountLabel);

        specialistsTitleLabel = new QLabel(specialistsCard);
        specialistsTitleLabel->setObjectName("specialistsTitleLabel");
        sizePolicy2.setHeightForWidth(specialistsTitleLabel->sizePolicy().hasHeightForWidth());
        specialistsTitleLabel->setSizePolicy(sizePolicy2);
        specialistsTitleLabel->setFont(font3);
        specialistsTitleLabel->setStyleSheet(QString::fromUtf8("color: #c79dd7;\n"
"background-color: transparent;"));

        verticalLayout_4->addWidget(specialistsTitleLabel);


        gridLayout->addWidget(specialistsCard, 1, 0, 1, 1);

        campaignsCard = new QFrame(dashboardCards);
        campaignsCard->setObjectName("campaignsCard");
        campaignsCard->setFrameShape(QFrame::Shape::StyledPanel);
        campaignsCard->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_7 = new QVBoxLayout(campaignsCard);
        verticalLayout_7->setSpacing(3);
        verticalLayout_7->setObjectName("verticalLayout_7");
        verticalLayout_7->setContentsMargins(14, 14, 14, 14);
        campaignsCountLabel = new QLabel(campaignsCard);
        campaignsCountLabel->setObjectName("campaignsCountLabel");
        sizePolicy2.setHeightForWidth(campaignsCountLabel->sizePolicy().hasHeightForWidth());
        campaignsCountLabel->setSizePolicy(sizePolicy2);
        campaignsCountLabel->setFont(font2);
        campaignsCountLabel->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));

        verticalLayout_7->addWidget(campaignsCountLabel);

        campaignsTitleLabel = new QLabel(campaignsCard);
        campaignsTitleLabel->setObjectName("campaignsTitleLabel");
        sizePolicy2.setHeightForWidth(campaignsTitleLabel->sizePolicy().hasHeightForWidth());
        campaignsTitleLabel->setSizePolicy(sizePolicy2);
        campaignsTitleLabel->setFont(font3);
        campaignsTitleLabel->setStyleSheet(QString::fromUtf8("color: #c79dd7;\n"
"background-color: transparent;"));

        verticalLayout_7->addWidget(campaignsTitleLabel);


        gridLayout->addWidget(campaignsCard, 1, 1, 1, 1);


        verticalLayout_3->addWidget(dashboardCards);

        recentProjectsPanel = new QWidget(dashboardPage);
        recentProjectsPanel->setObjectName("recentProjectsPanel");
        sizePolicy.setHeightForWidth(recentProjectsPanel->sizePolicy().hasHeightForWidth());
        recentProjectsPanel->setSizePolicy(sizePolicy);
        recentProjectsPanel->setMinimumSize(QSize(0, 220));
        verticalLayout_8 = new QVBoxLayout(recentProjectsPanel);
        verticalLayout_8->setObjectName("verticalLayout_8");
        recentProjectsTitleLabel = new QLabel(recentProjectsPanel);
        recentProjectsTitleLabel->setObjectName("recentProjectsTitleLabel");

        verticalLayout_8->addWidget(recentProjectsTitleLabel);

        recentProjectsTable = new QTableWidget(recentProjectsPanel);
        if (recentProjectsTable->columnCount() < 4)
            recentProjectsTable->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        recentProjectsTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        recentProjectsTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        recentProjectsTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QFont font4;
        font4.setPointSize(9);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        __qtablewidgetitem3->setFont(font4);
        recentProjectsTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        recentProjectsTable->setObjectName("recentProjectsTable");
        recentProjectsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        recentProjectsTable->setAlternatingRowColors(true);
        recentProjectsTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        recentProjectsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        recentProjectsTable->setShowGrid(false);
        recentProjectsTable->setColumnCount(4);
        recentProjectsTable->verticalHeader()->setVisible(false);

        verticalLayout_8->addWidget(recentProjectsTable);


        verticalLayout_3->addWidget(recentProjectsPanel);

        contentStack->addWidget(dashboardPage);
        clientsPage = new QWidget();
        clientsPage->setObjectName("clientsPage");
        verticalLayout_9 = new QVBoxLayout(clientsPage);
        verticalLayout_9->setObjectName("verticalLayout_9");
        clientsToolbar = new QWidget(clientsPage);
        clientsToolbar->setObjectName("clientsToolbar");
        gridLayout_2 = new QGridLayout(clientsToolbar);
        gridLayout_2->setObjectName("gridLayout_2");
        clientsPageTitleLabel = new QLabel(clientsToolbar);
        clientsPageTitleLabel->setObjectName("clientsPageTitleLabel");

        gridLayout_2->addWidget(clientsPageTitleLabel, 0, 0, 1, 1);

        addClientButton = new QPushButton(clientsToolbar);
        addClientButton->setObjectName("addClientButton");

        gridLayout_2->addWidget(addClientButton, 0, 2, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_2, 0, 1, 1, 1);

        clientsSearchEdit = new QLineEdit(clientsToolbar);
        clientsSearchEdit->setObjectName("clientsSearchEdit");

        gridLayout_2->addWidget(clientsSearchEdit, 2, 0, 1, 5);

        editClientButton = new QPushButton(clientsToolbar);
        editClientButton->setObjectName("editClientButton");

        gridLayout_2->addWidget(editClientButton, 0, 3, 1, 1);

        removeClientButton = new QPushButton(clientsToolbar);
        removeClientButton->setObjectName("removeClientButton");

        gridLayout_2->addWidget(removeClientButton, 0, 4, 1, 1);


        verticalLayout_9->addWidget(clientsToolbar);

        clientsTable = new QTableWidget(clientsPage);
        if (clientsTable->columnCount() < 5)
            clientsTable->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        clientsTable->setHorizontalHeaderItem(0, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        clientsTable->setHorizontalHeaderItem(1, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        clientsTable->setHorizontalHeaderItem(2, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        clientsTable->setHorizontalHeaderItem(3, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        clientsTable->setHorizontalHeaderItem(4, __qtablewidgetitem8);
        clientsTable->setObjectName("clientsTable");
        clientsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        clientsTable->setAlternatingRowColors(true);
        clientsTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        clientsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        clientsTable->setShowGrid(false);
        clientsTable->verticalHeader()->setVisible(false);

        verticalLayout_9->addWidget(clientsTable);

        contentStack->addWidget(clientsPage);
        specialistsPage = new QWidget();
        specialistsPage->setObjectName("specialistsPage");
        verticalLayout_10 = new QVBoxLayout(specialistsPage);
        verticalLayout_10->setObjectName("verticalLayout_10");
        specialistsToolbar = new QWidget(specialistsPage);
        specialistsToolbar->setObjectName("specialistsToolbar");
        gridLayout_3 = new QGridLayout(specialistsToolbar);
        gridLayout_3->setObjectName("gridLayout_3");
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        specialistsPageTitleLabel = new QLabel(specialistsToolbar);
        specialistsPageTitleLabel->setObjectName("specialistsPageTitleLabel");
        QFont font5;
        font5.setPointSize(13);
        font5.setBold(true);
        specialistsPageTitleLabel->setFont(font5);

        gridLayout_3->addWidget(specialistsPageTitleLabel, 0, 0, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(92, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_3, 0, 1, 1, 1);

        addSpecialistsButton = new QPushButton(specialistsToolbar);
        addSpecialistsButton->setObjectName("addSpecialistsButton");

        gridLayout_3->addWidget(addSpecialistsButton, 0, 2, 1, 1);

        specialistsSearchEdit = new QLineEdit(specialistsToolbar);
        specialistsSearchEdit->setObjectName("specialistsSearchEdit");

        gridLayout_3->addWidget(specialistsSearchEdit, 1, 0, 1, 5);

        editSpecialistButton = new QPushButton(specialistsToolbar);
        editSpecialistButton->setObjectName("editSpecialistButton");

        gridLayout_3->addWidget(editSpecialistButton, 0, 3, 1, 1);

        removeSpecialistButton = new QPushButton(specialistsToolbar);
        removeSpecialistButton->setObjectName("removeSpecialistButton");

        gridLayout_3->addWidget(removeSpecialistButton, 0, 4, 1, 1);


        verticalLayout_10->addWidget(specialistsToolbar);

        specialistsTable = new QTableWidget(specialistsPage);
        if (specialistsTable->columnCount() < 5)
            specialistsTable->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        specialistsTable->setHorizontalHeaderItem(0, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        specialistsTable->setHorizontalHeaderItem(1, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        specialistsTable->setHorizontalHeaderItem(2, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        specialistsTable->setHorizontalHeaderItem(3, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        specialistsTable->setHorizontalHeaderItem(4, __qtablewidgetitem13);
        specialistsTable->setObjectName("specialistsTable");
        specialistsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        specialistsTable->setAlternatingRowColors(true);
        specialistsTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        specialistsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        specialistsTable->setShowGrid(false);
        specialistsTable->verticalHeader()->setVisible(false);

        verticalLayout_10->addWidget(specialistsTable);

        contentStack->addWidget(specialistsPage);
        campaignsPage = new QWidget();
        campaignsPage->setObjectName("campaignsPage");
        verticalLayout_11 = new QVBoxLayout(campaignsPage);
        verticalLayout_11->setObjectName("verticalLayout_11");
        campaignsToolbar = new QWidget(campaignsPage);
        campaignsToolbar->setObjectName("campaignsToolbar");
        gridLayout_4 = new QGridLayout(campaignsToolbar);
        gridLayout_4->setObjectName("gridLayout_4");
        campaignsPageTitleLabel = new QLabel(campaignsToolbar);
        campaignsPageTitleLabel->setObjectName("campaignsPageTitleLabel");
        campaignsPageTitleLabel->setFont(font5);

        gridLayout_4->addWidget(campaignsPageTitleLabel, 0, 0, 1, 1);

        horizontalSpacer_4 = new QSpacerItem(145, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_4->addItem(horizontalSpacer_4, 0, 1, 1, 1);

        addCampaignsButton = new QPushButton(campaignsToolbar);
        addCampaignsButton->setObjectName("addCampaignsButton");

        gridLayout_4->addWidget(addCampaignsButton, 0, 2, 1, 1);

        campaignsSearchEdit = new QLineEdit(campaignsToolbar);
        campaignsSearchEdit->setObjectName("campaignsSearchEdit");

        gridLayout_4->addWidget(campaignsSearchEdit, 1, 0, 1, 6);

        addCampaignExpenseButton = new QPushButton(campaignsToolbar);
        addCampaignExpenseButton->setObjectName("addCampaignExpenseButton");

        gridLayout_4->addWidget(addCampaignExpenseButton, 0, 3, 1, 1);

        editCampaignButton = new QPushButton(campaignsToolbar);
        editCampaignButton->setObjectName("editCampaignButton");

        gridLayout_4->addWidget(editCampaignButton, 0, 4, 1, 1);

        removeCampaignButton = new QPushButton(campaignsToolbar);
        removeCampaignButton->setObjectName("removeCampaignButton");

        gridLayout_4->addWidget(removeCampaignButton, 0, 5, 1, 1);


        verticalLayout_11->addWidget(campaignsToolbar);

        campaignsTable = new QTableWidget(campaignsPage);
        if (campaignsTable->columnCount() < 7)
            campaignsTable->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(0, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(1, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(2, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(3, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(4, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(5, __qtablewidgetitem19);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        campaignsTable->setHorizontalHeaderItem(6, __qtablewidgetitem20);
        campaignsTable->setObjectName("campaignsTable");
        campaignsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        campaignsTable->setAlternatingRowColors(true);
        campaignsTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        campaignsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        campaignsTable->setShowGrid(false);
        campaignsTable->verticalHeader()->setVisible(false);

        verticalLayout_11->addWidget(campaignsTable);

        contentStack->addWidget(campaignsPage);
        projectsPage = new QWidget();
        projectsPage->setObjectName("projectsPage");
        verticalLayout_12 = new QVBoxLayout(projectsPage);
        verticalLayout_12->setObjectName("verticalLayout_12");
        projectsToolbar = new QWidget(projectsPage);
        projectsToolbar->setObjectName("projectsToolbar");
        gridLayout_5 = new QGridLayout(projectsToolbar);
        gridLayout_5->setObjectName("gridLayout_5");
        projectsPageTitleLabel = new QLabel(projectsToolbar);
        projectsPageTitleLabel->setObjectName("projectsPageTitleLabel");
        projectsPageTitleLabel->setFont(font5);
        projectsPageTitleLabel->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);

        gridLayout_5->addWidget(projectsPageTitleLabel, 0, 0, 1, 1);

        horizontalSpacer_5 = new QSpacerItem(187, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_5->addItem(horizontalSpacer_5, 0, 1, 1, 1);

        addProjectButton = new QPushButton(projectsToolbar);
        addProjectButton->setObjectName("addProjectButton");

        gridLayout_5->addWidget(addProjectButton, 0, 2, 1, 1);

        projectsSearchEdit = new QLineEdit(projectsToolbar);
        projectsSearchEdit->setObjectName("projectsSearchEdit");

        gridLayout_5->addWidget(projectsSearchEdit, 1, 0, 1, 5);

        editProjectButton = new QPushButton(projectsToolbar);
        editProjectButton->setObjectName("editProjectButton");

        gridLayout_5->addWidget(editProjectButton, 0, 3, 1, 1);

        removeProjectButton = new QPushButton(projectsToolbar);
        removeProjectButton->setObjectName("removeProjectButton");

        gridLayout_5->addWidget(removeProjectButton, 0, 4, 1, 1);


        verticalLayout_12->addWidget(projectsToolbar);

        projectsTable = new QTableWidget(projectsPage);
        if (projectsTable->columnCount() < 7)
            projectsTable->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(0, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(1, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(2, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(3, __qtablewidgetitem24);
        QTableWidgetItem *__qtablewidgetitem25 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(4, __qtablewidgetitem25);
        QTableWidgetItem *__qtablewidgetitem26 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(5, __qtablewidgetitem26);
        QTableWidgetItem *__qtablewidgetitem27 = new QTableWidgetItem();
        projectsTable->setHorizontalHeaderItem(6, __qtablewidgetitem27);
        projectsTable->setObjectName("projectsTable");
        projectsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        projectsTable->setAlternatingRowColors(true);
        projectsTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        projectsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        projectsTable->setShowGrid(false);
        projectsTable->verticalHeader()->setVisible(false);

        verticalLayout_12->addWidget(projectsTable);

        contentStack->addWidget(projectsPage);

        verticalLayout_2->addWidget(contentStack);


        horizontalLayout->addWidget(central);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        contentStack->setCurrentIndex(4);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Advertising-Agency-Management-System", nullptr));
        agencyTitleLabel->setText(QCoreApplication::translate("MainWindow", "<p align=\"center\" style=\"margin: 0px; line-height: 85%;\">\n"
"    <span style=\"color: #ffffff; font-weight: bold;\">\n"
"        ADVERTISING<br/>AGENCY\n"
"    </span>\n"
"</p>", nullptr));
        dashboardButton->setText(QCoreApplication::translate("MainWindow", "\320\223\320\273\320\260\320\262\320\275\320\260\321\217", nullptr));
        clientsButton->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\320\270\320\265\320\275\321\202\321\213", nullptr));
        specialistsButton->setText(QCoreApplication::translate("MainWindow", "\320\241\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\321\213", nullptr));
        campaignsButton->setText(QCoreApplication::translate("MainWindow", "\320\232\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        projectsButton->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\320\265\320\272\321\202\321\213", nullptr));
        pageTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\223\320\273\320\260\320\262\320\275\320\260\321\217", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        clientsCountLabel->setText(QCoreApplication::translate("MainWindow", "12", nullptr));
        clientsTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\320\270\320\265\320\275\321\202\321\213", nullptr));
        projectsCountLabel->setText(QCoreApplication::translate("MainWindow", "15", nullptr));
        projectsTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\320\265\320\272\321\202\321\213", nullptr));
        specialistsCountLabel->setText(QCoreApplication::translate("MainWindow", "8", nullptr));
        specialistsTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\241\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\321\213", nullptr));
        campaignsCountLabel->setText(QCoreApplication::translate("MainWindow", "6", nullptr));
        campaignsTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\232\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        recentProjectsTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\321\201\320\273\320\265\320\264\320\275\320\270\320\265 \320\277\321\200\320\276\320\265\320\272\321\202\321\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem = recentProjectsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\320\265\320\272\321\202", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = recentProjectsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\320\270\320\265\320\275\321\202", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = recentProjectsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\202\321\203\321\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = recentProjectsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "\320\241\321\200\320\276\320\272 \320\267\320\260\320\262\320\265\321\200\321\210\320\265\320\275\320\270\321\217", nullptr));
        clientsPageTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\320\270\320\265\320\275\321\202\321\213", nullptr));
        addClientButton->setText(QCoreApplication::translate("MainWindow", "+ \320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\272\320\273\320\270\320\265\320\275\321\202\320\260", nullptr));
        clientsSearchEdit->setText(QString());
        clientsSearchEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\272\320\273\320\270\320\265\320\275\321\202\320\276\320\262...", nullptr));
        editClientButton->setText(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        removeClientButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = clientsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = clientsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\272\320\273\320\270\320\265\320\275\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = clientsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\275\321\202\320\260\320\272\321\202\320\275\320\276\320\265 \320\273\320\270\321\206\320\276", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = clientsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("MainWindow", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = clientsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("MainWindow", "Email", nullptr));
        specialistsPageTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\241\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\321\213", nullptr));
        addSpecialistsButton->setText(QCoreApplication::translate("MainWindow", "+ \320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\260", nullptr));
        specialistsSearchEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\276\320\262...", nullptr));
        editSpecialistButton->setText(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        removeSpecialistButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = specialistsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("MainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = specialistsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("MainWindow", "\320\230\320\274\321\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = specialistsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("MainWindow", "\320\241\320\277\320\265\321\206\320\270\320\260\320\273\320\270\320\267\320\260\321\206\320\270\321\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = specialistsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("MainWindow", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = specialistsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("MainWindow", "Email", nullptr));
        campaignsPageTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\232\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        addCampaignsButton->setText(QCoreApplication::translate("MainWindow", "+ \320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\216", nullptr));
        campaignsSearchEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\271...", nullptr));
        addCampaignExpenseButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\200\320\260\321\201\321\205\320\276\320\264", nullptr));
        editCampaignButton->setText(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        removeCampaignButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = campaignsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("MainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = campaignsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = campaignsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("MainWindow", "\320\232\320\273\320\270\320\265\320\275\321\202", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = campaignsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\321\207\320\260\320\273\320\276", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = campaignsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\262\320\265\321\200\321\210\320\265\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = campaignsTable->horizontalHeaderItem(5);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\202\321\203\321\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = campaignsTable->horizontalHeaderItem(6);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("MainWindow", "\320\221\321\216\320\264\320\266\320\265\321\202", nullptr));
        projectsPageTitleLabel->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\320\265\320\272\321\202\321\213", nullptr));
        addProjectButton->setText(QCoreApplication::translate("MainWindow", "+ \320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\277\321\200\320\276\320\265\320\272\321\202", nullptr));
        projectsSearchEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\277\321\200\320\276\320\265\320\272\321\202\320\276\320\262...", nullptr));
        editProjectButton->setText(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        removeProjectButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = projectsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("MainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = projectsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\277\321\200\320\276\320\265\320\272\321\202\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = projectsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("MainWindow", "\320\232\320\260\320\274\320\277\320\260\320\275\320\270\321\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = projectsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\321\207\320\260\320\273\320\276", nullptr));
        QTableWidgetItem *___qtablewidgetitem25 = projectsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem25->setText(QCoreApplication::translate("MainWindow", "\320\241\321\200\320\276\320\272 \320\267\320\260\320\262\320\265\321\200\321\210\320\265\320\275\320\270\321\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem26 = projectsTable->horizontalHeaderItem(5);
        ___qtablewidgetitem26->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\202\321\203\321\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem27 = projectsTable->horizontalHeaderItem(6);
        ___qtablewidgetitem27->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\276\320\270\320\274\320\276\321\201\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

/********************************************************************************
** Form generated from reading UI file 'addProjectDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDPROJECTDIALOG_H
#define UI_ADDPROJECTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AddProjectDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *dialogTitleLabel;
    QFrame *titleSeparator;
    QLabel *labelProjectName;
    QLineEdit *projectNameEdit;
    QLabel *labelProjectDescription;
    QTextEdit *projectDescriptionEdit;
    QLabel *labelCampaign;
    QComboBox *campaignComboBox;
    QWidget *projectDatesPanel;
    QHBoxLayout *datesLayout;
    QVBoxLayout *startDateLayout;
    QLabel *labelStartDate;
    QDateEdit *startDateEdit;
    QVBoxLayout *plannedEndDateLayout;
    QLabel *labelPlannedEndDate;
    QDateEdit *plannedEndDateEdit;
    QLabel *labelProjectStatus;
    QComboBox *projectStatusComboBox;
    QWidget *servicesPanel;
    QVBoxLayout *servicesLayout;
    QLabel *servicesTitleLabel;
    QLabel *servicesHintLabel;
    QTableWidget *projectServicesTable;
    QWidget *serviceActionsPanel;
    QHBoxLayout *serviceActionsLayout;
    QPushButton *addServiceButton;
    QPushButton *editServiceButton;
    QPushButton *removeServiceButton;
    QSpacerItem *serviceActionsSpacer;
    QWidget *totalCostPanel;
    QHBoxLayout *totalCostLayout;
    QLabel *totalCostTitleLabel;
    QSpacerItem *totalCostSpacer;
    QLabel *totalCostValueLabel;
    QWidget *buttonsPanel;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *addButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *AddProjectDialog)
    {
        if (AddProjectDialog->objectName().isEmpty())
            AddProjectDialog->setObjectName("AddProjectDialog");
        AddProjectDialog->resize(680, 790);
        AddProjectDialog->setMinimumSize(QSize(680, 790));
        AddProjectDialog->setStyleSheet(QString::fromUtf8("/* ========================================= */\n"
"/*             ADD PROJECT DIALOG            */\n"
"/* ========================================= */\n"
"\n"
"/* \320\236\321\201\320\275\320\276\320\262\320\275\320\276\320\265 \320\276\320\272\320\275\320\276 */\n"
"QDialog#AddProjectDialog {\n"
"    background-color: #363b74;\n"
"    color: #FFFFFF;\n"
"    font-family: \"Segoe UI\";\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                  \320\227\320\220\320\223\320\236\320\233\320\236\320\222\320\236\320\232                */\n"
"/* ========================================= */\n"
"\n"
"QDialog#AddProjectDialog QLabel#dialogTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-family: \"Segoe UI\";\n"
"    font-size: 18pt;\n"
"    font-weight: bold;\n"
"    padding: 2px 0px;\n"
"}\n"
"\n"
"QFrame#titleSeparator {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    border-top: 1px solid #8050A0;\n"
"    "
                        "max-height: 1px;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                   \320\237\320\236\320\224\320\237\320\230\320\241\320\230                 */\n"
"/* ========================================= */\n"
"\n"
"QDialog#AddProjectDialog QLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QLabel#labelProjectName,\n"
"QLabel#labelProjectDescription,\n"
"QLabel#labelCampaign,\n"
"QLabel#labelStartDate,\n"
"QLabel#labelPlannedEndDate,\n"
"QLabel#labelProjectStatus,\n"
"QLabel#servicesTitleLabel {\n"
"    color: #FFFFFF;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#servicesHintLabel {\n"
"    color: #c79dd7;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QLabel#totalCostTitleLabel {\n"
"    color: #FFFFFF;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#totalCostValueLabel {\n"
"    color: #FFFFFF;\n"
"    font-size: 12pt;\n"
"    font-weight: bold;\n"
"}\n"
""
                        "\n"
"/* ========================================= */\n"
"/*                 \320\237\320\236\320\233\320\257 \320\222\320\222\320\236\320\224\320\220                */\n"
"/* ========================================= */\n"
"\n"
"QLineEdit#projectNameEdit,\n"
"QTextEdit#projectDescriptionEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px 10px;\n"
"    font-size: 10pt;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QLineEdit#projectNameEdit {\n"
"    min-height: 22px;\n"
"}\n"
"\n"
"QTextEdit#projectDescriptionEdit {\n"
"    min-height: 58px;\n"
"}\n"
"\n"
"QLineEdit#projectNameEdit:hover,\n"
"QTextEdit#projectDescriptionEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QLineEdit#projectNameEdit:focus,\n"
"QTextEdit#projectDescriptionEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*       "
                        "       \320\222\320\253\320\237\320\220\320\224\320\220\320\256\320\251\320\230\320\225 \320\241\320\237\320\230\320\241\320\232\320\230            */\n"
"/* ========================================= */\n"
"\n"
"QComboBox#campaignComboBox,\n"
"QComboBox#projectStatusComboBox {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px 10px;\n"
"    min-height: 24px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QComboBox#campaignComboBox:hover,\n"
"QComboBox#projectStatusComboBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QComboBox#campaignComboBox:focus,\n"
"QComboBox#projectStatusComboBox:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"    border: none;\n"
"    width: 28px;\n"
"}\n"
"\n"
"QComboBox QAbstractItemView {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    outline: none;\n"
"    selection-background-color: #ef4f91;\n"
""
                        "    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                    \320\224\320\220\320\242\320\253                   */\n"
"/* ========================================= */\n"
"\n"
"QDateEdit#startDateEdit,\n"
"QDateEdit#plannedEndDateEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 6px 8px;\n"
"    min-height: 24px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QDateEdit#startDateEdit:hover,\n"
"QDateEdit#plannedEndDateEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QDateEdit#startDateEdit:focus,\n"
"QDateEdit#plannedEndDateEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QDateEdit::drop-down {\n"
"    border: none;\n"
"    width: 25px;\n"
"}\n"
"\n"
"/* \320\232\320\260\320\273\320\265\320\275\320\264\320\260\321\200\321\214 */\n"
"QCalendarWidget QWidget {\n"
"    background-color: #363b74;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"QCalendar"
                        "Widget QToolButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 5px;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QCalendarWidget QToolButton:hover {\n"
"    background-color: #8050A0;\n"
"}\n"
"\n"
"QCalendarWidget QAbstractItemView {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                \320\242\320\220\320\221\320\233\320\230\320\246\320\220 \320\243\320\241\320\233\320\243\320\223              */\n"
"/* ========================================= */\n"
"\n"
"QWidget#servicesPanel,\n"
"QWidget#projectDatesPanel,\n"
"QWidget#serviceActionsPanel,\n"
"QWidget#totalCostPanel,\n"
"QWidget#buttonsPanel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"QTableWidget#projectServicesTable {\n"
"    background-color: #363b74;\n"
"    alternate-background-color: #41467e;\n"
""
                        "    color: #FFFFFF;\n"
"    gridline-color: #673888;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QTableWidget#projectServicesTable::item {\n"
"    padding: 6px;\n"
"    border-bottom: 1px solid #673888;\n"
"}\n"
"\n"
"QTableWidget#projectServicesTable::item:selected {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"QTableWidget#projectServicesTable QHeaderView::section {\n"
"    background-color: #4d1b7b;\n"
"    color: #FFFFFF;\n"
"    padding: 8px 6px;\n"
"    border: none;\n"
"    border-right: 1px solid #8050A0;\n"
"    border-bottom: 1px solid #8050A0;\n"
"    font-size: 9pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QTableWidget#projectServicesTable QHeaderView {\n"
"    background-color: #4d1b7b;\n"
"    border: none;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                \320\232\320\235\320\236\320\237\320\232\320"
                        "\230 \320\243\320\241\320\233\320\243\320\223               */\n"
"/* ========================================= */\n"
"\n"
"QPushButton#addServiceButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 4px 10px;\n"
"    min-height: 25px;\n"
"    font-size: 9pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addServiceButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addServiceButton:pressed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"QPushButton#editServiceButton,\n"
"QPushButton#removeServiceButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 6px;\n"
"    padding: 4px 10px;\n"
"    min-height: 25px;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QPushButton#editServiceButton:hover,\n"
"QPushButton#removeServiceButton:hover {\n"
"    background-color: #8050A0;\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QPushButton#editS"
                        "erviceButton:pressed,\n"
"QPushButton#removeServiceButton:pressed {\n"
"    background-color: #4d1b7b;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                \320\236\320\241\320\235\320\236\320\222\320\235\320\253\320\225 \320\232\320\235\320\236\320\237\320\232\320\230            */\n"
"/* ========================================= */\n"
"\n"
"QPushButton#addButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-width: 70px;\n"
"    min-height: 27px;\n"
"    font-size: 9pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addButton:pressed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"QPushButton#cancelButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-width: 70px;\n"
"    "
                        "min-height: 27px;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QPushButton#cancelButton:hover {\n"
"    background-color: #8050A0;\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QPushButton#cancelButton:pressed {\n"
"    background-color: #4d1b7b;\n"
"}\n"
""));
        verticalLayout = new QVBoxLayout(AddProjectDialog);
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 12, 12, 12);
        dialogTitleLabel = new QLabel(AddProjectDialog);
        dialogTitleLabel->setObjectName("dialogTitleLabel");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(dialogTitleLabel->sizePolicy().hasHeightForWidth());
        dialogTitleLabel->setSizePolicy(sizePolicy);
        QFont font;
        font.setFamilies({QString::fromUtf8("Segoe UI")});
        font.setPointSize(18);
        font.setBold(true);
        dialogTitleLabel->setFont(font);

        verticalLayout->addWidget(dialogTitleLabel);

        titleSeparator = new QFrame(AddProjectDialog);
        titleSeparator->setObjectName("titleSeparator");
        titleSeparator->setFrameShadow(QFrame::Shadow::Plain);
        titleSeparator->setFrameShape(QFrame::Shape::HLine);

        verticalLayout->addWidget(titleSeparator);

        labelProjectName = new QLabel(AddProjectDialog);
        labelProjectName->setObjectName("labelProjectName");

        verticalLayout->addWidget(labelProjectName);

        projectNameEdit = new QLineEdit(AddProjectDialog);
        projectNameEdit->setObjectName("projectNameEdit");

        verticalLayout->addWidget(projectNameEdit);

        labelProjectDescription = new QLabel(AddProjectDialog);
        labelProjectDescription->setObjectName("labelProjectDescription");

        verticalLayout->addWidget(labelProjectDescription);

        projectDescriptionEdit = new QTextEdit(AddProjectDialog);
        projectDescriptionEdit->setObjectName("projectDescriptionEdit");
        projectDescriptionEdit->setMinimumSize(QSize(0, 74));
        projectDescriptionEdit->setMaximumSize(QSize(16777215, 78));

        verticalLayout->addWidget(projectDescriptionEdit);

        labelCampaign = new QLabel(AddProjectDialog);
        labelCampaign->setObjectName("labelCampaign");

        verticalLayout->addWidget(labelCampaign);

        campaignComboBox = new QComboBox(AddProjectDialog);
        campaignComboBox->addItem(QString());
        campaignComboBox->setObjectName("campaignComboBox");

        verticalLayout->addWidget(campaignComboBox);

        projectDatesPanel = new QWidget(AddProjectDialog);
        projectDatesPanel->setObjectName("projectDatesPanel");
        datesLayout = new QHBoxLayout(projectDatesPanel);
        datesLayout->setSpacing(10);
        datesLayout->setObjectName("datesLayout");
        datesLayout->setContentsMargins(0, 0, 0, 0);
        startDateLayout = new QVBoxLayout();
        startDateLayout->setSpacing(4);
        startDateLayout->setObjectName("startDateLayout");
        labelStartDate = new QLabel(projectDatesPanel);
        labelStartDate->setObjectName("labelStartDate");

        startDateLayout->addWidget(labelStartDate);

        startDateEdit = new QDateEdit(projectDatesPanel);
        startDateEdit->setObjectName("startDateEdit");
        startDateEdit->setCalendarPopup(true);

        startDateLayout->addWidget(startDateEdit);


        datesLayout->addLayout(startDateLayout);

        plannedEndDateLayout = new QVBoxLayout();
        plannedEndDateLayout->setSpacing(4);
        plannedEndDateLayout->setObjectName("plannedEndDateLayout");
        labelPlannedEndDate = new QLabel(projectDatesPanel);
        labelPlannedEndDate->setObjectName("labelPlannedEndDate");

        plannedEndDateLayout->addWidget(labelPlannedEndDate);

        plannedEndDateEdit = new QDateEdit(projectDatesPanel);
        plannedEndDateEdit->setObjectName("plannedEndDateEdit");
        plannedEndDateEdit->setCalendarPopup(true);

        plannedEndDateLayout->addWidget(plannedEndDateEdit);


        datesLayout->addLayout(plannedEndDateLayout);


        verticalLayout->addWidget(projectDatesPanel);

        labelProjectStatus = new QLabel(AddProjectDialog);
        labelProjectStatus->setObjectName("labelProjectStatus");

        verticalLayout->addWidget(labelProjectStatus);

        projectStatusComboBox = new QComboBox(AddProjectDialog);
        projectStatusComboBox->addItem(QString());
        projectStatusComboBox->addItem(QString());
        projectStatusComboBox->addItem(QString());
        projectStatusComboBox->setObjectName("projectStatusComboBox");

        verticalLayout->addWidget(projectStatusComboBox);

        servicesPanel = new QWidget(AddProjectDialog);
        servicesPanel->setObjectName("servicesPanel");
        servicesLayout = new QVBoxLayout(servicesPanel);
        servicesLayout->setSpacing(6);
        servicesLayout->setObjectName("servicesLayout");
        servicesLayout->setContentsMargins(0, 2, 0, 0);
        servicesTitleLabel = new QLabel(servicesPanel);
        servicesTitleLabel->setObjectName("servicesTitleLabel");

        servicesLayout->addWidget(servicesTitleLabel);

        servicesHintLabel = new QLabel(servicesPanel);
        servicesHintLabel->setObjectName("servicesHintLabel");
        servicesHintLabel->setWordWrap(true);

        servicesLayout->addWidget(servicesHintLabel);

        projectServicesTable = new QTableWidget(servicesPanel);
        if (projectServicesTable->columnCount() < 4)
            projectServicesTable->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        projectServicesTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        projectServicesTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        projectServicesTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        projectServicesTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        projectServicesTable->setObjectName("projectServicesTable");
        projectServicesTable->setMinimumSize(QSize(0, 130));
        projectServicesTable->setMaximumSize(QSize(16777215, 190));
        projectServicesTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        projectServicesTable->setAlternatingRowColors(true);
        projectServicesTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        projectServicesTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        projectServicesTable->setShowGrid(false);
        projectServicesTable->setRowCount(0);
        projectServicesTable->setColumnCount(4);
        projectServicesTable->horizontalHeader()->setVisible(true);
        projectServicesTable->horizontalHeader()->setStretchLastSection(true);
        projectServicesTable->verticalHeader()->setVisible(false);

        servicesLayout->addWidget(projectServicesTable);

        serviceActionsPanel = new QWidget(servicesPanel);
        serviceActionsPanel->setObjectName("serviceActionsPanel");
        serviceActionsLayout = new QHBoxLayout(serviceActionsPanel);
        serviceActionsLayout->setSpacing(8);
        serviceActionsLayout->setObjectName("serviceActionsLayout");
        serviceActionsLayout->setContentsMargins(0, 0, 0, 0);
        addServiceButton = new QPushButton(serviceActionsPanel);
        addServiceButton->setObjectName("addServiceButton");

        serviceActionsLayout->addWidget(addServiceButton);

        editServiceButton = new QPushButton(serviceActionsPanel);
        editServiceButton->setObjectName("editServiceButton");

        serviceActionsLayout->addWidget(editServiceButton);

        removeServiceButton = new QPushButton(serviceActionsPanel);
        removeServiceButton->setObjectName("removeServiceButton");

        serviceActionsLayout->addWidget(removeServiceButton);

        serviceActionsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        serviceActionsLayout->addItem(serviceActionsSpacer);


        servicesLayout->addWidget(serviceActionsPanel);

        totalCostPanel = new QWidget(servicesPanel);
        totalCostPanel->setObjectName("totalCostPanel");
        totalCostLayout = new QHBoxLayout(totalCostPanel);
        totalCostLayout->setSpacing(6);
        totalCostLayout->setObjectName("totalCostLayout");
        totalCostLayout->setContentsMargins(0, 2, 0, 0);
        totalCostTitleLabel = new QLabel(totalCostPanel);
        totalCostTitleLabel->setObjectName("totalCostTitleLabel");

        totalCostLayout->addWidget(totalCostTitleLabel);

        totalCostSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        totalCostLayout->addItem(totalCostSpacer);

        totalCostValueLabel = new QLabel(totalCostPanel);
        totalCostValueLabel->setObjectName("totalCostValueLabel");
        totalCostValueLabel->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        totalCostLayout->addWidget(totalCostValueLabel);


        servicesLayout->addWidget(totalCostPanel);


        verticalLayout->addWidget(servicesPanel);

        buttonsPanel = new QWidget(AddProjectDialog);
        buttonsPanel->setObjectName("buttonsPanel");
        sizePolicy.setHeightForWidth(buttonsPanel->sizePolicy().hasHeightForWidth());
        buttonsPanel->setSizePolicy(sizePolicy);
        buttonsLayout = new QHBoxLayout(buttonsPanel);
        buttonsLayout->setSpacing(8);
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsLayout->setContentsMargins(0, 4, 0, 0);
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        addButton = new QPushButton(buttonsPanel);
        addButton->setObjectName("addButton");

        buttonsLayout->addWidget(addButton);

        cancelButton = new QPushButton(buttonsPanel);
        cancelButton->setObjectName("cancelButton");

        buttonsLayout->addWidget(cancelButton);


        verticalLayout->addWidget(buttonsPanel);


        retranslateUi(AddProjectDialog);

        QMetaObject::connectSlotsByName(AddProjectDialog);
    } // setupUi

    void retranslateUi(QDialog *AddProjectDialog)
    {
        AddProjectDialog->setWindowTitle(QCoreApplication::translate("AddProjectDialog", "\320\235\320\276\320\262\321\213\320\271 \320\277\321\200\320\276\320\265\320\272\321\202", nullptr));
        dialogTitleLabel->setText(QCoreApplication::translate("AddProjectDialog", "\320\235\320\276\320\262\321\213\320\271 \320\277\321\200\320\276\320\265\320\272\321\202", nullptr));
        labelProjectName->setText(QCoreApplication::translate("AddProjectDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\277\321\200\320\276\320\265\320\272\321\202\320\260", nullptr));
        projectNameEdit->setPlaceholderText(QCoreApplication::translate("AddProjectDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\277\321\200\320\276\320\265\320\272\321\202\320\260", nullptr));
        labelProjectDescription->setText(QCoreApplication::translate("AddProjectDialog", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\277\321\200\320\276\320\265\320\272\321\202\320\260", nullptr));
        projectDescriptionEdit->setPlaceholderText(QCoreApplication::translate("AddProjectDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\276\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\277\321\200\320\276\320\265\320\272\321\202\320\260...", nullptr));
        labelCampaign->setText(QCoreApplication::translate("AddProjectDialog", "\320\240\320\265\320\272\320\273\320\260\320\274\320\275\320\260\321\217 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\217", nullptr));
        campaignComboBox->setItemText(0, QCoreApplication::translate("AddProjectDialog", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\200\320\265\320\272\320\273\320\260\320\274\320\275\321\203\321\216 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\216", nullptr));

        campaignComboBox->setPlaceholderText(QCoreApplication::translate("AddProjectDialog", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\200\320\265\320\272\320\273\320\260\320\274\320\275\321\203\321\216 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\216", nullptr));
        labelStartDate->setText(QCoreApplication::translate("AddProjectDialog", "\320\224\320\260\321\202\320\260 \320\275\320\260\321\207\320\260\320\273\320\260", nullptr));
        startDateEdit->setDisplayFormat(QCoreApplication::translate("AddProjectDialog", "dd.MM.yyyy", nullptr));
        labelPlannedEndDate->setText(QCoreApplication::translate("AddProjectDialog", "\320\237\320\273\320\260\320\275\320\270\321\200\321\203\320\265\320\274\320\276\320\265 \320\267\320\260\320\262\320\265\321\200\321\210\320\265\320\275\320\270\320\265", nullptr));
        plannedEndDateEdit->setDisplayFormat(QCoreApplication::translate("AddProjectDialog", "dd.MM.yyyy", nullptr));
        labelProjectStatus->setText(QCoreApplication::translate("AddProjectDialog", "\320\241\321\202\320\260\321\202\321\203\321\201 \320\277\321\200\320\276\320\265\320\272\321\202\320\260", nullptr));
        projectStatusComboBox->setItemText(0, QCoreApplication::translate("AddProjectDialog", "\320\227\320\260\320\277\320\273\320\260\320\275\320\270\321\200\320\276\320\262\320\260\320\275", nullptr));
        projectStatusComboBox->setItemText(1, QCoreApplication::translate("AddProjectDialog", "\320\222 \320\277\321\200\320\276\321\206\320\265\321\201\321\201\320\265", nullptr));
        projectStatusComboBox->setItemText(2, QCoreApplication::translate("AddProjectDialog", "\320\237\321\200\320\270\320\276\321\201\321\202\320\260\320\275\320\276\320\262\320\273\320\265\320\275", nullptr));

        servicesTitleLabel->setText(QCoreApplication::translate("AddProjectDialog", "\320\243\321\201\320\273\321\203\320\263\320\270 \320\277\321\200\320\276\320\265\320\272\321\202\320\260", nullptr));
        servicesHintLabel->setText(QCoreApplication::translate("AddProjectDialog", "\320\224\320\276\320\261\320\260\320\262\321\214\321\202\320\265 \321\203\321\201\320\273\321\203\320\263\320\270 \320\277\321\200\320\276\320\265\320\272\321\202\320\260 \320\270 \320\275\320\260\320\267\320\275\320\260\321\207\321\214\321\202\320\265 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\276\320\262 \320\264\320\273\321\217 \320\272\320\260\320\266\320\264\320\276\320\271 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem = projectServicesTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("AddProjectDialog", "\320\242\320\270\320\277 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = projectServicesTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("AddProjectDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = projectServicesTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("AddProjectDialog", "\320\241\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\321\213", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = projectServicesTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("AddProjectDialog", "\320\241\321\202\320\276\320\270\320\274\320\276\321\201\321\202\321\214, BYN", nullptr));
        addServiceButton->setText(QCoreApplication::translate("AddProjectDialog", "+ \320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\203\321\201\320\273\321\203\320\263\321\203", nullptr));
        editServiceButton->setText(QCoreApplication::translate("AddProjectDialog", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        removeServiceButton->setText(QCoreApplication::translate("AddProjectDialog", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        totalCostTitleLabel->setText(QCoreApplication::translate("AddProjectDialog", "\320\236\320\261\321\211\320\260\321\217 \321\201\321\202\320\276\320\270\320\274\320\276\321\201\321\202\321\214 \320\277\321\200\320\276\320\265\320\272\321\202\320\260:", nullptr));
        totalCostValueLabel->setText(QCoreApplication::translate("AddProjectDialog", "0,00 BYN", nullptr));
        addButton->setText(QCoreApplication::translate("AddProjectDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddProjectDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddProjectDialog: public Ui_AddProjectDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDPROJECTDIALOG_H

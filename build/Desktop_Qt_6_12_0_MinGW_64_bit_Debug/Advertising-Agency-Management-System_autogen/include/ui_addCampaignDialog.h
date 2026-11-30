/********************************************************************************
** Form generated from reading UI file 'addCampaignDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDCAMPAIGNDIALOG_H
#define UI_ADDCAMPAIGNDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AddCampaignDialog
{
public:
    QGridLayout *gridLayout;
    QComboBox *clientComboBox;
    QDateEdit *endDateEdit;
    QDoubleSpinBox *campaignBudgetSpinBox;
    QLabel *labelCampaignName;
    QDateEdit *startDateEdit;
    QLabel *labelStatus;
    QLabel *labelClient;
    QLabel *labelStartDate;
    QLabel *labelBudget;
    QLabel *labelDescription;
    QFrame *titleSeparator;
    QLabel *labelEndDate;
    QWidget *buttonsPanel;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *addButton;
    QPushButton *cancelButton;
    QComboBox *campaignStatusComboBox;
    QLineEdit *campaignNameEdit;
    QTextEdit *campaignDescriptionEdit;
    QLabel *dialogTitleLabel;

    void setupUi(QDialog *AddCampaignDialog)
    {
        if (AddCampaignDialog->objectName().isEmpty())
            AddCampaignDialog->setObjectName("AddCampaignDialog");
        AddCampaignDialog->resize(460, 568);
        AddCampaignDialog->setStyleSheet(QString::fromUtf8("\n"
"/* ========================================= */\n"
"/*           ADD CAMPAIGN DIALOG             */\n"
"/* ========================================= */\n"
"\n"
"/* \320\236\321\201\320\275\320\276\320\262\320\275\320\276\320\265 \320\276\320\272\320\275\320\276 */\n"
"QDialog#AddCampaignDialog {\n"
"    background-color: #363b74;\n"
"    color: #FFFFFF;\n"
"    font-family: \"Segoe UI\";\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                  \320\227\320\220\320\223\320\236\320\233\320\236\320\222\320\236\320\232                */\n"
"/* ========================================= */\n"
"\n"
"QDialog#AddCampaignDialog QLabel#dialogTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 17pt;\n"
"    font-weight: bold;\n"
"    padding: 2px 0px;\n"
"}\n"
"\n"
"/* \320\240\320\260\320\267\320\264\320\265\320\273\320\270\321\202\320\265\320\273\321\214\320\275\320\260\321\217 \320\273\320\270\320\275\320\270\321\217 */\n"
""
                        "QFrame#titleSeparator {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    border-top: 1px solid #8050A0;\n"
"    max-height: 1px;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                   \320\237\320\236\320\224\320\237\320\230\320\241\320\230                 */\n"
"/* ========================================= */\n"
"\n"
"QDialog#AddCampaignDialog QLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"/* \320\237\320\276\320\264\320\277\320\270\321\201\320\270 \320\277\320\276\320\273\320\265\320\271 */\n"
"QLabel#labelCampaignName,\n"
"QLabel#labelDescription,\n"
"QLabel#labelClient,\n"
"QLabel#labelStartDate,\n"
"QLabel#labelEndDate,\n"
"QLabel#labelStatus,\n"
"QLabel#labelBudget {\n"
"    color: #FFFFFF;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*               \320\237\320\236\320\233\320\257 \320\222\320"
                        "\222\320\236\320\224\320\220                  */\n"
"/* ========================================= */\n"
"\n"
"QLineEdit#campaignNameEdit,\n"
"QTextEdit#campaignDescriptionEdit {\n"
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
"QLineEdit#campaignNameEdit {\n"
"    min-height: 22px;\n"
"}\n"
"\n"
"QTextEdit#campaignDescriptionEdit {\n"
"    min-height: 48px;\n"
"}\n"
"\n"
"/* \320\235\320\260\320\262\320\265\320\264\320\265\320\275\320\270\320\265 */\n"
"QLineEdit#campaignNameEdit:hover,\n"
"QTextEdit#campaignDescriptionEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"/* \320\244\320\276\320\272\321\203\321\201 */\n"
"QLineEdit#campaignNameEdit:focus,\n"
"QTextEdit#campaignDescriptionEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* ==================================="
                        "====== */\n"
"/*              \320\222\320\253\320\237\320\220\320\224\320\220\320\256\320\251\320\230\320\225 \320\241\320\237\320\230\320\241\320\232\320\230            */\n"
"/* ========================================= */\n"
"\n"
"QComboBox#clientComboBox,\n"
"QComboBox#campaignStatusComboBox {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px 10px;\n"
"    min-height: 24px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QComboBox#clientComboBox:hover,\n"
"QComboBox#campaignStatusComboBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QComboBox#clientComboBox:focus,\n"
"QComboBox#campaignStatusComboBox:focus {\n"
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
"    selection-background"
                        "-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                    \320\224\320\220\320\242\320\253                   */\n"
"/* ========================================= */\n"
"\n"
"QDateEdit#startDateEdit,\n"
"QDateEdit#endDateEdit {\n"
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
"QDateEdit#endDateEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QDateEdit#startDateEdit:focus,\n"
"QDateEdit#endDateEdit:focus {\n"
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
"/*                   \320\221\320\256\320\224\320\226\320\225\320\242                  */\n"
"/* ========================================= */\n"
"\n"
"QDoubleSpinBox#campaignBudgetSpinBox {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 6px 8px;\n"
"    min-height: 24px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QDoubleSpinBox#campaignBudgetSpinBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QDoubleSpinBox#campaignBudgetSpi"
                        "nBox:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QDoubleSpinBox::up-button,\n"
"QDoubleSpinBox::down-button {\n"
"    background-color: #673888;\n"
"    border: none;\n"
"    width: 18px;\n"
"}\n"
"\n"
"QDoubleSpinBox::up-button:hover,\n"
"QDoubleSpinBox::down-button:hover {\n"
"    background-color: #8050A0;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*               \320\237\320\220\320\235\320\225\320\233\320\254 \320\232\320\235\320\236\320\237\320\236\320\232               */\n"
"/* ========================================= */\n"
"\n"
"QWidget#buttonsPanel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \320\264\320\276\320\261\320\260\320\262\320\273\320\265\320\275\320\270\321\217 */\n"
"QPushButton#addButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-width: 70px;\n"
"    min-heig"
                        "ht: 24px;\n"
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
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \320\276\321\202\320\274\320\265\320\275\321\213 */\n"
"QPushButton#cancelButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-width: 70px;\n"
"    min-height: 24px;\n"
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
        gridLayout = new QGridLayout(AddCampaignDialog);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setHorizontalSpacing(6);
        gridLayout->setContentsMargins(12, 12, 12, 12);
        clientComboBox = new QComboBox(AddCampaignDialog);
        clientComboBox->setObjectName("clientComboBox");

        gridLayout->addWidget(clientComboBox, 7, 0, 1, 2);

        endDateEdit = new QDateEdit(AddCampaignDialog);
        endDateEdit->setObjectName("endDateEdit");
        endDateEdit->setCalendarPopup(true);

        gridLayout->addWidget(endDateEdit, 9, 1, 1, 1);

        campaignBudgetSpinBox = new QDoubleSpinBox(AddCampaignDialog);
        campaignBudgetSpinBox->setObjectName("campaignBudgetSpinBox");
        campaignBudgetSpinBox->setMaximum(999999999.990000009536743);
        campaignBudgetSpinBox->setSingleStep(100.000000000000000);

        gridLayout->addWidget(campaignBudgetSpinBox, 13, 0, 1, 2);

        labelCampaignName = new QLabel(AddCampaignDialog);
        labelCampaignName->setObjectName("labelCampaignName");

        gridLayout->addWidget(labelCampaignName, 2, 0, 1, 1);

        startDateEdit = new QDateEdit(AddCampaignDialog);
        startDateEdit->setObjectName("startDateEdit");
        startDateEdit->setCalendarPopup(true);

        gridLayout->addWidget(startDateEdit, 9, 0, 1, 1);

        labelStatus = new QLabel(AddCampaignDialog);
        labelStatus->setObjectName("labelStatus");

        gridLayout->addWidget(labelStatus, 10, 0, 1, 1);

        labelClient = new QLabel(AddCampaignDialog);
        labelClient->setObjectName("labelClient");

        gridLayout->addWidget(labelClient, 6, 0, 1, 1);

        labelStartDate = new QLabel(AddCampaignDialog);
        labelStartDate->setObjectName("labelStartDate");

        gridLayout->addWidget(labelStartDate, 8, 0, 1, 1);

        labelBudget = new QLabel(AddCampaignDialog);
        labelBudget->setObjectName("labelBudget");

        gridLayout->addWidget(labelBudget, 12, 0, 1, 1);

        labelDescription = new QLabel(AddCampaignDialog);
        labelDescription->setObjectName("labelDescription");

        gridLayout->addWidget(labelDescription, 4, 0, 1, 1);

        titleSeparator = new QFrame(AddCampaignDialog);
        titleSeparator->setObjectName("titleSeparator");
        titleSeparator->setFrameShape(QFrame::Shape::HLine);
        titleSeparator->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(titleSeparator, 1, 0, 1, 2);

        labelEndDate = new QLabel(AddCampaignDialog);
        labelEndDate->setObjectName("labelEndDate");

        gridLayout->addWidget(labelEndDate, 8, 1, 1, 1);

        buttonsPanel = new QWidget(AddCampaignDialog);
        buttonsPanel->setObjectName("buttonsPanel");
        horizontalLayout = new QHBoxLayout(buttonsPanel);
        horizontalLayout->setSpacing(8);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer = new QSpacerItem(226, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        addButton = new QPushButton(buttonsPanel);
        addButton->setObjectName("addButton");

        horizontalLayout->addWidget(addButton);

        cancelButton = new QPushButton(buttonsPanel);
        cancelButton->setObjectName("cancelButton");

        horizontalLayout->addWidget(cancelButton);


        gridLayout->addWidget(buttonsPanel, 14, 0, 1, 2);

        campaignStatusComboBox = new QComboBox(AddCampaignDialog);
        campaignStatusComboBox->addItem(QString());
        campaignStatusComboBox->addItem(QString());
        campaignStatusComboBox->addItem(QString());
        campaignStatusComboBox->addItem(QString());
        campaignStatusComboBox->setObjectName("campaignStatusComboBox");

        gridLayout->addWidget(campaignStatusComboBox, 11, 0, 1, 2);

        campaignNameEdit = new QLineEdit(AddCampaignDialog);
        campaignNameEdit->setObjectName("campaignNameEdit");

        gridLayout->addWidget(campaignNameEdit, 3, 0, 1, 2);

        campaignDescriptionEdit = new QTextEdit(AddCampaignDialog);
        campaignDescriptionEdit->setObjectName("campaignDescriptionEdit");

        gridLayout->addWidget(campaignDescriptionEdit, 5, 0, 1, 2);

        dialogTitleLabel = new QLabel(AddCampaignDialog);
        dialogTitleLabel->setObjectName("dialogTitleLabel");
        QFont font;
        font.setPointSize(17);
        font.setBold(true);
        dialogTitleLabel->setFont(font);

        gridLayout->addWidget(dialogTitleLabel, 0, 0, 1, 2);


        retranslateUi(AddCampaignDialog);

        QMetaObject::connectSlotsByName(AddCampaignDialog);
    } // setupUi

    void retranslateUi(QDialog *AddCampaignDialog)
    {
        AddCampaignDialog->setWindowTitle(QCoreApplication::translate("AddCampaignDialog", "\320\235\320\276\320\262\320\260\321\217 \321\200\320\265\320\272\320\273\320\260\320\274\320\275\320\260\321\217 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\217", nullptr));
        clientComboBox->setPlaceholderText(QCoreApplication::translate("AddCampaignDialog", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \320\272\320\273\320\270\320\265\320\275\321\202\320\260", nullptr));
        campaignBudgetSpinBox->setSuffix(QCoreApplication::translate("AddCampaignDialog", "BYN", nullptr));
        labelCampaignName->setText(QCoreApplication::translate("AddCampaignDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        labelStatus->setText(QCoreApplication::translate("AddCampaignDialog", "\320\241\321\202\320\260\321\202\321\203\321\201 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        labelClient->setText(QCoreApplication::translate("AddCampaignDialog", "\320\232\320\273\320\270\320\265\320\275\321\202", nullptr));
        labelStartDate->setText(QCoreApplication::translate("AddCampaignDialog", "\320\224\320\260\321\202\320\260 \320\275\320\260\321\207\320\260\320\273\320\260", nullptr));
        labelBudget->setText(QCoreApplication::translate("AddCampaignDialog", "\320\221\321\216\320\264\320\266\320\265\321\202 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        labelDescription->setText(QCoreApplication::translate("AddCampaignDialog", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265", nullptr));
        labelEndDate->setText(QCoreApplication::translate("AddCampaignDialog", "\320\224\320\260\321\202\320\260 \320\267\320\260\320\262\320\265\321\200\321\210\320\265\320\275\320\270\321\217", nullptr));
        addButton->setText(QCoreApplication::translate("AddCampaignDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddCampaignDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        campaignStatusComboBox->setItemText(0, QCoreApplication::translate("AddCampaignDialog", "\320\227\320\260\320\277\320\273\320\260\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\260", nullptr));
        campaignStatusComboBox->setItemText(1, QCoreApplication::translate("AddCampaignDialog", "\320\220\320\272\321\202\320\270\320\262\320\275\320\260", nullptr));
        campaignStatusComboBox->setItemText(2, QCoreApplication::translate("AddCampaignDialog", "\320\227\320\260\320\262\320\265\321\200\321\210\320\265\320\275\320\260", nullptr));
        campaignStatusComboBox->setItemText(3, QCoreApplication::translate("AddCampaignDialog", "\320\237\321\200\320\270\320\276\321\201\321\202\320\260\320\275\320\276\320\262\320\273\320\265\320\275\320\260", nullptr));

        campaignNameEdit->setPlaceholderText(QCoreApplication::translate("AddCampaignDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        campaignDescriptionEdit->setDocumentTitle(QString());
        campaignDescriptionEdit->setPlaceholderText(QCoreApplication::translate("AddCampaignDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\276\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\270...", nullptr));
        dialogTitleLabel->setText(QCoreApplication::translate("AddCampaignDialog", "\320\235\320\276\320\262\320\260\321\217 \321\200\320\265\320\272\320\273\320\260\320\274\320\275\320\260\321\217 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddCampaignDialog: public Ui_AddCampaignDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDCAMPAIGNDIALOG_H

/********************************************************************************
** Form generated from reading UI file 'addCampaignExpenseDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDCAMPAIGNEXPENSEDIALOG_H
#define UI_ADDCAMPAIGNEXPENSEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AddCampaignExpenseDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *dialogTitleLabel;
    QFrame *titleSeparator;
    QLabel *labelCampaign;
    QLabel *campaignNameValueLabel;
    QLabel *budgetSectionTitleLabel;
    QFrame *budgetInfoPanel;
    QGridLayout *budgetGridLayout;
    QLabel *labelAllocatedAmount;
    QLabel *allocatedAmountValueLabel;
    QLabel *labelSpentAmount;
    QLabel *spentAmountValueLabel;
    QLabel *labelRemainingAmount;
    QLabel *remainingAmountValueLabel;
    QLabel *labelExpenseAmount;
    QDoubleSpinBox *expenseAmountSpinBox;
    QLabel *expenseHintLabel;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *addExpenseButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *AddCampaignExpenseDialog)
    {
        if (AddCampaignExpenseDialog->objectName().isEmpty())
            AddCampaignExpenseDialog->setObjectName("AddCampaignExpenseDialog");
        AddCampaignExpenseDialog->resize(480, 470);
        AddCampaignExpenseDialog->setMinimumSize(QSize(480, 470));
        verticalLayout = new QVBoxLayout(AddCampaignExpenseDialog);
        verticalLayout->setSpacing(7);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 12, 12, 12);
        dialogTitleLabel = new QLabel(AddCampaignExpenseDialog);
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

        titleSeparator = new QFrame(AddCampaignExpenseDialog);
        titleSeparator->setObjectName("titleSeparator");
        titleSeparator->setFrameShadow(QFrame::Shadow::Plain);
        titleSeparator->setFrameShape(QFrame::Shape::HLine);

        verticalLayout->addWidget(titleSeparator);

        labelCampaign = new QLabel(AddCampaignExpenseDialog);
        labelCampaign->setObjectName("labelCampaign");

        verticalLayout->addWidget(labelCampaign);

        campaignNameValueLabel = new QLabel(AddCampaignExpenseDialog);
        campaignNameValueLabel->setObjectName("campaignNameValueLabel");
        campaignNameValueLabel->setWordWrap(true);

        verticalLayout->addWidget(campaignNameValueLabel);

        budgetSectionTitleLabel = new QLabel(AddCampaignExpenseDialog);
        budgetSectionTitleLabel->setObjectName("budgetSectionTitleLabel");

        verticalLayout->addWidget(budgetSectionTitleLabel);

        budgetInfoPanel = new QFrame(AddCampaignExpenseDialog);
        budgetInfoPanel->setObjectName("budgetInfoPanel");
        budgetInfoPanel->setFrameShape(QFrame::Shape::StyledPanel);
        budgetInfoPanel->setFrameShadow(QFrame::Shadow::Plain);
        budgetGridLayout = new QGridLayout(budgetInfoPanel);
        budgetGridLayout->setSpacing(7);
        budgetGridLayout->setObjectName("budgetGridLayout");
        budgetGridLayout->setContentsMargins(10, 8, 10, 8);
        labelAllocatedAmount = new QLabel(budgetInfoPanel);
        labelAllocatedAmount->setObjectName("labelAllocatedAmount");

        budgetGridLayout->addWidget(labelAllocatedAmount, 0, 0, 1, 1);

        allocatedAmountValueLabel = new QLabel(budgetInfoPanel);
        allocatedAmountValueLabel->setObjectName("allocatedAmountValueLabel");
        allocatedAmountValueLabel->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        budgetGridLayout->addWidget(allocatedAmountValueLabel, 0, 1, 1, 1, Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignVCenter);

        labelSpentAmount = new QLabel(budgetInfoPanel);
        labelSpentAmount->setObjectName("labelSpentAmount");

        budgetGridLayout->addWidget(labelSpentAmount, 1, 0, 1, 1);

        spentAmountValueLabel = new QLabel(budgetInfoPanel);
        spentAmountValueLabel->setObjectName("spentAmountValueLabel");
        spentAmountValueLabel->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        budgetGridLayout->addWidget(spentAmountValueLabel, 1, 1, 1, 1, Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignVCenter);

        labelRemainingAmount = new QLabel(budgetInfoPanel);
        labelRemainingAmount->setObjectName("labelRemainingAmount");

        budgetGridLayout->addWidget(labelRemainingAmount, 2, 0, 1, 1);

        remainingAmountValueLabel = new QLabel(budgetInfoPanel);
        remainingAmountValueLabel->setObjectName("remainingAmountValueLabel");
        remainingAmountValueLabel->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        budgetGridLayout->addWidget(remainingAmountValueLabel, 2, 1, 1, 1, Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignVCenter);


        verticalLayout->addWidget(budgetInfoPanel);

        labelExpenseAmount = new QLabel(AddCampaignExpenseDialog);
        labelExpenseAmount->setObjectName("labelExpenseAmount");

        verticalLayout->addWidget(labelExpenseAmount);

        expenseAmountSpinBox = new QDoubleSpinBox(AddCampaignExpenseDialog);
        expenseAmountSpinBox->setObjectName("expenseAmountSpinBox");
        expenseAmountSpinBox->setDecimals(2);
        expenseAmountSpinBox->setMinimum(0.010000000000000);
        expenseAmountSpinBox->setMaximum(1000000000000.000000000000000);
        expenseAmountSpinBox->setSingleStep(10.000000000000000);
        expenseAmountSpinBox->setValue(0.010000000000000);

        verticalLayout->addWidget(expenseAmountSpinBox);

        expenseHintLabel = new QLabel(AddCampaignExpenseDialog);
        expenseHintLabel->setObjectName("expenseHintLabel");
        expenseHintLabel->setWordWrap(true);

        verticalLayout->addWidget(expenseHintLabel);

        buttonsLayout = new QHBoxLayout();
        buttonsLayout->setSpacing(8);
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsLayout->setContentsMargins(0, 4, 0, 0);
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        addExpenseButton = new QPushButton(AddCampaignExpenseDialog);
        addExpenseButton->setObjectName("addExpenseButton");

        buttonsLayout->addWidget(addExpenseButton);

        cancelButton = new QPushButton(AddCampaignExpenseDialog);
        cancelButton->setObjectName("cancelButton");

        buttonsLayout->addWidget(cancelButton);


        verticalLayout->addLayout(buttonsLayout);


        retranslateUi(AddCampaignExpenseDialog);

        QMetaObject::connectSlotsByName(AddCampaignExpenseDialog);
    } // setupUi

    void retranslateUi(QDialog *AddCampaignExpenseDialog)
    {
        AddCampaignExpenseDialog->setWindowTitle(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\224\320\276\320\261\320\260\320\262\320\273\320\265\320\275\320\270\320\265 \321\200\320\260\321\201\321\205\320\276\320\264\320\260", nullptr));
        AddCampaignExpenseDialog->setStyleSheet(QCoreApplication::translate("AddCampaignExpenseDialog", "/* ========================================= */\n"
"/*       ADD CAMPAIGN EXPENSE DIALOG         */\n"
"/* ========================================= */\n"
"\n"
"QDialog#AddCampaignExpenseDialog {\n"
"    background-color: #363b74;\n"
"    color: #FFFFFF;\n"
"    font-family: \"Segoe UI\";\n"
"}\n"
"\n"
"QDialog#AddCampaignExpenseDialog QLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QDialog#AddCampaignExpenseDialog QLabel#dialogTitleLabel {\n"
"    color: #FFFFFF;\n"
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
"    max-height: 1px;\n"
"}\n"
"\n"
"QLabel#labelCampaign,\n"
"QLabel#budgetSectionTitleLabel,\n"
"QLabel#labelAllocatedAmount,\n"
"QLabel#labelSpentAmount,\n"
"QLabel#labelRemainingAmount,\n"
"QLabel#labelExpenseAm"
                        "ount {\n"
"    color: #FFFFFF;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#campaignNameValueLabel {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 8px 10px;\n"
"    min-height: 22px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QFrame#budgetInfoPanel {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 8px;\n"
"}\n"
"\n"
"QFrame#budgetInfoPanel QLabel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"QLabel#allocatedAmountValueLabel,\n"
"QLabel#spentAmountValueLabel,\n"
"QLabel#remainingAmountValueLabel {\n"
"    color: #FFFFFF;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#remainingAmountValueLabel {\n"
"    color: #f4c2d8;\n"
"}\n"
"\n"
"QDoubleSpinBox#expenseAmountSpinBox {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
""
                        "    padding: 6px 8px;\n"
"    min-height: 26px;\n"
"    font-size: 10pt;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QDoubleSpinBox#expenseAmountSpinBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QDoubleSpinBox#expenseAmountSpinBox:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QDoubleSpinBox#expenseAmountSpinBox::up-button,\n"
"QDoubleSpinBox#expenseAmountSpinBox::down-button {\n"
"    background-color: #673888;\n"
"    border: none;\n"
"    width: 18px;\n"
"}\n"
"\n"
"QDoubleSpinBox#expenseAmountSpinBox::up-button:hover,\n"
"QDoubleSpinBox#expenseAmountSpinBox::down-button:hover {\n"
"    background-color: #8050A0;\n"
"}\n"
"\n"
"QLabel#expenseHintLabel {\n"
"    color: #c79dd7;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QWidget#buttonsPanel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"QPushButton#addExpenseButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    b"
                        "order-radius: 6px;\n"
"    padding: 5px 12px;\n"
"    min-width: 110px;\n"
"    min-height: 27px;\n"
"    font-size: 9pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton#addExpenseButton:hover {\n"
"    background-color: #d83f80;\n"
"}\n"
"\n"
"QPushButton#addExpenseButton:pressed {\n"
"    background-color: #b8326b;\n"
"}\n"
"\n"
"QPushButton#cancelButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 6px;\n"
"    padding: 5px 12px;\n"
"    min-width: 70px;\n"
"    min-height: 27px;\n"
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
"", nullptr));
        dialogTitleLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\235\320\276\320\262\321\213\320\271 \321\200\320\260\321\201\321\205\320\276\320\264", nullptr));
        labelCampaign->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\240\320\265\320\272\320\273\320\260\320\274\320\275\320\260\321\217 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\321\217", nullptr));
        campaignNameValueLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\320\276\320\271 \320\272\320\260\320\274\320\277\320\260\320\275\320\270\320\270", nullptr));
        budgetSectionTitleLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\242\320\265\320\272\321\203\321\211\320\270\320\271 \320\261\321\216\320\264\320\266\320\265\321\202", nullptr));
        labelAllocatedAmount->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\222\321\213\320\264\320\265\320\273\320\265\320\275\320\276", nullptr));
        allocatedAmountValueLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\342\200\224 BYN", nullptr));
        labelSpentAmount->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\237\320\276\321\202\321\200\320\260\321\207\320\265\320\275\320\276", nullptr));
        spentAmountValueLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\342\200\224 BYN", nullptr));
        labelRemainingAmount->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\236\321\201\321\202\320\260\321\202\320\276\320\272", nullptr));
        remainingAmountValueLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\342\200\224 BYN", nullptr));
        labelExpenseAmount->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\241\321\203\320\274\320\274\320\260 \321\200\320\260\321\201\321\205\320\276\320\264\320\260", nullptr));
        expenseAmountSpinBox->setSuffix(QCoreApplication::translate("AddCampaignExpenseDialog", " BYN", nullptr));
        expenseHintLabel->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\243\320\272\320\260\320\266\320\270\321\202\320\265 \320\277\320\276\320\273\320\276\320\266\320\270\321\202\320\265\320\273\321\214\320\275\321\203\321\216 \321\201\321\203\320\274\320\274\321\203 \321\200\320\260\321\201\321\205\320\276\320\264\320\260. \320\237\320\276\321\201\320\273\320\265 \320\264\320\276\320\261\320\260\320\262\320\273\320\265\320\275\320\270\321\217 \320\277\320\276\320\272\320\260\320\267\320\260\321\202\320\265\320\273\320\270 \320\261\321\216\320\264\320\266\320\265\321\202\320\260 \320\261\321\203\320\264\321\203\321\202 \320\277\320\265\321\200\320\265\321\201\321\207\320\270\321\202\320\260\320\275\321\213.", nullptr));
        addExpenseButton->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\200\320\260\321\201\321\205\320\276\320\264", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddCampaignExpenseDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddCampaignExpenseDialog: public Ui_AddCampaignExpenseDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDCAMPAIGNEXPENSEDIALOG_H

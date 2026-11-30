/********************************************************************************
** Form generated from reading UI file 'addClientDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDCLIENTDIALOG_H
#define UI_ADDCLIENTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AddClientDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *dialogTitleLabel;
    QFrame *titleSeparator;
    QLabel *labelName;
    QLineEdit *clientNameEdit;
    QLabel *labelContactPerson;
    QLineEdit *contactPersonEdit;
    QLabel *labelPhone;
    QLineEdit *phoneEdit;
    QLabel *labelEmail;
    QLineEdit *emailEdit;
    QWidget *buttonsPanel;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *addButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *AddClientDialog)
    {
        if (AddClientDialog->objectName().isEmpty())
            AddClientDialog->setObjectName("AddClientDialog");
        AddClientDialog->resize(460, 400);
        AddClientDialog->setStyleSheet(QString::fromUtf8("/* \320\236\321\201\320\275\320\276\320\262\320\275\320\276\320\265 \320\276\320\272\320\275\320\276 */\n"
"QDialog#AddClientDialog {\n"
"    background-color: #363b74;\n"
"    color: #FFFFFF;\n"
"    font-family: \"Segoe UI\";\n"
"}\n"
"\n"
"/* \320\222\321\201\320\265 \320\275\320\260\320\264\320\277\320\270\321\201\320\270 */\n"
"QDialog#AddClientDialog QLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 */\n"
"QDialog#AddClientDialog QLabel#dialogTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 18pt;\n"
"    font-weight: bold;\n"
"    padding: 2px 0px;\n"
"}\n"
"\n"
"/* \320\237\320\276\320\264\320\277\320\270\321\201\320\270 \320\277\320\276\320\273\320\265\320\271 */\n"
"QLabel#labelName,\n"
"QLabel#labelContactPerson,\n"
"QLabel#labelPhone,\n"
"QLabel#labelEmail {\n"
"    color: #F"
                        "FFFFF;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \320\237\320\276\320\273\321\217 \320\262\320\262\320\276\320\264\320\260 */\n"
"QLineEdit#clientNameEdit,\n"
"QLineEdit#contactPersonEdit,\n"
"QLineEdit#phoneEdit,\n"
"QLineEdit#emailEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px 10px;\n"
"    min-height: 22px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"/* \320\237\320\276\320\273\321\217 \320\277\321\200\320\270 \320\275\320\260\320\262\320\265\320\264\320\265\320\275\320\270\320\270 */\n"
"QLineEdit#clientNameEdit:hover,\n"
"QLineEdit#contactPersonEdit:hover,\n"
"QLineEdit#phoneEdit:hover,\n"
"QLineEdit#emailEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"/* \320\237\320\276\320\273\321\217 \320\262 \321\204\320\276\320\272\321\203\321\201\320\265 */\n"
"QLineEdit#clientNameEdit:focus,\n"
"QLineEdit#contactPersonEdit:focus,\n"
"QLineEdit#phoneEdit:focus,\n"
"QLineEdit#"
                        "emailEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \320\264\320\276\320\261\320\260\320\262\320\273\320\265\320\275\320\270\321\217 */\n"
"QPushButton#addButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 7px;\n"
"    padding: 5px 12px;\n"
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
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \320\276\321\202\320\274\320\265\320\275\321\213 */\n"
"QPushButton#cancelButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 5px 12px;\n"
"    min-width: 70px;\n"
"    min-height: 27px;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QPus"
                        "hButton#cancelButton:hover {\n"
"    background-color: #8050A0;\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QPushButton#cancelButton:pressed {\n"
"    background-color: #4d1b7b;\n"
"}\n"
"\n"
"/* \320\240\320\260\320\267\320\264\320\265\320\273\320\270\321\202\320\265\320\273\321\214\320\275\320\260\321\217 \320\273\320\270\320\275\320\270\321\217 */\n"
"QFrame#titleSeparator {\n"
"    border: none;\n"
"    border-top: 1px solid #8050A0;\n"
"}\n"
""));
        verticalLayout = new QVBoxLayout(AddClientDialog);
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 12, 12, 12);
        dialogTitleLabel = new QLabel(AddClientDialog);
        dialogTitleLabel->setObjectName("dialogTitleLabel");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(dialogTitleLabel->sizePolicy().hasHeightForWidth());
        dialogTitleLabel->setSizePolicy(sizePolicy);
        QFont font;
        font.setPointSize(18);
        font.setBold(true);
        dialogTitleLabel->setFont(font);

        verticalLayout->addWidget(dialogTitleLabel);

        titleSeparator = new QFrame(AddClientDialog);
        titleSeparator->setObjectName("titleSeparator");
        titleSeparator->setFrameShadow(QFrame::Shadow::Plain);
        titleSeparator->setFrameShape(QFrame::Shape::HLine);

        verticalLayout->addWidget(titleSeparator);

        labelName = new QLabel(AddClientDialog);
        labelName->setObjectName("labelName");
        QFont font1;
        font1.setPointSize(10);
        font1.setBold(true);
        labelName->setFont(font1);

        verticalLayout->addWidget(labelName);

        clientNameEdit = new QLineEdit(AddClientDialog);
        clientNameEdit->setObjectName("clientNameEdit");

        verticalLayout->addWidget(clientNameEdit);

        labelContactPerson = new QLabel(AddClientDialog);
        labelContactPerson->setObjectName("labelContactPerson");
        labelContactPerson->setFont(font1);

        verticalLayout->addWidget(labelContactPerson);

        contactPersonEdit = new QLineEdit(AddClientDialog);
        contactPersonEdit->setObjectName("contactPersonEdit");

        verticalLayout->addWidget(contactPersonEdit);

        labelPhone = new QLabel(AddClientDialog);
        labelPhone->setObjectName("labelPhone");
        labelPhone->setFont(font1);

        verticalLayout->addWidget(labelPhone);

        phoneEdit = new QLineEdit(AddClientDialog);
        phoneEdit->setObjectName("phoneEdit");

        verticalLayout->addWidget(phoneEdit);

        labelEmail = new QLabel(AddClientDialog);
        labelEmail->setObjectName("labelEmail");
        labelEmail->setFont(font1);

        verticalLayout->addWidget(labelEmail);

        emailEdit = new QLineEdit(AddClientDialog);
        emailEdit->setObjectName("emailEdit");

        verticalLayout->addWidget(emailEdit);

        buttonsPanel = new QWidget(AddClientDialog);
        buttonsPanel->setObjectName("buttonsPanel");
        sizePolicy.setHeightForWidth(buttonsPanel->sizePolicy().hasHeightForWidth());
        buttonsPanel->setSizePolicy(sizePolicy);
        horizontalLayout = new QHBoxLayout(buttonsPanel);
        horizontalLayout->setSpacing(8);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer = new QSpacerItem(227, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        addButton = new QPushButton(buttonsPanel);
        addButton->setObjectName("addButton");

        horizontalLayout->addWidget(addButton);

        cancelButton = new QPushButton(buttonsPanel);
        cancelButton->setObjectName("cancelButton");

        horizontalLayout->addWidget(cancelButton);


        verticalLayout->addWidget(buttonsPanel);


        retranslateUi(AddClientDialog);

        QMetaObject::connectSlotsByName(AddClientDialog);
    } // setupUi

    void retranslateUi(QDialog *AddClientDialog)
    {
        AddClientDialog->setWindowTitle(QCoreApplication::translate("AddClientDialog", "\320\235\320\276\320\262\321\213\320\271 \320\272\320\273\320\270\320\265\320\275\321\202", nullptr));
        dialogTitleLabel->setText(QCoreApplication::translate("AddClientDialog", "\320\235\320\276\320\262\321\213\320\271 \320\272\320\273\320\270\320\265\320\275\321\202", nullptr));
        labelName->setText(QCoreApplication::translate("AddClientDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\276\321\200\320\263\320\260\320\275\320\270\320\267\320\260\321\206\320\270\320\270", nullptr));
        clientNameEdit->setPlaceholderText(QCoreApplication::translate("AddClientDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \320\276\321\200\320\263\320\260\320\275\320\270\320\267\320\260\321\206\320\270\320\270", nullptr));
        labelContactPerson->setText(QCoreApplication::translate("AddClientDialog", "\320\232\320\276\320\275\321\202\320\260\320\272\321\202\320\275\320\276\320\265 \320\273\320\270\321\206\320\276", nullptr));
        contactPersonEdit->setPlaceholderText(QCoreApplication::translate("AddClientDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\244\320\230\320\236", nullptr));
        labelPhone->setText(QCoreApplication::translate("AddClientDialog", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        phoneEdit->setPlaceholderText(QCoreApplication::translate("AddClientDialog", "+375 ...", nullptr));
        labelEmail->setText(QCoreApplication::translate("AddClientDialog", "Email", nullptr));
        emailEdit->setPlaceholderText(QCoreApplication::translate("AddClientDialog", "example@mail.com", nullptr));
        addButton->setText(QCoreApplication::translate("AddClientDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddClientDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddClientDialog: public Ui_AddClientDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDCLIENTDIALOG_H

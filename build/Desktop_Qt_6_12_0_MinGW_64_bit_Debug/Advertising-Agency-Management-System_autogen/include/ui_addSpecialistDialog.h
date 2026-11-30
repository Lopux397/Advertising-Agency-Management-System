/********************************************************************************
** Form generated from reading UI file 'addSpecialistDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDSPECIALISTDIALOG_H
#define UI_ADDSPECIALISTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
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

class Ui_AddSpecialistDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *dialogTitleLabel;
    QFrame *titleSeparator;
    QLabel *labelName;
    QLineEdit *specialistNameEdit;
    QLabel *labelSpecialization;
    QComboBox *specializationComboBox;
    QLabel *labelPhone;
    QLineEdit *phoneEdit;
    QLabel *labelEmail;
    QLineEdit *emailEdit;
    QWidget *buttonsPanel;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *addButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *AddSpecialistDialog)
    {
        if (AddSpecialistDialog->objectName().isEmpty())
            AddSpecialistDialog->setObjectName("AddSpecialistDialog");
        AddSpecialistDialog->resize(460, 400);
        AddSpecialistDialog->setStyleSheet(QString::fromUtf8("/* ========================================= */\n"
"/*          ADD SPECIALIST DIALOG            */\n"
"/* ========================================= */\n"
"\n"
"/* \320\236\321\201\320\275\320\276\320\262\320\275\320\276\320\265 \320\276\320\272\320\275\320\276 */\n"
"QDialog#AddSpecialistDialog {\n"
"    background-color: #363b74;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                  \320\227\320\220\320\223\320\236\320\233\320\236\320\222\320\236\320\232                */\n"
"/* ========================================= */\n"
"\n"
"QLabel#dialogTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 18pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \320\240\320\260\320\267\320\264\320\265\320\273\320\270\321\202\320\265\320\273\321\214\320\275\320\260\321\217 \320\273\320\270\320\275\320\270\321\217 */\n"
"QFrame#titleSeparator {\n"
"    background-col"
                        "or: transparent;\n"
"    border: none;\n"
"    border-top: 1px solid #8050A0;\n"
"    max-height: 1px;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                   \320\237\320\236\320\224\320\237\320\230\320\241\320\230                 */\n"
"/* ========================================= */\n"
"\n"
"QLabel#labelName,\n"
"QLabel#labelSpecialization,\n"
"QLabel#labelPhone,\n"
"QLabel#labelEmail {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 10pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*                 \320\237\320\236\320\233\320\257 \320\222\320\222\320\236\320\224\320\220                */\n"
"/* ========================================= */\n"
"\n"
"QLineEdit#specialistNameEdit,\n"
"QLineEdit#phoneEdit,\n"
"QLineEdit#emailEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px "
                        "10px;\n"
"    min-height: 22px;\n"
"    font-size: 10pt;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QLineEdit#specialistNameEdit:hover,\n"
"QLineEdit#phoneEdit:hover,\n"
"QLineEdit#emailEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QLineEdit#specialistNameEdit:focus,\n"
"QLineEdit#phoneEdit:focus,\n"
"QLineEdit#emailEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* ========================================= */\n"
"/*          \320\240\320\220\320\241\320\232\320\240\320\253\320\242\320\253\320\231 \320\241\320\237\320\230\320\241\320\236\320\232                 */\n"
"/* ========================================= */\n"
"\n"
"/* ========================================= */\n"
"/*             \320\222\320\253\320\237\320\220\320\224\320\220\320\256\320\251\320\230\320\231 \320\241\320\237\320\230\320\241\320\236\320\232             */\n"
"/* ========================================= */\n"
"\n"
"QComboBox#specializationComboBox {\n"
""
                        "    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 7px 10px;\n"
"    min-height: 24px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QComboBox#specializationComboBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QComboBox#specializationComboBox:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \321\200\320\260\321\201\320\272\321\200\321\213\321\202\320\270\321\217 */\n"
"QComboBox#specializationComboBox::drop-down {\n"
"    border: none;\n"
"    width: 28px;\n"
"}\n"
"\n"
"/* \320\240\320\260\321\201\320\272\321\200\321\213\321\202\321\213\320\271 \321\201\320\277\320\270\321\201\320\276\320\272 */\n"
"QComboBox#specializationComboBox QAbstractItemView {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    outline: none;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"/* =="
                        "======================================= */\n"
"/*                \320\237\320\220\320\235\320\225\320\233\320\254 \320\232\320\235\320\236\320\237\320\236\320\232              */\n"
"/* ========================================= */\n"
"\n"
"QWidget#buttonsPanel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \320\276\321\202\320\274\320\265\320\275\321\213 */\n"
"QPushButton#cancelButton {\n"
"    background-color: #673888;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-height: 24px;\n"
"    font-size: 9pt;\n"
"}\n"
"\n"
"QPushButton#cancelButton:hover {\n"
"    background-color: #8050A0;\n"
"}\n"
"\n"
"QPushButton#cancelButton:pressed {\n"
"    background-color: #4d1b7b;\n"
"}\n"
"\n"
"/* \320\232\320\275\320\276\320\277\320\272\320\260 \320\264\320\276\320\261\320\260\320\262\320\273\320\265\320\275\320\270\321\217 */\n"
"QPushButton#addButton {\n"
" "
                        "   background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-height: 24px;\n"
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
"}"));
        verticalLayout = new QVBoxLayout(AddSpecialistDialog);
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 12, 12, 12);
        dialogTitleLabel = new QLabel(AddSpecialistDialog);
        dialogTitleLabel->setObjectName("dialogTitleLabel");

        verticalLayout->addWidget(dialogTitleLabel);

        titleSeparator = new QFrame(AddSpecialistDialog);
        titleSeparator->setObjectName("titleSeparator");
        titleSeparator->setFrameShape(QFrame::Shape::HLine);
        titleSeparator->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout->addWidget(titleSeparator);

        labelName = new QLabel(AddSpecialistDialog);
        labelName->setObjectName("labelName");

        verticalLayout->addWidget(labelName);

        specialistNameEdit = new QLineEdit(AddSpecialistDialog);
        specialistNameEdit->setObjectName("specialistNameEdit");

        verticalLayout->addWidget(specialistNameEdit);

        labelSpecialization = new QLabel(AddSpecialistDialog);
        labelSpecialization->setObjectName("labelSpecialization");

        verticalLayout->addWidget(labelSpecialization);

        specializationComboBox = new QComboBox(AddSpecialistDialog);
        specializationComboBox->addItem(QString());
        specializationComboBox->addItem(QString());
        specializationComboBox->addItem(QString());
        specializationComboBox->addItem(QString());
        specializationComboBox->setObjectName("specializationComboBox");

        verticalLayout->addWidget(specializationComboBox);

        labelPhone = new QLabel(AddSpecialistDialog);
        labelPhone->setObjectName("labelPhone");

        verticalLayout->addWidget(labelPhone);

        phoneEdit = new QLineEdit(AddSpecialistDialog);
        phoneEdit->setObjectName("phoneEdit");

        verticalLayout->addWidget(phoneEdit);

        labelEmail = new QLabel(AddSpecialistDialog);
        labelEmail->setObjectName("labelEmail");

        verticalLayout->addWidget(labelEmail);

        emailEdit = new QLineEdit(AddSpecialistDialog);
        emailEdit->setObjectName("emailEdit");

        verticalLayout->addWidget(emailEdit);

        buttonsPanel = new QWidget(AddSpecialistDialog);
        buttonsPanel->setObjectName("buttonsPanel");
        horizontalLayout = new QHBoxLayout(buttonsPanel);
        horizontalLayout->setSpacing(8);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer = new QSpacerItem(243, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        addButton = new QPushButton(buttonsPanel);
        addButton->setObjectName("addButton");

        horizontalLayout->addWidget(addButton);

        cancelButton = new QPushButton(buttonsPanel);
        cancelButton->setObjectName("cancelButton");

        horizontalLayout->addWidget(cancelButton);


        verticalLayout->addWidget(buttonsPanel);


        retranslateUi(AddSpecialistDialog);

        QMetaObject::connectSlotsByName(AddSpecialistDialog);
    } // setupUi

    void retranslateUi(QDialog *AddSpecialistDialog)
    {
        AddSpecialistDialog->setWindowTitle(QCoreApplication::translate("AddSpecialistDialog", "\320\235\320\276\320\262\321\213\320\271 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202", nullptr));
        dialogTitleLabel->setText(QCoreApplication::translate("AddSpecialistDialog", "\320\235\320\276\320\262\321\213\320\271 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202", nullptr));
        labelName->setText(QCoreApplication::translate("AddSpecialistDialog", "\320\230\320\274\321\217 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\260", nullptr));
        specialistNameEdit->setPlaceholderText(QCoreApplication::translate("AddSpecialistDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\270\320\274\321\217", nullptr));
        labelSpecialization->setText(QCoreApplication::translate("AddSpecialistDialog", "\320\241\320\277\320\265\321\206\320\270\320\260\320\273\320\270\320\267\320\260\321\206\320\270\321\217", nullptr));
        specializationComboBox->setItemText(0, QCoreApplication::translate("AddSpecialistDialog", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\320\267\320\260\321\206\320\270\321\216", nullptr));
        specializationComboBox->setItemText(1, QCoreApplication::translate("AddSpecialistDialog", "\320\224\320\270\320\267\320\260\320\271\320\275\320\265\321\200", nullptr));
        specializationComboBox->setItemText(2, QCoreApplication::translate("AddSpecialistDialog", "\320\234\320\260\321\200\320\272\320\265\321\202\320\276\320\273\320\276\320\263", nullptr));
        specializationComboBox->setItemText(3, QCoreApplication::translate("AddSpecialistDialog", "\320\232\320\276\320\277\320\270\321\200\320\260\320\271\321\202\320\265\321\200", nullptr));

        specializationComboBox->setPlaceholderText(QCoreApplication::translate("AddSpecialistDialog", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\320\267\320\260\321\206\320\270\321\216", nullptr));
        labelPhone->setText(QCoreApplication::translate("AddSpecialistDialog", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        phoneEdit->setPlaceholderText(QCoreApplication::translate("AddSpecialistDialog", "+375 ...", nullptr));
        labelEmail->setText(QCoreApplication::translate("AddSpecialistDialog", "Email", nullptr));
        emailEdit->setPlaceholderText(QCoreApplication::translate("AddSpecialistDialog", "example@mail.com", nullptr));
        addButton->setText(QCoreApplication::translate("AddSpecialistDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddSpecialistDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddSpecialistDialog: public Ui_AddSpecialistDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDSPECIALISTDIALOG_H

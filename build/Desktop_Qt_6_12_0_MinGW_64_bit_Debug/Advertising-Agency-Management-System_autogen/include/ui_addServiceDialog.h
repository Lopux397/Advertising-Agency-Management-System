/********************************************************************************
** Form generated from reading UI file 'addServiceDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDSERVICEDIALOG_H
#define UI_ADDSERVICEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AddServiceDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *dialogTitleLabel;
    QFrame *titleSeparator;
    QLabel *labelServiceType;
    QComboBox *serviceTypeComboBox;
    QLabel *labelServiceName;
    QLineEdit *serviceNameEdit;
    QLabel *labelServiceDescription;
    QTextEdit *serviceDescriptionEdit;
    QLabel *labelSpecialists;
    QListWidget *specialistsListWidget;
    QLabel *specialistsHintLabel;
    QLabel *parametersTitleLabel;
    QStackedWidget *serviceParametersStack;
    QWidget *designParametersPage;
    QGridLayout *designParametersLayout;
    QLabel *labelDesignPricePerUnit;
    QLabel *labelDesignQuantity;
    QDoubleSpinBox *designPricePerUnitSpinBox;
    QSpinBox *designQuantitySpinBox;
    QLabel *labelDesignComplexity;
    QComboBox *designComplexityComboBox;
    QWidget *copywritingParametersPage;
    QGridLayout *copywritingParametersLayout;
    QLabel *labelPricePerThousandWords;
    QLabel *labelWordCount;
    QDoubleSpinBox *pricePerThousandWordsSpinBox;
    QSpinBox *wordCountSpinBox;
    QWidget *promotionParametersPage;
    QGridLayout *promotionParametersLayout;
    QLabel *labelPricePerChannel;
    QLabel *labelChannelCount;
    QDoubleSpinBox *pricePerChannelSpinBox;
    QSpinBox *channelCountSpinBox;
    QLabel *labelDurationMonths;
    QSpinBox *durationMonthsSpinBox;
    QWidget *serviceCostPanel;
    QHBoxLayout *serviceCostLayout;
    QLabel *serviceCostTitleLabel;
    QSpacerItem *serviceCostSpacer;
    QLabel *serviceCostValueLabel;
    QWidget *buttonsPanel;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *addButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *AddServiceDialog)
    {
        if (AddServiceDialog->objectName().isEmpty())
            AddServiceDialog->setObjectName("AddServiceDialog");
        AddServiceDialog->resize(620, 700);
        AddServiceDialog->setMinimumSize(QSize(580, 660));
        AddServiceDialog->setStyleSheet(QString::fromUtf8("/* ========================================= */\n"
"/*             ADD SERVICE DIALOG            */\n"
"/* ========================================= */\n"
"\n"
"QDialog#AddServiceDialog {\n"
"    background-color: #363b74;\n"
"    color: #FFFFFF;\n"
"    font-family: \"Segoe UI\";\n"
"}\n"
"\n"
"/* \320\227\320\260\320\263\320\276\320\273\320\276\320\262\320\276\320\272 */\n"
"QDialog#AddServiceDialog QLabel#dialogTitleLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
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
"/* \320\237\320\276\320\264\320\277\320\270\321\201\320\270 */\n"
"QDialog#AddServiceDialog QLabel {\n"
"    background-color: transparent;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QLabel#labelServiceType,\n"
""
                        "QLabel#labelServiceName,\n"
"QLabel#labelServiceDescription,\n"
"QLabel#labelSpecialists,\n"
"QLabel#parametersTitleLabel,\n"
"QLabel#serviceCostTitleLabel {\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#specialistsHintLabel {\n"
"    color: #c79dd7;\n"
"    font-size: 8pt;\n"
"}\n"
"\n"
"QLabel#serviceCostValueLabel {\n"
"    color: #FFFFFF;\n"
"    font-size: 12pt;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \320\237\320\276\320\273\321\217 \320\262\320\262\320\276\320\264\320\260 */\n"
"QLineEdit#serviceNameEdit,\n"
"QTextEdit#serviceDescriptionEdit {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 6px 9px;\n"
"    font-size: 10pt;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QLineEdit#serviceNameEdit {\n"
"    min-height: 22px;\n"
"    max-height: 32px;\n"
"}\n"
"\n"
"QTextEdit#serviceDescriptionEdit {\n"
"    min-height: 54px;\n"
"    max-height: 60px;\n"
"}\n"
"\n"
""
                        "QLineEdit#serviceNameEdit:hover,\n"
"QTextEdit#serviceDescriptionEdit:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QLineEdit#serviceNameEdit:focus,\n"
"QTextEdit#serviceDescriptionEdit:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"/* \320\222\321\213\320\277\320\260\320\264\320\260\321\216\321\211\320\270\320\265 \321\201\320\277\320\270\321\201\320\272\320\270 */\n"
"QComboBox#serviceTypeComboBox,\n"
"QComboBox#designComplexityComboBox {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 5px 9px;\n"
"    min-height: 24px;\n"
"    max-height: 32px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QComboBox#serviceTypeComboBox:hover,\n"
"QComboBox#designComplexityComboBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QComboBox#serviceTypeComboBox:focus,\n"
"QComboBox#designComplexityComboBox:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QComboBox::drop-down {\n"
"    border: none;\n"
""
                        "    width: 26px;\n"
"}\n"
"\n"
"QComboBox QAbstractItemView {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    outline: none;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\241\320\277\320\270\321\201\320\276\320\272 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\276\320\262 */\n"
"QListWidget#specialistsListWidget {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 3px;\n"
"    font-size: 9pt;\n"
"    outline: none;\n"
"    selection-background-color: #ef4f91;\n"
"    selection-color: #FFFFFF;\n"
"}\n"
"\n"
"QListWidget#specialistsListWidget::item {\n"
"    padding: 3px 6px;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QListWidget#specialistsListWidget::item:hover {\n"
"    background-color: #673888;\n"
"}\n"
"\n"
"QListWidget#specialistsListWidget::item:selected {\n"
"    backgro"
                        "und-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"/* \320\247\320\270\321\201\320\273\320\276\320\262\321\213\320\265 \320\277\320\276\320\273\321\217 */\n"
"QSpinBox,\n"
"QDoubleSpinBox {\n"
"    background-color: #41467e;\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"    padding: 5px 8px;\n"
"    min-height: 24px;\n"
"    max-height: 32px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QSpinBox:hover,\n"
"QDoubleSpinBox:hover {\n"
"    border: 1px solid #a477bd;\n"
"}\n"
"\n"
"QSpinBox:focus,\n"
"QDoubleSpinBox:focus {\n"
"    border: 1px solid #ef4f91;\n"
"}\n"
"\n"
"QSpinBox::up-button,\n"
"QSpinBox::down-button,\n"
"QDoubleSpinBox::up-button,\n"
"QDoubleSpinBox::down-button {\n"
"    background-color: #673888;\n"
"    border: none;\n"
"    width: 18px;\n"
"}\n"
"\n"
"QSpinBox::up-button:hover,\n"
"QSpinBox::down-button:hover,\n"
"QDoubleSpinBox::up-button:hover,\n"
"QDoubleSpinBox::down-button:hover {\n"
"    background-color: #8050A0;\n"
"}\n"
"\n"
"/* \320\241"
                        "\321\202\321\200\320\260\320\275\320\270\321\206\321\213 \320\277\320\260\321\200\320\260\320\274\320\265\321\202\321\200\320\276\320\262 */\n"
"QStackedWidget#serviceParametersStack,\n"
"QWidget#designParametersPage,\n"
"QWidget#copywritingParametersPage,\n"
"QWidget#promotionParametersPage {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"/* \320\237\320\260\320\275\320\265\320\273\321\214 \321\201\321\202\320\276\320\270\320\274\320\276\321\201\321\202\320\270 */\n"
"QWidget#serviceCostPanel {\n"
"    background-color: #4d1b7b;\n"
"    border: 1px solid #8050A0;\n"
"    border-radius: 7px;\n"
"}\n"
"\n"
"/* \320\237\320\260\320\275\320\265\320\273\321\214 \320\272\320\275\320\276\320\277\320\276\320\272 */\n"
"QWidget#buttonsPanel {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"}\n"
"\n"
"QPushButton#addButton {\n"
"    background-color: #ef4f91;\n"
"    color: #FFFFFF;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 4px 12px;\n"
"    min-wid"
                        "th: 75px;\n"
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
"}"));
        verticalLayout = new QVBoxLayout(AddServiceDialog);
        verticalLayout->setSpacing(5);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 10, 12, 10);
        dialogTitleLabel = new QLabel(AddServiceDialog);
        dialogTitleLabel->setObjectName("dialogTitleLabel");

        verticalLayout->addWidget(dialogTitleLabel);

        titleSeparator = new QFrame(AddServiceDialog);
        titleSeparator->setObjectName("titleSeparator");
        titleSeparator->setFrameShape(QFrame::Shape::HLine);
        titleSeparator->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout->addWidget(titleSeparator);

        labelServiceType = new QLabel(AddServiceDialog);
        labelServiceType->setObjectName("labelServiceType");

        verticalLayout->addWidget(labelServiceType);

        serviceTypeComboBox = new QComboBox(AddServiceDialog);
        serviceTypeComboBox->addItem(QString());
        serviceTypeComboBox->addItem(QString());
        serviceTypeComboBox->addItem(QString());
        serviceTypeComboBox->setObjectName("serviceTypeComboBox");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(serviceTypeComboBox->sizePolicy().hasHeightForWidth());
        serviceTypeComboBox->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(serviceTypeComboBox);

        labelServiceName = new QLabel(AddServiceDialog);
        labelServiceName->setObjectName("labelServiceName");

        verticalLayout->addWidget(labelServiceName);

        serviceNameEdit = new QLineEdit(AddServiceDialog);
        serviceNameEdit->setObjectName("serviceNameEdit");

        verticalLayout->addWidget(serviceNameEdit);

        labelServiceDescription = new QLabel(AddServiceDialog);
        labelServiceDescription->setObjectName("labelServiceDescription");

        verticalLayout->addWidget(labelServiceDescription);

        serviceDescriptionEdit = new QTextEdit(AddServiceDialog);
        serviceDescriptionEdit->setObjectName("serviceDescriptionEdit");
        serviceDescriptionEdit->setMinimumSize(QSize(0, 54));
        serviceDescriptionEdit->setMaximumSize(QSize(16777215, 60));
        serviceDescriptionEdit->setAcceptRichText(false);

        verticalLayout->addWidget(serviceDescriptionEdit);

        labelSpecialists = new QLabel(AddServiceDialog);
        labelSpecialists->setObjectName("labelSpecialists");

        verticalLayout->addWidget(labelSpecialists);

        specialistsListWidget = new QListWidget(AddServiceDialog);
        specialistsListWidget->setObjectName("specialistsListWidget");
        specialistsListWidget->setMinimumSize(QSize(0, 68));
        specialistsListWidget->setMaximumSize(QSize(16777215, 76));
        specialistsListWidget->setSelectionMode(QAbstractItemView::SelectionMode::ExtendedSelection);
        specialistsListWidget->setUniformItemSizes(true);

        verticalLayout->addWidget(specialistsListWidget);

        specialistsHintLabel = new QLabel(AddServiceDialog);
        specialistsHintLabel->setObjectName("specialistsHintLabel");

        verticalLayout->addWidget(specialistsHintLabel);

        parametersTitleLabel = new QLabel(AddServiceDialog);
        parametersTitleLabel->setObjectName("parametersTitleLabel");

        verticalLayout->addWidget(parametersTitleLabel);

        serviceParametersStack = new QStackedWidget(AddServiceDialog);
        serviceParametersStack->setObjectName("serviceParametersStack");
        serviceParametersStack->setMinimumSize(QSize(0, 126));
        serviceParametersStack->setMaximumSize(QSize(16777215, 142));
        designParametersPage = new QWidget();
        designParametersPage->setObjectName("designParametersPage");
        designParametersLayout = new QGridLayout(designParametersPage);
        designParametersLayout->setObjectName("designParametersLayout");
        designParametersLayout->setHorizontalSpacing(10);
        designParametersLayout->setVerticalSpacing(4);
        designParametersLayout->setContentsMargins(0, 2, 0, 2);
        labelDesignPricePerUnit = new QLabel(designParametersPage);
        labelDesignPricePerUnit->setObjectName("labelDesignPricePerUnit");

        designParametersLayout->addWidget(labelDesignPricePerUnit, 0, 0, 1, 1);

        labelDesignQuantity = new QLabel(designParametersPage);
        labelDesignQuantity->setObjectName("labelDesignQuantity");

        designParametersLayout->addWidget(labelDesignQuantity, 0, 1, 1, 1);

        designPricePerUnitSpinBox = new QDoubleSpinBox(designParametersPage);
        designPricePerUnitSpinBox->setObjectName("designPricePerUnitSpinBox");
        designPricePerUnitSpinBox->setDecimals(2);
        designPricePerUnitSpinBox->setMinimum(0.000000000000000);
        designPricePerUnitSpinBox->setMaximum(1000000000.000000000000000);
        designPricePerUnitSpinBox->setSingleStep(1.000000000000000);
        designPricePerUnitSpinBox->setValue(0.000000000000000);

        designParametersLayout->addWidget(designPricePerUnitSpinBox, 1, 0, 1, 1);

        designQuantitySpinBox = new QSpinBox(designParametersPage);
        designQuantitySpinBox->setObjectName("designQuantitySpinBox");
        designQuantitySpinBox->setMinimum(1);
        designQuantitySpinBox->setMaximum(1000000);
        designQuantitySpinBox->setValue(1);

        designParametersLayout->addWidget(designQuantitySpinBox, 1, 1, 1, 1);

        labelDesignComplexity = new QLabel(designParametersPage);
        labelDesignComplexity->setObjectName("labelDesignComplexity");

        designParametersLayout->addWidget(labelDesignComplexity, 2, 0, 1, 2);

        designComplexityComboBox = new QComboBox(designParametersPage);
        designComplexityComboBox->addItem(QString());
        designComplexityComboBox->addItem(QString());
        designComplexityComboBox->addItem(QString());
        designComplexityComboBox->setObjectName("designComplexityComboBox");

        designParametersLayout->addWidget(designComplexityComboBox, 3, 0, 1, 2);

        serviceParametersStack->addWidget(designParametersPage);
        copywritingParametersPage = new QWidget();
        copywritingParametersPage->setObjectName("copywritingParametersPage");
        copywritingParametersLayout = new QGridLayout(copywritingParametersPage);
        copywritingParametersLayout->setObjectName("copywritingParametersLayout");
        copywritingParametersLayout->setHorizontalSpacing(10);
        copywritingParametersLayout->setVerticalSpacing(4);
        copywritingParametersLayout->setContentsMargins(0, 2, 0, 2);
        labelPricePerThousandWords = new QLabel(copywritingParametersPage);
        labelPricePerThousandWords->setObjectName("labelPricePerThousandWords");

        copywritingParametersLayout->addWidget(labelPricePerThousandWords, 0, 0, 1, 1);

        labelWordCount = new QLabel(copywritingParametersPage);
        labelWordCount->setObjectName("labelWordCount");

        copywritingParametersLayout->addWidget(labelWordCount, 0, 1, 1, 1);

        pricePerThousandWordsSpinBox = new QDoubleSpinBox(copywritingParametersPage);
        pricePerThousandWordsSpinBox->setObjectName("pricePerThousandWordsSpinBox");
        pricePerThousandWordsSpinBox->setDecimals(2);
        pricePerThousandWordsSpinBox->setMinimum(0.000000000000000);
        pricePerThousandWordsSpinBox->setMaximum(1000000000.000000000000000);
        pricePerThousandWordsSpinBox->setSingleStep(1.000000000000000);
        pricePerThousandWordsSpinBox->setValue(0.000000000000000);

        copywritingParametersLayout->addWidget(pricePerThousandWordsSpinBox, 1, 0, 1, 1);

        wordCountSpinBox = new QSpinBox(copywritingParametersPage);
        wordCountSpinBox->setObjectName("wordCountSpinBox");
        wordCountSpinBox->setMinimum(1);
        wordCountSpinBox->setMaximum(100000000);
        wordCountSpinBox->setValue(1000);

        copywritingParametersLayout->addWidget(wordCountSpinBox, 1, 1, 1, 1);

        serviceParametersStack->addWidget(copywritingParametersPage);
        promotionParametersPage = new QWidget();
        promotionParametersPage->setObjectName("promotionParametersPage");
        promotionParametersLayout = new QGridLayout(promotionParametersPage);
        promotionParametersLayout->setObjectName("promotionParametersLayout");
        promotionParametersLayout->setHorizontalSpacing(8);
        promotionParametersLayout->setVerticalSpacing(4);
        promotionParametersLayout->setContentsMargins(0, 2, 0, 2);
        labelPricePerChannel = new QLabel(promotionParametersPage);
        labelPricePerChannel->setObjectName("labelPricePerChannel");

        promotionParametersLayout->addWidget(labelPricePerChannel, 0, 0, 1, 1);

        labelChannelCount = new QLabel(promotionParametersPage);
        labelChannelCount->setObjectName("labelChannelCount");

        promotionParametersLayout->addWidget(labelChannelCount, 0, 1, 1, 1);

        pricePerChannelSpinBox = new QDoubleSpinBox(promotionParametersPage);
        pricePerChannelSpinBox->setObjectName("pricePerChannelSpinBox");
        pricePerChannelSpinBox->setDecimals(2);
        pricePerChannelSpinBox->setMinimum(0.000000000000000);
        pricePerChannelSpinBox->setMaximum(1000000000.000000000000000);
        pricePerChannelSpinBox->setSingleStep(1.000000000000000);
        pricePerChannelSpinBox->setValue(0.000000000000000);

        promotionParametersLayout->addWidget(pricePerChannelSpinBox, 1, 0, 1, 1);

        channelCountSpinBox = new QSpinBox(promotionParametersPage);
        channelCountSpinBox->setObjectName("channelCountSpinBox");
        channelCountSpinBox->setMinimum(1);
        channelCountSpinBox->setMaximum(1000000);
        channelCountSpinBox->setValue(1);

        promotionParametersLayout->addWidget(channelCountSpinBox, 1, 1, 1, 1);

        labelDurationMonths = new QLabel(promotionParametersPage);
        labelDurationMonths->setObjectName("labelDurationMonths");

        promotionParametersLayout->addWidget(labelDurationMonths, 2, 0, 1, 2);

        durationMonthsSpinBox = new QSpinBox(promotionParametersPage);
        durationMonthsSpinBox->setObjectName("durationMonthsSpinBox");
        durationMonthsSpinBox->setMinimum(1);
        durationMonthsSpinBox->setMaximum(1200);
        durationMonthsSpinBox->setValue(1);

        promotionParametersLayout->addWidget(durationMonthsSpinBox, 3, 0, 1, 2);

        serviceParametersStack->addWidget(promotionParametersPage);

        verticalLayout->addWidget(serviceParametersStack);

        serviceCostPanel = new QWidget(AddServiceDialog);
        serviceCostPanel->setObjectName("serviceCostPanel");
        serviceCostPanel->setMaximumSize(QSize(16777215, 42));
        serviceCostLayout = new QHBoxLayout(serviceCostPanel);
        serviceCostLayout->setObjectName("serviceCostLayout");
        serviceCostLayout->setContentsMargins(10, 6, 10, 6);
        serviceCostTitleLabel = new QLabel(serviceCostPanel);
        serviceCostTitleLabel->setObjectName("serviceCostTitleLabel");

        serviceCostLayout->addWidget(serviceCostTitleLabel);

        serviceCostSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        serviceCostLayout->addItem(serviceCostSpacer);

        serviceCostValueLabel = new QLabel(serviceCostPanel);
        serviceCostValueLabel->setObjectName("serviceCostValueLabel");
        serviceCostValueLabel->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignVCenter);

        serviceCostLayout->addWidget(serviceCostValueLabel);


        verticalLayout->addWidget(serviceCostPanel);

        buttonsPanel = new QWidget(AddServiceDialog);
        buttonsPanel->setObjectName("buttonsPanel");
        buttonsPanel->setMaximumSize(QSize(16777215, 38));
        buttonsLayout = new QHBoxLayout(buttonsPanel);
        buttonsLayout->setSpacing(8);
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsLayout->setContentsMargins(0, 0, 0, 0);
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        addButton = new QPushButton(buttonsPanel);
        addButton->setObjectName("addButton");

        buttonsLayout->addWidget(addButton);

        cancelButton = new QPushButton(buttonsPanel);
        cancelButton->setObjectName("cancelButton");

        buttonsLayout->addWidget(cancelButton);


        verticalLayout->addWidget(buttonsPanel);


        retranslateUi(AddServiceDialog);

        serviceParametersStack->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(AddServiceDialog);
    } // setupUi

    void retranslateUi(QDialog *AddServiceDialog)
    {
        AddServiceDialog->setWindowTitle(QCoreApplication::translate("AddServiceDialog", "\320\235\320\276\320\262\320\260\321\217 \321\203\321\201\320\273\321\203\320\263\320\260", nullptr));
        dialogTitleLabel->setText(QCoreApplication::translate("AddServiceDialog", "\320\235\320\276\320\262\320\260\321\217 \321\203\321\201\320\273\321\203\320\263\320\260", nullptr));
        labelServiceType->setText(QCoreApplication::translate("AddServiceDialog", "\320\242\320\270\320\277 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        serviceTypeComboBox->setItemText(0, QCoreApplication::translate("AddServiceDialog", "\320\224\320\270\320\267\320\260\320\271\320\275", nullptr));
        serviceTypeComboBox->setItemText(1, QCoreApplication::translate("AddServiceDialog", "\320\232\320\276\320\277\320\270\321\200\320\260\320\271\321\202\320\270\320\275\320\263", nullptr));
        serviceTypeComboBox->setItemText(2, QCoreApplication::translate("AddServiceDialog", "\320\237\321\200\320\276\320\264\320\262\320\270\320\266\320\265\320\275\320\270\320\265", nullptr));

        labelServiceName->setText(QCoreApplication::translate("AddServiceDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        serviceNameEdit->setPlaceholderText(QCoreApplication::translate("AddServiceDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\320\265 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        labelServiceDescription->setText(QCoreApplication::translate("AddServiceDialog", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        serviceDescriptionEdit->setPlaceholderText(QCoreApplication::translate("AddServiceDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\276\320\277\320\270\321\201\320\260\320\275\320\270\320\265 \321\203\321\201\320\273\321\203\320\263\320\270...", nullptr));
        labelSpecialists->setText(QCoreApplication::translate("AddServiceDialog", "\320\235\320\260\320\267\320\275\320\260\321\207\320\265\320\275\320\275\321\213\320\265 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\321\213", nullptr));
#if QT_CONFIG(tooltip)
        specialistsListWidget->setToolTip(QCoreApplication::translate("AddServiceDialog", "\320\234\320\276\320\266\320\275\320\276 \320\262\321\213\320\261\321\200\320\260\321\202\321\214 \320\275\320\265\321\201\320\272\320\276\320\273\321\214\320\272\320\270\321\205 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\276\320\262. \320\243\320\264\320\265\321\200\320\266\320\270\320\262\320\260\320\271\321\202\320\265 Ctrl \320\270\320\273\320\270 Shift.", nullptr));
#endif // QT_CONFIG(tooltip)
        specialistsHintLabel->setText(QCoreApplication::translate("AddServiceDialog", "\320\224\320\273\321\217 \320\262\321\213\320\261\320\276\321\200\320\260 \320\275\320\265\321\201\320\272\320\276\320\273\321\214\320\272\320\270\321\205 \321\201\320\277\320\265\321\206\320\270\320\260\320\273\320\270\321\201\321\202\320\276\320\262 \321\203\320\264\320\265\321\200\320\266\320\270\320\262\320\260\320\271\321\202\320\265 Ctrl", nullptr));
        parametersTitleLabel->setText(QCoreApplication::translate("AddServiceDialog", "\320\237\320\260\321\200\320\260\320\274\320\265\321\202\321\200\321\213 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        labelDesignPricePerUnit->setText(QCoreApplication::translate("AddServiceDialog", "\320\246\320\265\320\275\320\260 \320\267\320\260 \320\265\320\264\320\270\320\275\320\270\321\206\321\203, BYN", nullptr));
        labelDesignQuantity->setText(QCoreApplication::translate("AddServiceDialog", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276 \320\265\320\264\320\270\320\275\320\270\321\206", nullptr));
        labelDesignComplexity->setText(QCoreApplication::translate("AddServiceDialog", "\320\241\320\273\320\276\320\266\320\275\320\276\321\201\321\202\321\214 \321\200\320\260\320\261\320\276\321\202\321\213", nullptr));
        designComplexityComboBox->setItemText(0, QCoreApplication::translate("AddServiceDialog", "\320\237\321\200\320\276\321\201\321\202\320\260\321\217", nullptr));
        designComplexityComboBox->setItemText(1, QCoreApplication::translate("AddServiceDialog", "\320\241\321\200\320\265\320\264\320\275\321\217\321\217", nullptr));
        designComplexityComboBox->setItemText(2, QCoreApplication::translate("AddServiceDialog", "\320\241\320\273\320\276\320\266\320\275\320\260\321\217", nullptr));

        labelPricePerThousandWords->setText(QCoreApplication::translate("AddServiceDialog", "\320\246\320\265\320\275\320\260 \320\267\320\260 \321\202\321\213\321\201\321\217\321\207\321\203 \321\201\320\273\320\276\320\262, BYN", nullptr));
        labelWordCount->setText(QCoreApplication::translate("AddServiceDialog", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276 \321\201\320\273\320\276\320\262", nullptr));
        labelPricePerChannel->setText(QCoreApplication::translate("AddServiceDialog", "\320\246\320\265\320\275\320\260 \320\267\320\260 \320\272\320\260\320\275\320\260\320\273, BYN", nullptr));
        labelChannelCount->setText(QCoreApplication::translate("AddServiceDialog", "\320\232\320\276\320\273\320\270\321\207\320\265\321\201\321\202\320\262\320\276 \320\272\320\260\320\275\320\260\320\273\320\276\320\262", nullptr));
        labelDurationMonths->setText(QCoreApplication::translate("AddServiceDialog", "\320\237\321\200\320\276\320\264\320\276\320\273\320\266\320\270\321\202\320\265\320\273\321\214\320\275\320\276\321\201\321\202\321\214, \320\274\320\265\321\201\321\217\321\206\320\265\320\262", nullptr));
        serviceCostTitleLabel->setText(QCoreApplication::translate("AddServiceDialog", "\320\241\321\202\320\276\320\270\320\274\320\276\321\201\321\202\321\214 \321\203\321\201\320\273\321\203\320\263\320\270", nullptr));
        serviceCostValueLabel->setText(QCoreApplication::translate("AddServiceDialog", "0,00 BYN", nullptr));
        addButton->setText(QCoreApplication::translate("AddServiceDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        cancelButton->setText(QCoreApplication::translate("AddServiceDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddServiceDialog: public Ui_AddServiceDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDSERVICEDIALOG_H

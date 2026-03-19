/********************************************************************************
** Form generated from reading UI file 'CalibrationDetailsPanel.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CALIBRATIONDETAILSPANEL_H
#define UI_CALIBRATIONDETAILSPANEL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CalibrationDetailsPanel
{
public:
    QVBoxLayout *verticalLayout;
    QFormLayout *formLayout;
    QLabel *labelName;
    QLineEdit *nameEdit;
    QLabel *labelLocation;
    QLineEdit *locationEdit;
    QLabel *labelConditions;
    QLineEdit *conditionsEdit;
    QLabel *labelDescription;
    QTextEdit *descriptionEdit;
    QHBoxLayout *buttonRow;
    QSpacerItem *sp;
    QPushButton *saveBtn;
    QPushButton *revertBtn;

    void setupUi(QWidget *CalibrationDetailsPanel)
    {
        if (CalibrationDetailsPanel->objectName().isEmpty())
            CalibrationDetailsPanel->setObjectName(QString::fromUtf8("CalibrationDetailsPanel"));
        CalibrationDetailsPanel->setStyleSheet(QString::fromUtf8("\n"
"      QLabel{color:#0ed145;}\n"
"      QLineEdit,QTextEdit,QComboBox,QSpinBox,QCheckBox,QRadioButton,QListWidget{background:#181818;color:#0ed145;border:1px solid #333;border-radius:6px;padding:4px;}\n"
"      QPushButton{background:#181818;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"      QPushButton:hover{background:#505050;}\n"
"      QPushButton:disabled{color:#4a4a4a;}\n"
"      QComboBox QAbstractItemView {\n"
"      background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color: #b6ffb6;}\n"
"      QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"      QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"      QComboBox QAbstractItemView::item:hover    { background:#1a471a; }\n"
"      QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"      QComboBox QAbstractItemView QScrollBar::handle:vertical { backgro"
                        "und:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"      QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"      QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"    "));
        verticalLayout = new QVBoxLayout(CalibrationDetailsPanel);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(6,6,6,6);
        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        labelName = new QLabel(CalibrationDetailsPanel);
        labelName->setObjectName(QString::fromUtf8("labelName"));

        formLayout->setWidget(0, QFormLayout::LabelRole, labelName);

        nameEdit = new QLineEdit(CalibrationDetailsPanel);
        nameEdit->setObjectName(QString::fromUtf8("nameEdit"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(nameEdit->sizePolicy().hasHeightForWidth());
        nameEdit->setSizePolicy(sizePolicy);

        formLayout->setWidget(0, QFormLayout::FieldRole, nameEdit);

        labelLocation = new QLabel(CalibrationDetailsPanel);
        labelLocation->setObjectName(QString::fromUtf8("labelLocation"));

        formLayout->setWidget(1, QFormLayout::LabelRole, labelLocation);

        locationEdit = new QLineEdit(CalibrationDetailsPanel);
        locationEdit->setObjectName(QString::fromUtf8("locationEdit"));
        sizePolicy.setHeightForWidth(locationEdit->sizePolicy().hasHeightForWidth());
        locationEdit->setSizePolicy(sizePolicy);

        formLayout->setWidget(1, QFormLayout::FieldRole, locationEdit);

        labelConditions = new QLabel(CalibrationDetailsPanel);
        labelConditions->setObjectName(QString::fromUtf8("labelConditions"));

        formLayout->setWidget(2, QFormLayout::LabelRole, labelConditions);

        conditionsEdit = new QLineEdit(CalibrationDetailsPanel);
        conditionsEdit->setObjectName(QString::fromUtf8("conditionsEdit"));
        sizePolicy.setHeightForWidth(conditionsEdit->sizePolicy().hasHeightForWidth());
        conditionsEdit->setSizePolicy(sizePolicy);

        formLayout->setWidget(2, QFormLayout::FieldRole, conditionsEdit);

        labelDescription = new QLabel(CalibrationDetailsPanel);
        labelDescription->setObjectName(QString::fromUtf8("labelDescription"));

        formLayout->setWidget(3, QFormLayout::LabelRole, labelDescription);

        descriptionEdit = new QTextEdit(CalibrationDetailsPanel);
        descriptionEdit->setObjectName(QString::fromUtf8("descriptionEdit"));
        descriptionEdit->setMinimumHeight(90);
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(descriptionEdit->sizePolicy().hasHeightForWidth());
        descriptionEdit->setSizePolicy(sizePolicy1);

        formLayout->setWidget(3, QFormLayout::FieldRole, descriptionEdit);


        verticalLayout->addLayout(formLayout);

        buttonRow = new QHBoxLayout();
        buttonRow->setObjectName(QString::fromUtf8("buttonRow"));
        sp = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        buttonRow->addItem(sp);

        saveBtn = new QPushButton(CalibrationDetailsPanel);
        saveBtn->setObjectName(QString::fromUtf8("saveBtn"));

        buttonRow->addWidget(saveBtn);

        revertBtn = new QPushButton(CalibrationDetailsPanel);
        revertBtn->setObjectName(QString::fromUtf8("revertBtn"));

        buttonRow->addWidget(revertBtn);


        verticalLayout->addLayout(buttonRow);


        retranslateUi(CalibrationDetailsPanel);

        QMetaObject::connectSlotsByName(CalibrationDetailsPanel);
    } // setupUi

    void retranslateUi(QWidget *CalibrationDetailsPanel)
    {
        labelName->setText(QCoreApplication::translate("CalibrationDetailsPanel", "Name:", nullptr));
        labelLocation->setText(QCoreApplication::translate("CalibrationDetailsPanel", "Location:", nullptr));
        labelConditions->setText(QCoreApplication::translate("CalibrationDetailsPanel", "Conditions:", nullptr));
        labelDescription->setText(QCoreApplication::translate("CalibrationDetailsPanel", "Description:", nullptr));
        saveBtn->setText(QCoreApplication::translate("CalibrationDetailsPanel", "Save", nullptr));
        revertBtn->setText(QCoreApplication::translate("CalibrationDetailsPanel", "Revert", nullptr));
        (void)CalibrationDetailsPanel;
    } // retranslateUi

};

namespace Ui {
    class CalibrationDetailsPanel: public Ui_CalibrationDetailsPanel {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CALIBRATIONDETAILSPANEL_H

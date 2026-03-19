/********************************************************************************
** Form generated from reading UI file 'RecordView.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RECORDVIEW_H
#define UI_RECORDVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "Widgets/LevelProgressBar.h"
#include "Widgets/ThreeDLabel.h"

QT_BEGIN_NAMESPACE

class Ui_RecordView
{
public:
    QVBoxLayout *mainLayout;
    QFrame *frameRoot;
    QVBoxLayout *frameLayout;
    QGridLayout *vuGrid;
    QLabel *labelLeft;
    LevelProgressBar *leftChannelBar;
    QLabel *labelRight;
    LevelProgressBar *rightChannelBar;
    ThreeDLabel *durationLabel;
    QHBoxLayout *fileNamingLayout;
    QLabel *fileNamingLabel;
    QRadioButton *autoNamingRadio;
    QRadioButton *manualNamingRadio;
    QHBoxLayout *calibrationLayout;
    QLabel *calibrationLabel;
    QComboBox *calibrationComboBox;
    QHBoxLayout *bottomButtonLayout;
    QPushButton *recordButton;
    QPushButton *settingsButton;

    void setupUi(QWidget *RecordView)
    {
        if (RecordView->objectName().isEmpty())
            RecordView->setObjectName(QString::fromUtf8("RecordView"));
        RecordView->setStyleSheet(QString::fromUtf8("\n"
"        QWidget#RecordView{background-color:#000000;}\n"
"        QFrame#frameRoot{background-color:#181818;color:#0ed145;border:1px solid #333;border-radius:10px;}\n"
"        QLabel{color:#0ed145;}\n"
"        QLineEdit,QComboBox,QSpinBox,QCheckBox,QRadioButton,QTextEdit{background:#181818;color:#0ed145;border:1px solid #333;border-radius:6px;padding:4px;}\n"
"        QSlider::groove:horizontal{height:6px;background:#1f1f1f;border-radius:3px;}\n"
"        QSlider::handle:horizontal{image:url(:/SliderPointer.png);width:16px;height:16px;margin:-5px 0;}\n"
"        QPushButton{background:#181818;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QPushButton:hover{background:#505050;}\n"
"        QPushButton:disabled{color:#4a4a4a;}\n"
"        QCheckBox::indicator:checked{image:url(:/Checked.png);width:16px;height:16px;}\n"
"        QCheckBox::indicator:unchecked{image:url(:/UnChecked.png);}\n"
"        QRadioButton::indicator:checked{image:url(:/RadioChecked.png);width:16px;he"
                        "ight:16px;}\n"
"        QRadioButton::indicator:unchecked{image:url(:/RadioUnChecked.png);}\n"
"        QTabWidget::pane{border-top:none;background-color:#181818;color:#0ed145;border-radius:10px;}\n"
"        QTabBar::tab{background-color:#181818;border-bottom:none;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:selected{background-color:#303030;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:hover{background-color:#505050;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QComboBox QAbstractItemView {\n"
"        background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color: #b6ffb6;}\n"
"        QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"        QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"        QComboBox QAbstractItemView::item:hover    { background:#1a47"
                        "1a; }\n"
"        QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"        QComboBox QAbstractItemView QScrollBar::handle:vertical { background:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"        QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"        QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"      "));
        mainLayout = new QVBoxLayout(RecordView);
        mainLayout->setSpacing(8);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(8, 8, 8, 8);
        frameRoot = new QFrame(RecordView);
        frameRoot->setObjectName(QString::fromUtf8("frameRoot"));
        frameRoot->setFrameShape(QFrame::NoFrame);
        frameLayout = new QVBoxLayout(frameRoot);
        frameLayout->setSpacing(8);
        frameLayout->setObjectName(QString::fromUtf8("frameLayout"));
        frameLayout->setContentsMargins(12, 12, 12, 12);
        vuGrid = new QGridLayout();
        vuGrid->setObjectName(QString::fromUtf8("vuGrid"));
        labelLeft = new QLabel(frameRoot);
        labelLeft->setObjectName(QString::fromUtf8("labelLeft"));

        vuGrid->addWidget(labelLeft, 0, 0, 1, 1);

        leftChannelBar = new LevelProgressBar(frameRoot);
        leftChannelBar->setObjectName(QString::fromUtf8("leftChannelBar"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(leftChannelBar->sizePolicy().hasHeightForWidth());
        leftChannelBar->setSizePolicy(sizePolicy);
        leftChannelBar->setMinimumWidth(300);

        vuGrid->addWidget(leftChannelBar, 0, 1, 1, 1);

        labelRight = new QLabel(frameRoot);
        labelRight->setObjectName(QString::fromUtf8("labelRight"));

        vuGrid->addWidget(labelRight, 1, 0, 1, 1);

        rightChannelBar = new LevelProgressBar(frameRoot);
        rightChannelBar->setObjectName(QString::fromUtf8("rightChannelBar"));
        sizePolicy.setHeightForWidth(rightChannelBar->sizePolicy().hasHeightForWidth());
        rightChannelBar->setSizePolicy(sizePolicy);
        rightChannelBar->setMinimumWidth(300);

        vuGrid->addWidget(rightChannelBar, 1, 1, 1, 1);


        frameLayout->addLayout(vuGrid);

        durationLabel = new ThreeDLabel(frameRoot);
        durationLabel->setObjectName(QString::fromUtf8("durationLabel"));
        durationLabel->setAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
        durationLabel->setMinimumHeight(36);
        QFont font;
        font.setPointSize(60);
        font.setBold(true);
        durationLabel->setFont(font);

        frameLayout->addWidget(durationLabel);

        fileNamingLayout = new QHBoxLayout();
        fileNamingLayout->setObjectName(QString::fromUtf8("fileNamingLayout"));
        fileNamingLabel = new QLabel(frameRoot);
        fileNamingLabel->setObjectName(QString::fromUtf8("fileNamingLabel"));

        fileNamingLayout->addWidget(fileNamingLabel);

        autoNamingRadio = new QRadioButton(frameRoot);
        autoNamingRadio->setObjectName(QString::fromUtf8("autoNamingRadio"));

        fileNamingLayout->addWidget(autoNamingRadio);

        manualNamingRadio = new QRadioButton(frameRoot);
        manualNamingRadio->setObjectName(QString::fromUtf8("manualNamingRadio"));

        fileNamingLayout->addWidget(manualNamingRadio);


        frameLayout->addLayout(fileNamingLayout);

        calibrationLayout = new QHBoxLayout();
        calibrationLayout->setObjectName(QString::fromUtf8("calibrationLayout"));
        calibrationLabel = new QLabel(frameRoot);
        calibrationLabel->setObjectName(QString::fromUtf8("calibrationLabel"));

        calibrationLayout->addWidget(calibrationLabel);

        calibrationComboBox = new QComboBox(frameRoot);
        calibrationComboBox->setObjectName(QString::fromUtf8("calibrationComboBox"));
        sizePolicy.setHeightForWidth(calibrationComboBox->sizePolicy().hasHeightForWidth());
        calibrationComboBox->setSizePolicy(sizePolicy);

        calibrationLayout->addWidget(calibrationComboBox);


        frameLayout->addLayout(calibrationLayout);

        bottomButtonLayout = new QHBoxLayout();
        bottomButtonLayout->setObjectName(QString::fromUtf8("bottomButtonLayout"));
        recordButton = new QPushButton(frameRoot);
        recordButton->setObjectName(QString::fromUtf8("recordButton"));
        sizePolicy.setHeightForWidth(recordButton->sizePolicy().hasHeightForWidth());
        recordButton->setSizePolicy(sizePolicy);

        bottomButtonLayout->addWidget(recordButton);

        settingsButton = new QPushButton(frameRoot);
        settingsButton->setObjectName(QString::fromUtf8("settingsButton"));
        sizePolicy.setHeightForWidth(settingsButton->sizePolicy().hasHeightForWidth());
        settingsButton->setSizePolicy(sizePolicy);

        bottomButtonLayout->addWidget(settingsButton);


        frameLayout->addLayout(bottomButtonLayout);


        mainLayout->addWidget(frameRoot);


        retranslateUi(RecordView);

        QMetaObject::connectSlotsByName(RecordView);
    } // setupUi

    void retranslateUi(QWidget *RecordView)
    {
        RecordView->setWindowTitle(QCoreApplication::translate("RecordView", "Record", nullptr));
        labelLeft->setText(QCoreApplication::translate("RecordView", "Left", nullptr));
        labelRight->setText(QCoreApplication::translate("RecordView", "Right", nullptr));
        durationLabel->setText(QCoreApplication::translate("RecordView", "00:00", nullptr));
        fileNamingLabel->setText(QCoreApplication::translate("RecordView", "File naming:", nullptr));
        autoNamingRadio->setText(QCoreApplication::translate("RecordView", "Auto", nullptr));
        manualNamingRadio->setText(QCoreApplication::translate("RecordView", "Manual", nullptr));
        calibrationLabel->setText(QCoreApplication::translate("RecordView", "Calibration:", nullptr));
        recordButton->setText(QCoreApplication::translate("RecordView", "Record", nullptr));
        settingsButton->setText(QCoreApplication::translate("RecordView", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RecordView: public Ui_RecordView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RECORDVIEW_H

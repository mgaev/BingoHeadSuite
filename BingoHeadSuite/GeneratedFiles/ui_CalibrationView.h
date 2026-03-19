/********************************************************************************
** Form generated from reading UI file 'CalibrationView.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CALIBRATIONVIEW_H
#define UI_CALIBRATIONVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "Widgets/LevelProgressBar.h"
#include "Widgets/ThreeDLabel.h"

QT_BEGIN_NAMESPACE

class Ui_CalibrationView
{
public:
    QVBoxLayout *mainLayout;
    QFrame *frameRoot;
    QVBoxLayout *frameLayout;
    QHBoxLayout *levelsLayout;
    QLabel *leftLabel;
    LevelProgressBar *leftChannelBar;
    QLabel *rightLabel;
    LevelProgressBar *rightChannelBar;
    QSpacerItem *levelsSpacer;
    QLabel *timeLabel;
    QHBoxLayout *modeLayout;
    QLabel *refLabel;
    QRadioButton *refLeftRadio;
    QRadioButton *refRightRadio;
    QSpacerItem *sp1;
    QLabel *dutModeLabel;
    QRadioButton *dutSameRadio;
    QRadioButton *dutDifferentRadio;
    QSpacerItem *sp2;
    QHBoxLayout *sourceLayout;
    QLabel *sourceLabel;
    QRadioButton *srcExternalRadio;
    QRadioButton *srcFileRadio;
    QRadioButton *srcSineRadio;
    QRadioButton *srcWhiteRadio;
    QRadioButton *srcPinkRadio;
    QHBoxLayout *fileLayout;
    QLineEdit *fileLineEdit;
    QPushButton *browseButton;
    QHBoxLayout *sineLayout;
    QLabel *f0Label;
    QDoubleSpinBox *f0Spin;
    QLabel *sweepLabel;
    QComboBox *sweepCombo;
    QLabel *ampLabel;
    QDoubleSpinBox *ampSpin;
    QLabel *durLabel;
    QDoubleSpinBox *durSpin;
    QFormLayout *notesLayout;
    QLabel *nameLbl;
    QLineEdit *nameEdit;
    QLabel *locLbl;
    QLineEdit *locationEdit;
    QLabel *condLbl;
    QLineEdit *conditionsEdit;
    QLabel *descLbl;
    QTextEdit *descEdit;
    QHBoxLayout *ctrlLayout;
    QPushButton *startButton;
    QSpacerItem *ctrlSpacer;
    QPushButton *computeButton;
    QPushButton *saveButton;
    QPushButton *analyzeButton;
    QPushButton *settingsButton;
    QButtonGroup *refGroup;
    QButtonGroup *dutGroup;
    QButtonGroup *srcGroup;

    void setupUi(QWidget *CalibrationView)
    {
        if (CalibrationView->objectName().isEmpty())
            CalibrationView->setObjectName(QString::fromUtf8("CalibrationView"));
        CalibrationView->setStyleSheet(QString::fromUtf8("\n"
"        QWidget#CalibrationView{background-color:#000000;}\n"
"        QFrame#frameRoot{background-color:#181818;color:#0ed145;border:1px solid #333;border-radius:10px;}\n"
"        QLabel{color:#0ed145;}\n"
"        QLineEdit,QComboBox,QSpinBox,QDoubleSpinBox,QCheckBox,QRadioButton,QTextEdit{background:#181818;color:#0ed145;border:1px solid #333;border-radius:6px;padding:4px;}\n"
"        QSlider::groove:horizontal{height:6px;background:#1f1f1f;border-radius:3px;}\n"
"        QSlider::handle:horizontal{image:url(:/SliderPointer.png);width:16px;height:16px;margin:-5px 0;}\n"
"        QPushButton{background:#181818;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QPushButton:hover{background:#505050;}\n"
"        QPushButton:disabled{color:#4a4a4a;}\n"
"        QCheckBox::indicator:checked{image:url(:/Checked.png);width:16px;height:16px;}\n"
"        QCheckBox::indicator:unchecked{image:url(:/UnChecked.png);}\n"
"        QRadioButton::indicator:checked{image:url(:/RadioChecke"
                        "d.png);width:16px;height:16px;}\n"
"        QRadioButton::indicator:unchecked{image:url(:/RadioUnChecked.png);}\n"
"        QTabWidget::pane{border-top:none;background-color:#181818;color:#0ed145;border-radius:10px;}\n"
"        QTabBar::tab{background-color:#181818;border-bottom:none;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:selected{background-color:#303030;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:hover{background-color:#505050;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QComboBox QAbstractItemView {\n"
"        background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color: #b6ffb6;}\n"
"        QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"        QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"        QComboBox QAbstractItemView::item:hover  "
                        "  { background:#1a471a; }\n"
"        QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"        QComboBox QAbstractItemView QScrollBar::handle:vertical { background:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"        QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"        QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"      "));
        mainLayout = new QVBoxLayout(CalibrationView);
        mainLayout->setSpacing(8);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(8, 8, 8, 8);
        frameRoot = new QFrame(CalibrationView);
        frameRoot->setObjectName(QString::fromUtf8("frameRoot"));
        frameRoot->setFrameShape(QFrame::NoFrame);
        frameLayout = new QVBoxLayout(frameRoot);
        frameLayout->setSpacing(8);
        frameLayout->setObjectName(QString::fromUtf8("frameLayout"));
        frameLayout->setContentsMargins(12, 12, 12, 12);
        levelsLayout = new QHBoxLayout();
        levelsLayout->setObjectName(QString::fromUtf8("levelsLayout"));
        leftLabel = new QLabel(frameRoot);
        leftLabel->setObjectName(QString::fromUtf8("leftLabel"));

        levelsLayout->addWidget(leftLabel);

        leftChannelBar = new LevelProgressBar(frameRoot);
        leftChannelBar->setObjectName(QString::fromUtf8("leftChannelBar"));
        leftChannelBar->setMinimum(0);
        leftChannelBar->setMaximum(100);
        leftChannelBar->setValue(0);
        leftChannelBar->setTextVisible(false);

        levelsLayout->addWidget(leftChannelBar);

        rightLabel = new QLabel(frameRoot);
        rightLabel->setObjectName(QString::fromUtf8("rightLabel"));

        levelsLayout->addWidget(rightLabel);

        rightChannelBar = new LevelProgressBar(frameRoot);
        rightChannelBar->setObjectName(QString::fromUtf8("rightChannelBar"));
        rightChannelBar->setMinimum(0);
        rightChannelBar->setMaximum(100);
        rightChannelBar->setValue(0);
        rightChannelBar->setTextVisible(false);

        levelsLayout->addWidget(rightChannelBar);

        levelsSpacer = new QSpacerItem(10, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        levelsLayout->addItem(levelsSpacer);

        timeLabel = new QLabel(frameRoot);
        timeLabel->setObjectName(QString::fromUtf8("timeLabel"));
        timeLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        timeLabel->setFont(font);

        levelsLayout->addWidget(timeLabel);


        frameLayout->addLayout(levelsLayout);

        modeLayout = new QHBoxLayout();
        modeLayout->setObjectName(QString::fromUtf8("modeLayout"));
        refLabel = new QLabel(frameRoot);
        refLabel->setObjectName(QString::fromUtf8("refLabel"));

        modeLayout->addWidget(refLabel);

        refLeftRadio = new QRadioButton(frameRoot);
        refGroup = new QButtonGroup(CalibrationView);
        refGroup->setObjectName(QString::fromUtf8("refGroup"));
        refGroup->addButton(refLeftRadio);
        refLeftRadio->setObjectName(QString::fromUtf8("refLeftRadio"));

        modeLayout->addWidget(refLeftRadio);

        refRightRadio = new QRadioButton(frameRoot);
        refGroup->addButton(refRightRadio);
        refRightRadio->setObjectName(QString::fromUtf8("refRightRadio"));

        modeLayout->addWidget(refRightRadio);

        sp1 = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        modeLayout->addItem(sp1);

        dutModeLabel = new QLabel(frameRoot);
        dutModeLabel->setObjectName(QString::fromUtf8("dutModeLabel"));

        modeLayout->addWidget(dutModeLabel);

        dutSameRadio = new QRadioButton(frameRoot);
        dutGroup = new QButtonGroup(CalibrationView);
        dutGroup->setObjectName(QString::fromUtf8("dutGroup"));
        dutGroup->addButton(dutSameRadio);
        dutSameRadio->setObjectName(QString::fromUtf8("dutSameRadio"));

        modeLayout->addWidget(dutSameRadio);

        dutDifferentRadio = new QRadioButton(frameRoot);
        dutGroup->addButton(dutDifferentRadio);
        dutDifferentRadio->setObjectName(QString::fromUtf8("dutDifferentRadio"));

        modeLayout->addWidget(dutDifferentRadio);

        sp2 = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        modeLayout->addItem(sp2);


        frameLayout->addLayout(modeLayout);

        sourceLayout = new QHBoxLayout();
        sourceLayout->setObjectName(QString::fromUtf8("sourceLayout"));
        sourceLabel = new QLabel(frameRoot);
        sourceLabel->setObjectName(QString::fromUtf8("sourceLabel"));

        sourceLayout->addWidget(sourceLabel);

        srcExternalRadio = new QRadioButton(frameRoot);
        srcGroup = new QButtonGroup(CalibrationView);
        srcGroup->setObjectName(QString::fromUtf8("srcGroup"));
        srcGroup->addButton(srcExternalRadio);
        srcExternalRadio->setObjectName(QString::fromUtf8("srcExternalRadio"));

        sourceLayout->addWidget(srcExternalRadio);

        srcFileRadio = new QRadioButton(frameRoot);
        srcGroup->addButton(srcFileRadio);
        srcFileRadio->setObjectName(QString::fromUtf8("srcFileRadio"));

        sourceLayout->addWidget(srcFileRadio);

        srcSineRadio = new QRadioButton(frameRoot);
        srcGroup->addButton(srcSineRadio);
        srcSineRadio->setObjectName(QString::fromUtf8("srcSineRadio"));

        sourceLayout->addWidget(srcSineRadio);

        srcWhiteRadio = new QRadioButton(frameRoot);
        srcGroup->addButton(srcWhiteRadio);
        srcWhiteRadio->setObjectName(QString::fromUtf8("srcWhiteRadio"));

        sourceLayout->addWidget(srcWhiteRadio);

        srcPinkRadio = new QRadioButton(frameRoot);
        srcGroup->addButton(srcPinkRadio);
        srcPinkRadio->setObjectName(QString::fromUtf8("srcPinkRadio"));

        sourceLayout->addWidget(srcPinkRadio);


        frameLayout->addLayout(sourceLayout);

        fileLayout = new QHBoxLayout();
        fileLayout->setObjectName(QString::fromUtf8("fileLayout"));
        fileLineEdit = new QLineEdit(frameRoot);
        fileLineEdit->setObjectName(QString::fromUtf8("fileLineEdit"));
        fileLineEdit->setReadOnly(true);

        fileLayout->addWidget(fileLineEdit);

        browseButton = new QPushButton(frameRoot);
        browseButton->setObjectName(QString::fromUtf8("browseButton"));

        fileLayout->addWidget(browseButton);


        frameLayout->addLayout(fileLayout);

        sineLayout = new QHBoxLayout();
        sineLayout->setObjectName(QString::fromUtf8("sineLayout"));
        f0Label = new QLabel(frameRoot);
        f0Label->setObjectName(QString::fromUtf8("f0Label"));

        sineLayout->addWidget(f0Label);

        f0Spin = new QDoubleSpinBox(frameRoot);
        f0Spin->setObjectName(QString::fromUtf8("f0Spin"));
        f0Spin->setMinimum(20.000000000000000);
        f0Spin->setMaximum(24000.000000000000000);
        f0Spin->setValue(1000.000000000000000);

        sineLayout->addWidget(f0Spin);

        sweepLabel = new QLabel(frameRoot);
        sweepLabel->setObjectName(QString::fromUtf8("sweepLabel"));

        sineLayout->addWidget(sweepLabel);

        sweepCombo = new QComboBox(frameRoot);
        sweepCombo->addItem(QString());
        sweepCombo->addItem(QString());
        sweepCombo->setObjectName(QString::fromUtf8("sweepCombo"));

        sineLayout->addWidget(sweepCombo);

        ampLabel = new QLabel(frameRoot);
        ampLabel->setObjectName(QString::fromUtf8("ampLabel"));

        sineLayout->addWidget(ampLabel);

        ampSpin = new QDoubleSpinBox(frameRoot);
        ampSpin->setObjectName(QString::fromUtf8("ampSpin"));
        ampSpin->setMinimum(-60.000000000000000);
        ampSpin->setMaximum(0.000000000000000);
        ampSpin->setValue(-12.000000000000000);

        sineLayout->addWidget(ampSpin);

        durLabel = new QLabel(frameRoot);
        durLabel->setObjectName(QString::fromUtf8("durLabel"));

        sineLayout->addWidget(durLabel);

        durSpin = new QDoubleSpinBox(frameRoot);
        durSpin->setObjectName(QString::fromUtf8("durSpin"));
        durSpin->setMinimum(1.000000000000000);
        durSpin->setMaximum(600.000000000000000);
        durSpin->setValue(10.000000000000000);

        sineLayout->addWidget(durSpin);


        frameLayout->addLayout(sineLayout);

        notesLayout = new QFormLayout();
        notesLayout->setObjectName(QString::fromUtf8("notesLayout"));
        nameLbl = new QLabel(frameRoot);
        nameLbl->setObjectName(QString::fromUtf8("nameLbl"));

        notesLayout->setWidget(0, QFormLayout::LabelRole, nameLbl);

        nameEdit = new QLineEdit(frameRoot);
        nameEdit->setObjectName(QString::fromUtf8("nameEdit"));

        notesLayout->setWidget(0, QFormLayout::FieldRole, nameEdit);

        locLbl = new QLabel(frameRoot);
        locLbl->setObjectName(QString::fromUtf8("locLbl"));

        notesLayout->setWidget(1, QFormLayout::LabelRole, locLbl);

        locationEdit = new QLineEdit(frameRoot);
        locationEdit->setObjectName(QString::fromUtf8("locationEdit"));

        notesLayout->setWidget(1, QFormLayout::FieldRole, locationEdit);

        condLbl = new QLabel(frameRoot);
        condLbl->setObjectName(QString::fromUtf8("condLbl"));

        notesLayout->setWidget(2, QFormLayout::LabelRole, condLbl);

        conditionsEdit = new QLineEdit(frameRoot);
        conditionsEdit->setObjectName(QString::fromUtf8("conditionsEdit"));

        notesLayout->setWidget(2, QFormLayout::FieldRole, conditionsEdit);

        descLbl = new QLabel(frameRoot);
        descLbl->setObjectName(QString::fromUtf8("descLbl"));

        notesLayout->setWidget(3, QFormLayout::LabelRole, descLbl);

        descEdit = new QTextEdit(frameRoot);
        descEdit->setObjectName(QString::fromUtf8("descEdit"));

        notesLayout->setWidget(3, QFormLayout::FieldRole, descEdit);


        frameLayout->addLayout(notesLayout);

        ctrlLayout = new QHBoxLayout();
        ctrlLayout->setObjectName(QString::fromUtf8("ctrlLayout"));
        startButton = new QPushButton(frameRoot);
        startButton->setObjectName(QString::fromUtf8("startButton"));

        ctrlLayout->addWidget(startButton);

        ctrlSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        ctrlLayout->addItem(ctrlSpacer);

        computeButton = new QPushButton(frameRoot);
        computeButton->setObjectName(QString::fromUtf8("computeButton"));
        computeButton->setEnabled(false);

        ctrlLayout->addWidget(computeButton);

        saveButton = new QPushButton(frameRoot);
        saveButton->setObjectName(QString::fromUtf8("saveButton"));
        saveButton->setEnabled(false);

        ctrlLayout->addWidget(saveButton);

        analyzeButton = new QPushButton(frameRoot);
        analyzeButton->setObjectName(QString::fromUtf8("analyzeButton"));
        analyzeButton->setEnabled(false);

        ctrlLayout->addWidget(analyzeButton);

        settingsButton = new QPushButton(frameRoot);
        settingsButton->setObjectName(QString::fromUtf8("settingsButton"));

        ctrlLayout->addWidget(settingsButton);


        frameLayout->addLayout(ctrlLayout);


        mainLayout->addWidget(frameRoot);


        retranslateUi(CalibrationView);

        QMetaObject::connectSlotsByName(CalibrationView);
    } // setupUi

    void retranslateUi(QWidget *CalibrationView)
    {
        CalibrationView->setWindowTitle(QCoreApplication::translate("CalibrationView", "Calibration", nullptr));
        leftLabel->setText(QCoreApplication::translate("CalibrationView", "L", nullptr));
        rightLabel->setText(QCoreApplication::translate("CalibrationView", "R", nullptr));
        timeLabel->setText(QCoreApplication::translate("CalibrationView", "00:00", nullptr));
        refLabel->setText(QCoreApplication::translate("CalibrationView", "Reference channel:", nullptr));
        refLeftRadio->setText(QCoreApplication::translate("CalibrationView", "Left", nullptr));
        refRightRadio->setText(QCoreApplication::translate("CalibrationView", "Right", nullptr));
        dutModeLabel->setText(QCoreApplication::translate("CalibrationView", "DUT microphones:", nullptr));
        dutSameRadio->setText(QCoreApplication::translate("CalibrationView", "Same", nullptr));
        dutDifferentRadio->setText(QCoreApplication::translate("CalibrationView", "Different", nullptr));
        sourceLabel->setText(QCoreApplication::translate("CalibrationView", "Signal source:", nullptr));
        srcExternalRadio->setText(QCoreApplication::translate("CalibrationView", "External", nullptr));
        srcFileRadio->setText(QCoreApplication::translate("CalibrationView", "File", nullptr));
        srcSineRadio->setText(QCoreApplication::translate("CalibrationView", "Sine", nullptr));
        srcWhiteRadio->setText(QCoreApplication::translate("CalibrationView", "White", nullptr));
        srcPinkRadio->setText(QCoreApplication::translate("CalibrationView", "Pink", nullptr));
        fileLineEdit->setPlaceholderText(QCoreApplication::translate("CalibrationView", "Choose stimulus file (for File source)", nullptr));
        browseButton->setText(QCoreApplication::translate("CalibrationView", "Browse", nullptr));
        f0Label->setText(QCoreApplication::translate("CalibrationView", "F0", nullptr));
        sweepLabel->setText(QCoreApplication::translate("CalibrationView", "Sweep", nullptr));
        sweepCombo->setItemText(0, QCoreApplication::translate("CalibrationView", "Log", nullptr));
        sweepCombo->setItemText(1, QCoreApplication::translate("CalibrationView", "Linear", nullptr));

        ampLabel->setText(QCoreApplication::translate("CalibrationView", "Amp (dBFS)", nullptr));
        durLabel->setText(QCoreApplication::translate("CalibrationView", "Duration (s)", nullptr));
        nameLbl->setText(QCoreApplication::translate("CalibrationView", "Name", nullptr));
        locLbl->setText(QCoreApplication::translate("CalibrationView", "Location", nullptr));
        condLbl->setText(QCoreApplication::translate("CalibrationView", "Conditions", nullptr));
        descLbl->setText(QCoreApplication::translate("CalibrationView", "Description", nullptr));
        startButton->setText(QCoreApplication::translate("CalibrationView", "Start", nullptr));
        computeButton->setText(QCoreApplication::translate("CalibrationView", "Compute", nullptr));
        saveButton->setText(QCoreApplication::translate("CalibrationView", "Save Profile", nullptr));
        analyzeButton->setText(QCoreApplication::translate("CalibrationView", "Analyze", nullptr));
        settingsButton->setText(QCoreApplication::translate("CalibrationView", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CalibrationView: public Ui_CalibrationView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CALIBRATIONVIEW_H

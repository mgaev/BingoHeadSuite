/********************************************************************************
** Form generated from reading UI file 'settingswindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETTINGSWINDOW_H
#define UI_SETTINGSWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "Widgets/LevelProgressBar.h"
#include "Widgets/ThreeDLabel.h"

QT_BEGIN_NAMESPACE

class Ui_SettingsWindow
{
public:
    QVBoxLayout *mainLayout;
    QFrame *frameRoot;
    QVBoxLayout *frameLayout;
    QTabWidget *tabs;
    QWidget *tabAudio;
    QGridLayout *gridAudio;
    QLabel *apiLbl;
    QComboBox *apiCombo;
    QPushButton *refreshApis;
    QLabel *audioHeader;
    QLabel *inpLbl;
    QComboBox *inputCombo;
    QPushButton *refreshInput;
    QLabel *outLbl;
    QComboBox *outputCombo;
    QPushButton *refreshOutput;
    QLabel *deviceInfo;
    QSpacerItem *verticalSpacerForAudio;
    QWidget *tabRecording;
    QGridLayout *gridRecording;
    QLabel *folderLbl;
    QLineEdit *folderEdit;
    QPushButton *browseFolder;
    QLabel *maskLbl;
    QLineEdit *maskEdit;
    QLabel *maxLbl;
    QSpinBox *maxMinutes;
    QSpacerItem *verticalSpacerForRecording;
    QWidget *tabCalibration;
    QGridLayout *gridCalibration;
    QLabel *calibrationFolderLbl;
    QLineEdit *calibrationFolderEdit;
    QPushButton *browseCalibrationFolder;
    QLabel *FFTSize;
    QComboBox *fftSizeCombo;
    QLabel *SmoothingDepthLbl;
    QSpinBox *smoothingDepth;
    QLabel *LowerProcessingFrequencyLbl;
    QSpinBox *lowerProcessingFrequency;
    QLabel *SilenceLevelLbl;
    QDoubleSpinBox *silenceLevel;
    QSpacerItem *verticalSpacerForCalibration;
    QWidget *tabStereoLimiter;
    QGridLayout *gridStereoLimiter;
    QLabel *CeilingDbLbl;
    QDoubleSpinBox *ceilingDb;
    QLabel *KneeDbLbl;
    QDoubleSpinBox *kneeDb;
    QLabel *LookaheadMs;
    QDoubleSpinBox *lookaheadMs;
    QLabel *AttackMs;
    QDoubleSpinBox *attackMs;
    QLabel *ReleaseMs;
    QDoubleSpinBox *releaseMs;
    QSpacerItem *verticalSpacerForStereoLimiter;
    QHBoxLayout *bottomButtons;
    QPushButton *applyBtn;
    QSpacerItem *bbsp;
    QPushButton *cancelBtn;
    QPushButton *okBtn;

    void setupUi(QWidget *SettingsWindow)
    {
        if (SettingsWindow->objectName().isEmpty())
            SettingsWindow->setObjectName(QString::fromUtf8("SettingsWindow"));
        SettingsWindow->setStyleSheet(QString::fromUtf8("\n"
"        QWidget#SettingsWindow{background-color:#181818;}\n"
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
"        QRadioButton::indicator:checked{image:url(:/RadioChecked"
                        ".png);width:16px;height:16px;}\n"
"        QRadioButton::indicator:unchecked{image:url(:/RadioUnChecked.png);}\n"
"        QTabWidget::pane{border-top:none;background-color:#181818;color:#0ed145;border-radius:10px;}\n"
"        QTabBar::tab{background-color:#181818;border-bottom:none;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:selected{background-color:#303030;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:hover{background-color:#505050;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QComboBox QAbstractItemView {\n"
"        background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color: #b6ffb6;}\n"
"        QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"        QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"        QComboBox QAbstractItemView::item:hover   "
                        " { background:#1a471a; }\n"
"        QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"        QComboBox QAbstractItemView QScrollBar::handle:vertical { background:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"        QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"        QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"      "));
        SettingsWindow->setMinimumSize(QSize(600, 450));
        mainLayout = new QVBoxLayout(SettingsWindow);
        mainLayout->setSpacing(8);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(8, 8, 8, 8);
        frameRoot = new QFrame(SettingsWindow);
        frameRoot->setObjectName(QString::fromUtf8("frameRoot"));
        frameRoot->setFrameShape(QFrame::NoFrame);
        frameLayout = new QVBoxLayout(frameRoot);
        frameLayout->setSpacing(8);
        frameLayout->setObjectName(QString::fromUtf8("frameLayout"));
        frameLayout->setContentsMargins(12, 12, 12, 12);
        tabs = new QTabWidget(frameRoot);
        tabs->setObjectName(QString::fromUtf8("tabs"));
        tabs->setTabPosition(QTabWidget::North);
        tabAudio = new QWidget();
        tabAudio->setObjectName(QString::fromUtf8("tabAudio"));
        gridAudio = new QGridLayout(tabAudio);
        gridAudio->setObjectName(QString::fromUtf8("gridAudio"));
        gridAudio->setHorizontalSpacing(12);
        gridAudio->setVerticalSpacing(8);
        gridAudio->setContentsMargins(6, 6, 6, 6);
        apiLbl = new QLabel(tabAudio);
        apiLbl->setObjectName(QString::fromUtf8("apiLbl"));

        gridAudio->addWidget(apiLbl, 1, 0, 1, 1);

        apiCombo = new QComboBox(tabAudio);
        apiCombo->setObjectName(QString::fromUtf8("apiCombo"));

        gridAudio->addWidget(apiCombo, 1, 1, 1, 1);

        refreshApis = new QPushButton(tabAudio);
        refreshApis->setObjectName(QString::fromUtf8("refreshApis"));

        gridAudio->addWidget(refreshApis, 1, 2, 1, 1);

        audioHeader = new QLabel(tabAudio);
        audioHeader->setObjectName(QString::fromUtf8("audioHeader"));

        gridAudio->addWidget(audioHeader, 2, 0, 1, 1);

        inpLbl = new QLabel(tabAudio);
        inpLbl->setObjectName(QString::fromUtf8("inpLbl"));

        gridAudio->addWidget(inpLbl, 3, 0, 1, 1);

        inputCombo = new QComboBox(tabAudio);
        inputCombo->setObjectName(QString::fromUtf8("inputCombo"));

        gridAudio->addWidget(inputCombo, 3, 1, 1, 1);

        refreshInput = new QPushButton(tabAudio);
        refreshInput->setObjectName(QString::fromUtf8("refreshInput"));

        gridAudio->addWidget(refreshInput, 3, 2, 1, 1);

        outLbl = new QLabel(tabAudio);
        outLbl->setObjectName(QString::fromUtf8("outLbl"));

        gridAudio->addWidget(outLbl, 4, 0, 1, 1);

        outputCombo = new QComboBox(tabAudio);
        outputCombo->setObjectName(QString::fromUtf8("outputCombo"));

        gridAudio->addWidget(outputCombo, 4, 1, 1, 1);

        refreshOutput = new QPushButton(tabAudio);
        refreshOutput->setObjectName(QString::fromUtf8("refreshOutput"));

        gridAudio->addWidget(refreshOutput, 4, 2, 1, 1);

        deviceInfo = new QLabel(tabAudio);
        deviceInfo->setObjectName(QString::fromUtf8("deviceInfo"));
        deviceInfo->setWordWrap(true);

        gridAudio->addWidget(deviceInfo, 5, 0, 1, 3);

        verticalSpacerForAudio = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridAudio->addItem(verticalSpacerForAudio, 99, 0, 1, 3);

        tabs->addTab(tabAudio, QString());
        tabRecording = new QWidget();
        tabRecording->setObjectName(QString::fromUtf8("tabRecording"));
        gridRecording = new QGridLayout(tabRecording);
        gridRecording->setObjectName(QString::fromUtf8("gridRecording"));
        gridRecording->setHorizontalSpacing(12);
        gridRecording->setVerticalSpacing(8);
        gridRecording->setContentsMargins(6, 6, 6, 6);
        folderLbl = new QLabel(tabRecording);
        folderLbl->setObjectName(QString::fromUtf8("folderLbl"));

        gridRecording->addWidget(folderLbl, 0, 0, 1, 1);

        folderEdit = new QLineEdit(tabRecording);
        folderEdit->setObjectName(QString::fromUtf8("folderEdit"));

        gridRecording->addWidget(folderEdit, 0, 1, 1, 1);

        browseFolder = new QPushButton(tabRecording);
        browseFolder->setObjectName(QString::fromUtf8("browseFolder"));

        gridRecording->addWidget(browseFolder, 0, 2, 1, 1);

        maskLbl = new QLabel(tabRecording);
        maskLbl->setObjectName(QString::fromUtf8("maskLbl"));

        gridRecording->addWidget(maskLbl, 1, 0, 1, 1);

        maskEdit = new QLineEdit(tabRecording);
        maskEdit->setObjectName(QString::fromUtf8("maskEdit"));

        gridRecording->addWidget(maskEdit, 1, 1, 1, 2);

        maxLbl = new QLabel(tabRecording);
        maxLbl->setObjectName(QString::fromUtf8("maxLbl"));

        gridRecording->addWidget(maxLbl, 2, 0, 1, 1);

        maxMinutes = new QSpinBox(tabRecording);
        maxMinutes->setObjectName(QString::fromUtf8("maxMinutes"));
        maxMinutes->setMinimum(1);
        maxMinutes->setMaximum(720);

        gridRecording->addWidget(maxMinutes, 2, 1, 1, 1);

        verticalSpacerForRecording = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridRecording->addItem(verticalSpacerForRecording, 99, 0, 1, 3);

        tabs->addTab(tabRecording, QString());
        tabCalibration = new QWidget();
        tabCalibration->setObjectName(QString::fromUtf8("tabCalibration"));
        gridCalibration = new QGridLayout(tabCalibration);
        gridCalibration->setObjectName(QString::fromUtf8("gridCalibration"));
        gridCalibration->setHorizontalSpacing(12);
        gridCalibration->setVerticalSpacing(8);
        gridCalibration->setContentsMargins(6, 6, 6, 6);
        calibrationFolderLbl = new QLabel(tabCalibration);
        calibrationFolderLbl->setObjectName(QString::fromUtf8("calibrationFolderLbl"));

        gridCalibration->addWidget(calibrationFolderLbl, 1, 0, 1, 1);

        calibrationFolderEdit = new QLineEdit(tabCalibration);
        calibrationFolderEdit->setObjectName(QString::fromUtf8("calibrationFolderEdit"));

        gridCalibration->addWidget(calibrationFolderEdit, 1, 1, 1, 1);

        browseCalibrationFolder = new QPushButton(tabCalibration);
        browseCalibrationFolder->setObjectName(QString::fromUtf8("browseCalibrationFolder"));

        gridCalibration->addWidget(browseCalibrationFolder, 1, 2, 1, 1);

        FFTSize = new QLabel(tabCalibration);
        FFTSize->setObjectName(QString::fromUtf8("FFTSize"));

        gridCalibration->addWidget(FFTSize, 2, 0, 1, 1);

        fftSizeCombo = new QComboBox(tabCalibration);
        fftSizeCombo->setObjectName(QString::fromUtf8("fftSizeCombo"));

        gridCalibration->addWidget(fftSizeCombo, 2, 1, 1, 2);

        SmoothingDepthLbl = new QLabel(tabCalibration);
        SmoothingDepthLbl->setObjectName(QString::fromUtf8("SmoothingDepthLbl"));

        gridCalibration->addWidget(SmoothingDepthLbl, 3, 0, 1, 1);

        smoothingDepth = new QSpinBox(tabCalibration);
        smoothingDepth->setObjectName(QString::fromUtf8("smoothingDepth"));
        smoothingDepth->setMinimum(0);
        smoothingDepth->setMaximum(10);

        gridCalibration->addWidget(smoothingDepth, 3, 1, 1, 2);

        LowerProcessingFrequencyLbl = new QLabel(tabCalibration);
        LowerProcessingFrequencyLbl->setObjectName(QString::fromUtf8("LowerProcessingFrequencyLbl"));

        gridCalibration->addWidget(LowerProcessingFrequencyLbl, 4, 0, 1, 1);

        lowerProcessingFrequency = new QSpinBox(tabCalibration);
        lowerProcessingFrequency->setObjectName(QString::fromUtf8("lowerProcessingFrequency"));
        lowerProcessingFrequency->setMinimum(0);
        lowerProcessingFrequency->setMaximum(1000);

        gridCalibration->addWidget(lowerProcessingFrequency, 4, 1, 1, 2);

        SilenceLevelLbl = new QLabel(tabCalibration);
        SilenceLevelLbl->setObjectName(QString::fromUtf8("SilenceLevelLbl"));

        gridCalibration->addWidget(SilenceLevelLbl, 5, 0, 1, 1);

        silenceLevel = new QDoubleSpinBox(tabCalibration);
        silenceLevel->setObjectName(QString::fromUtf8("silenceLevel"));
        silenceLevel->setMinimum(0.000000000000000);
        silenceLevel->setMaximum(1.000000000000000);
        silenceLevel->setValue(0.000000000000000);
        silenceLevel->setSingleStep(0.000000100000000);

        gridCalibration->addWidget(silenceLevel, 5, 1, 1, 2);

        verticalSpacerForCalibration = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridCalibration->addItem(verticalSpacerForCalibration, 99, 0, 1, 3);

        tabs->addTab(tabCalibration, QString());
        tabStereoLimiter = new QWidget();
        tabStereoLimiter->setObjectName(QString::fromUtf8("tabStereoLimiter"));
        gridStereoLimiter = new QGridLayout(tabStereoLimiter);
        gridStereoLimiter->setObjectName(QString::fromUtf8("gridStereoLimiter"));
        gridStereoLimiter->setHorizontalSpacing(12);
        gridStereoLimiter->setVerticalSpacing(8);
        gridStereoLimiter->setContentsMargins(6, 6, 6, 6);
        CeilingDbLbl = new QLabel(tabStereoLimiter);
        CeilingDbLbl->setObjectName(QString::fromUtf8("CeilingDbLbl"));

        gridStereoLimiter->addWidget(CeilingDbLbl, 0, 0, 1, 1);

        ceilingDb = new QDoubleSpinBox(tabStereoLimiter);
        ceilingDb->setObjectName(QString::fromUtf8("ceilingDb"));
        ceilingDb->setMinimum(-20.000000000000000);
        ceilingDb->setMaximum(20.000000000000000);
        ceilingDb->setValue(-0.100000000000000);
        ceilingDb->setSingleStep(0.100000000000000);

        gridStereoLimiter->addWidget(ceilingDb, 0, 1, 1, 2);

        KneeDbLbl = new QLabel(tabStereoLimiter);
        KneeDbLbl->setObjectName(QString::fromUtf8("KneeDbLbl"));

        gridStereoLimiter->addWidget(KneeDbLbl, 1, 0, 1, 1);

        kneeDb = new QDoubleSpinBox(tabStereoLimiter);
        kneeDb->setObjectName(QString::fromUtf8("kneeDb"));
        kneeDb->setMinimum(-20.000000000000000);
        kneeDb->setMaximum(20.000000000000000);
        kneeDb->setValue(3.000000000000000);
        kneeDb->setSingleStep(0.100000000000000);

        gridStereoLimiter->addWidget(kneeDb, 1, 1, 1, 2);

        LookaheadMs = new QLabel(tabStereoLimiter);
        LookaheadMs->setObjectName(QString::fromUtf8("LookaheadMs"));

        gridStereoLimiter->addWidget(LookaheadMs, 2, 0, 1, 1);

        lookaheadMs = new QDoubleSpinBox(tabStereoLimiter);
        lookaheadMs->setObjectName(QString::fromUtf8("lookaheadMs"));
        lookaheadMs->setMinimum(0.000000000000000);
        lookaheadMs->setMaximum(100.000000000000000);
        lookaheadMs->setValue(2.000000000000000);
        lookaheadMs->setSingleStep(0.100000000000000);

        gridStereoLimiter->addWidget(lookaheadMs, 2, 1, 1, 2);

        AttackMs = new QLabel(tabStereoLimiter);
        AttackMs->setObjectName(QString::fromUtf8("AttackMs"));

        gridStereoLimiter->addWidget(AttackMs, 3, 0, 1, 1);

        attackMs = new QDoubleSpinBox(tabStereoLimiter);
        attackMs->setObjectName(QString::fromUtf8("attackMs"));
        attackMs->setMinimum(0.000000000000000);
        attackMs->setMaximum(100.000000000000000);
        attackMs->setValue(0.000000000000000);
        attackMs->setSingleStep(0.100000000000000);

        gridStereoLimiter->addWidget(attackMs, 3, 1, 1, 2);

        ReleaseMs = new QLabel(tabStereoLimiter);
        ReleaseMs->setObjectName(QString::fromUtf8("ReleaseMs"));

        gridStereoLimiter->addWidget(ReleaseMs, 4, 0, 1, 1);

        releaseMs = new QDoubleSpinBox(tabStereoLimiter);
        releaseMs->setObjectName(QString::fromUtf8("releaseMs"));
        releaseMs->setMinimum(0.000000000000000);
        releaseMs->setMaximum(100.000000000000000);
        releaseMs->setValue(0.000000000000000);
        releaseMs->setSingleStep(0.100000000000000);

        gridStereoLimiter->addWidget(releaseMs, 4, 1, 1, 2);

        verticalSpacerForStereoLimiter = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridStereoLimiter->addItem(verticalSpacerForStereoLimiter, 99, 0, 1, 3);

        tabs->addTab(tabStereoLimiter, QString());

        frameLayout->addWidget(tabs);

        bottomButtons = new QHBoxLayout();
        bottomButtons->setObjectName(QString::fromUtf8("bottomButtons"));
        bottomButtons->setContentsMargins(0, 0, 0, 0);
        applyBtn = new QPushButton(frameRoot);
        applyBtn->setObjectName(QString::fromUtf8("applyBtn"));

        bottomButtons->addWidget(applyBtn);

        bbsp = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        bottomButtons->addItem(bbsp);

        cancelBtn = new QPushButton(frameRoot);
        cancelBtn->setObjectName(QString::fromUtf8("cancelBtn"));

        bottomButtons->addWidget(cancelBtn);

        okBtn = new QPushButton(frameRoot);
        okBtn->setObjectName(QString::fromUtf8("okBtn"));

        bottomButtons->addWidget(okBtn);


        frameLayout->addLayout(bottomButtons);


        mainLayout->addWidget(frameRoot);


        retranslateUi(SettingsWindow);

        QMetaObject::connectSlotsByName(SettingsWindow);
    } // setupUi

    void retranslateUi(QWidget *SettingsWindow)
    {
        SettingsWindow->setWindowTitle(QCoreApplication::translate("SettingsWindow", "Settings", nullptr));
        apiLbl->setText(QCoreApplication::translate("SettingsWindow", "Driver:", nullptr));
        refreshApis->setText(QCoreApplication::translate("SettingsWindow", "Refresh", nullptr));
        audioHeader->setText(QCoreApplication::translate("SettingsWindow", "Audio devices", nullptr));
        audioHeader->setStyleSheet(QCoreApplication::translate("SettingsWindow", "font-weight:bold;", nullptr));
        inpLbl->setText(QCoreApplication::translate("SettingsWindow", "Input device:", nullptr));
        refreshInput->setText(QCoreApplication::translate("SettingsWindow", "Refresh", nullptr));
        outLbl->setText(QCoreApplication::translate("SettingsWindow", "Output device:", nullptr));
        refreshOutput->setText(QCoreApplication::translate("SettingsWindow", "Refresh", nullptr));
        deviceInfo->setText(QCoreApplication::translate("SettingsWindow", "\342\200\224", nullptr));
        tabs->setTabText(tabs->indexOf(tabAudio), QCoreApplication::translate("SettingsWindow", "Audio I/O", nullptr));
        folderLbl->setText(QCoreApplication::translate("SettingsWindow", "Destination folder:", nullptr));
        browseFolder->setText(QCoreApplication::translate("SettingsWindow", "Browse\342\200\246", nullptr));
        maskLbl->setText(QCoreApplication::translate("SettingsWindow", "Filename mask:", nullptr));
        maxLbl->setText(QCoreApplication::translate("SettingsWindow", "Max file duration:", nullptr));
        maxMinutes->setSuffix(QCoreApplication::translate("SettingsWindow", " min", nullptr));
        tabs->setTabText(tabs->indexOf(tabRecording), QCoreApplication::translate("SettingsWindow", "Recording", nullptr));
        calibrationFolderLbl->setText(QCoreApplication::translate("SettingsWindow", "Calibration folder:", nullptr));
        browseCalibrationFolder->setText(QCoreApplication::translate("SettingsWindow", "Browse\342\200\246", nullptr));
        FFTSize->setText(QCoreApplication::translate("SettingsWindow", "FFT Size:", nullptr));
        SmoothingDepthLbl->setText(QCoreApplication::translate("SettingsWindow", "Smoothing Depth:", nullptr));
        LowerProcessingFrequencyLbl->setText(QCoreApplication::translate("SettingsWindow", "Lower Processing Frequency:", nullptr));
        SilenceLevelLbl->setText(QCoreApplication::translate("SettingsWindow", "Silence Level:", nullptr));
        tabs->setTabText(tabs->indexOf(tabCalibration), QCoreApplication::translate("SettingsWindow", "Calibration", nullptr));
        CeilingDbLbl->setText(QCoreApplication::translate("SettingsWindow", "Ceiling, dB:", nullptr));
        KneeDbLbl->setText(QCoreApplication::translate("SettingsWindow", "Knee, dB:", nullptr));
        LookaheadMs->setText(QCoreApplication::translate("SettingsWindow", "Lookahead, Ms:", nullptr));
        AttackMs->setText(QCoreApplication::translate("SettingsWindow", "Attack, Ms:", nullptr));
        ReleaseMs->setText(QCoreApplication::translate("SettingsWindow", "Release, Ms:", nullptr));
        tabs->setTabText(tabs->indexOf(tabStereoLimiter), QCoreApplication::translate("SettingsWindow", "Stereo Limiter", nullptr));
        applyBtn->setText(QCoreApplication::translate("SettingsWindow", "Apply", nullptr));
        cancelBtn->setText(QCoreApplication::translate("SettingsWindow", "Cancel", nullptr));
        okBtn->setText(QCoreApplication::translate("SettingsWindow", "OK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SettingsWindow: public Ui_SettingsWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETTINGSWINDOW_H

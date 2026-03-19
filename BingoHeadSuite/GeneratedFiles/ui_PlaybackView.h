/********************************************************************************
** Form generated from reading UI file 'PlaybackView.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYBACKVIEW_H
#define UI_PLAYBACKVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "Widgets/LevelProgressBar.h"
#include "Widgets/PlaybackPlotWidget.h"
#include "Widgets/ThreeDLabel.h"

QT_BEGIN_NAMESPACE

class Ui_PlaybackView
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
    QStackedWidget *displayStack;
    QWidget *pageTime;
    QVBoxLayout *pageTimeLayout;
    ThreeDLabel *timeLabel;
    QWidget *pageGraph;
    QVBoxLayout *pageGraphLayout;
    PlaybackPlotWidget *plotWidget;
    QSlider *positionSlider;
    QHBoxLayout *sourceLayout;
    QRadioButton *singleFileRadio;
    QRadioButton *folderRadio;
    QSpacerItem *spacer1;
    QComboBox *displayModeCombo;
    QHBoxLayout *fileLayout;
    QLineEdit *fileLineEdit;
    QPushButton *browseButton;
    QHBoxLayout *calibrationLayout;
    QLabel *calibrationLabel;
    QComboBox *calibrationCombo;
    QCheckBox *calibrationUseIt;
    QHBoxLayout *controlsLayout;
    QPushButton *prevButton;
    QPushButton *playStopButton;
    QPushButton *pauseResumeButton;
    QPushButton *nextButton;
    QSpacerItem *spacer2;
    QPushButton *settingsButton;

    void setupUi(QWidget *PlaybackView)
    {
        if (PlaybackView->objectName().isEmpty())
            PlaybackView->setObjectName(QString::fromUtf8("PlaybackView"));
        PlaybackView->setStyleSheet(QString::fromUtf8("\n"
"        QWidget#PlaybackView{background-color:#000000;}\n"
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
"        QRadioButton::indicator:checked{image:url(:/RadioChecked.png);width:16px;"
                        "height:16px;}\n"
"        QRadioButton::indicator:unchecked{image:url(:/RadioUnChecked.png);}\n"
"        QTabWidget::pane{border-top:none;background-color:#181818;color:#0ed145;border-radius:10px;}\n"
"        QTabBar::tab{background-color:#181818;border-bottom:none;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:selected{background-color:#303030;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:hover{background-color:#505050;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QComboBox QAbstractItemView {\n"
"        background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color: #b6ffb6;}\n"
"        QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"        QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"        QComboBox QAbstractItemView::item:hover    { background:#1a"
                        "471a; }\n"
"        QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"        QComboBox QAbstractItemView QScrollBar::handle:vertical { background:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"        QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"        QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"      "));
        mainLayout = new QVBoxLayout(PlaybackView);
        mainLayout->setSpacing(8);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(8, 8, 8, 8);
        frameRoot = new QFrame(PlaybackView);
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


        frameLayout->addLayout(levelsLayout);

        displayStack = new QStackedWidget(frameRoot);
        displayStack->setObjectName(QString::fromUtf8("displayStack"));
        pageTime = new QWidget();
        pageTime->setObjectName(QString::fromUtf8("pageTime"));
        pageTimeLayout = new QVBoxLayout(pageTime);
        pageTimeLayout->setObjectName(QString::fromUtf8("pageTimeLayout"));
        pageTimeLayout->setContentsMargins(0,0,0,0);
        timeLabel = new ThreeDLabel(pageTime);
        timeLabel->setObjectName(QString::fromUtf8("timeLabel"));
        timeLabel->setAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
        timeLabel->setMinimumHeight(36);
        QFont font;
        font.setPointSize(60);
        font.setBold(true);
        timeLabel->setFont(font);

        pageTimeLayout->addWidget(timeLabel);

        displayStack->addWidget(pageTime);
        pageGraph = new QWidget();
        pageGraph->setObjectName(QString::fromUtf8("pageGraph"));
        pageGraphLayout = new QVBoxLayout(pageGraph);
        pageGraphLayout->setObjectName(QString::fromUtf8("pageGraphLayout"));
        pageGraphLayout->setContentsMargins(0,0,0,0);
        plotWidget = new PlaybackPlotWidget(pageGraph);
        plotWidget->setObjectName(QString::fromUtf8("plotWidget"));

        pageGraphLayout->addWidget(plotWidget);

        displayStack->addWidget(pageGraph);

        frameLayout->addWidget(displayStack);

        positionSlider = new QSlider(frameRoot);
        positionSlider->setObjectName(QString::fromUtf8("positionSlider"));
        positionSlider->setOrientation(Qt::Horizontal);
        positionSlider->setMinimum(0);
        positionSlider->setMaximum(1000);
        positionSlider->setValue(0);

        frameLayout->addWidget(positionSlider);

        sourceLayout = new QHBoxLayout();
        sourceLayout->setObjectName(QString::fromUtf8("sourceLayout"));
        singleFileRadio = new QRadioButton(frameRoot);
        singleFileRadio->setObjectName(QString::fromUtf8("singleFileRadio"));

        sourceLayout->addWidget(singleFileRadio);

        folderRadio = new QRadioButton(frameRoot);
        folderRadio->setObjectName(QString::fromUtf8("folderRadio"));

        sourceLayout->addWidget(folderRadio);

        spacer1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sourceLayout->addItem(spacer1);

        displayModeCombo = new QComboBox(frameRoot);
        displayModeCombo->addItem(QString());
        displayModeCombo->addItem(QString());
        displayModeCombo->addItem(QString());
        displayModeCombo->addItem(QString());
        displayModeCombo->addItem(QString());
        displayModeCombo->setObjectName(QString::fromUtf8("displayModeCombo"));

        sourceLayout->addWidget(displayModeCombo);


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

        calibrationLayout = new QHBoxLayout();
        calibrationLayout->setObjectName(QString::fromUtf8("calibrationLayout"));
        calibrationLabel = new QLabel(frameRoot);
        calibrationLabel->setObjectName(QString::fromUtf8("calibrationLabel"));

        calibrationLayout->addWidget(calibrationLabel);

        calibrationCombo = new QComboBox(frameRoot);
        calibrationCombo->setObjectName(QString::fromUtf8("calibrationCombo"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(calibrationCombo->sizePolicy().hasHeightForWidth());
        calibrationCombo->setSizePolicy(sizePolicy);

        calibrationLayout->addWidget(calibrationCombo);

        calibrationUseIt = new QCheckBox(frameRoot);
        calibrationUseIt->setObjectName(QString::fromUtf8("calibrationUseIt"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(calibrationUseIt->sizePolicy().hasHeightForWidth());
        calibrationUseIt->setSizePolicy(sizePolicy1);

        calibrationLayout->addWidget(calibrationUseIt);


        frameLayout->addLayout(calibrationLayout);

        controlsLayout = new QHBoxLayout();
        controlsLayout->setObjectName(QString::fromUtf8("controlsLayout"));
        prevButton = new QPushButton(frameRoot);
        prevButton->setObjectName(QString::fromUtf8("prevButton"));
        prevButton->setEnabled(false);

        controlsLayout->addWidget(prevButton);

        playStopButton = new QPushButton(frameRoot);
        playStopButton->setObjectName(QString::fromUtf8("playStopButton"));

        controlsLayout->addWidget(playStopButton);

        pauseResumeButton = new QPushButton(frameRoot);
        pauseResumeButton->setObjectName(QString::fromUtf8("pauseResumeButton"));
        pauseResumeButton->setEnabled(false);

        controlsLayout->addWidget(pauseResumeButton);

        nextButton = new QPushButton(frameRoot);
        nextButton->setObjectName(QString::fromUtf8("nextButton"));
        nextButton->setEnabled(false);

        controlsLayout->addWidget(nextButton);

        spacer2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        controlsLayout->addItem(spacer2);

        settingsButton = new QPushButton(frameRoot);
        settingsButton->setObjectName(QString::fromUtf8("settingsButton"));

        controlsLayout->addWidget(settingsButton);


        frameLayout->addLayout(controlsLayout);


        mainLayout->addWidget(frameRoot);


        retranslateUi(PlaybackView);

        displayStack->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(PlaybackView);
    } // setupUi

    void retranslateUi(QWidget *PlaybackView)
    {
        PlaybackView->setWindowTitle(QCoreApplication::translate("PlaybackView", "Playback", nullptr));
        leftLabel->setText(QCoreApplication::translate("PlaybackView", "L", nullptr));
        rightLabel->setText(QCoreApplication::translate("PlaybackView", "R", nullptr));
        timeLabel->setText(QCoreApplication::translate("PlaybackView", "00:00", nullptr));
        singleFileRadio->setText(QCoreApplication::translate("PlaybackView", "Single file", nullptr));
        folderRadio->setText(QCoreApplication::translate("PlaybackView", "Folder", nullptr));
        displayModeCombo->setItemText(0, QCoreApplication::translate("PlaybackView", "Time", nullptr));
        displayModeCombo->setItemText(1, QCoreApplication::translate("PlaybackView", "Waveform", nullptr));
        displayModeCombo->setItemText(2, QCoreApplication::translate("PlaybackView", "Amplitude spectrum", nullptr));
        displayModeCombo->setItemText(3, QCoreApplication::translate("PlaybackView", "Phase spectrum", nullptr));
        displayModeCombo->setItemText(4, QCoreApplication::translate("PlaybackView", "Stage", nullptr));

        fileLineEdit->setPlaceholderText(QCoreApplication::translate("PlaybackView", "Choose a file (or folder from Settings)", nullptr));
        browseButton->setText(QCoreApplication::translate("PlaybackView", "Browse", nullptr));
        calibrationLabel->setText(QCoreApplication::translate("PlaybackView", "Calibration", nullptr));
        playStopButton->setText(QCoreApplication::translate("PlaybackView", "Play", nullptr));
        pauseResumeButton->setText(QCoreApplication::translate("PlaybackView", "Pause", nullptr));
        settingsButton->setText(QCoreApplication::translate("PlaybackView", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PlaybackView: public Ui_PlaybackView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYBACKVIEW_H

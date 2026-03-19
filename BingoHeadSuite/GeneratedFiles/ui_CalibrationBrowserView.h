/********************************************************************************
** Form generated from reading UI file 'CalibrationBrowserView.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CALIBRATIONBROWSERVIEW_H
#define UI_CALIBRATIONBROWSERVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "Widgets/LevelProgressBar.h"
#include "Widgets/ThreeDLabel.h"
#include "calibrationchartwidget.h"
#include "calibrationdetailspanel.h"

QT_BEGIN_NAMESPACE

class Ui_CalibrationBrowserView
{
public:
    QVBoxLayout *mainLayout;
    QFrame *frameRoot;
    QVBoxLayout *frameLayout;
    QWidget *titleBar;
    QHBoxLayout *titleLayout;
    QSpacerItem *spacerL;
    QLabel *titleLabel;
    QSpacerItem *spacerR;
    QToolButton *btnMin;
    QToolButton *btnClose;
    QHBoxLayout *contentLayout;
    QSplitter *leftSplitter;
    QListWidget *listCalibrations;
    CalibrationDetailsPanel *detailsPanel;
    QWidget *rightPane;
    QVBoxLayout *rightLayout;
    CalibrationChartWidget *chartWidget;
    QHBoxLayout *bottomBar;
    QSpacerItem *bottomLeftOffset;
    QLabel *labelGraphType;
    QComboBox *graphTypeCombo;
    QSpacerItem *hspc;

    void setupUi(QWidget *CalibrationBrowserView)
    {
        if (CalibrationBrowserView->objectName().isEmpty())
            CalibrationBrowserView->setObjectName(QString::fromUtf8("CalibrationBrowserView"));
        CalibrationBrowserView->setStyleSheet(QString::fromUtf8("\n"
"        QWidget#CalibrationBrowserView{background-color:#181818;color:#0ed145;border-radius:10px;}\n"
"        QFrame#frameRoot{background-color:#181818;color:#0ed145;border:1px solid #333;border-radius:10px;}\n"
"        QLabel{color:#0ed145;}\n"
"        QLineEdit,QComboBox,QSpinBox,QCheckBox,QRadioButton,QListWidget{background:#181818;color:#0ed145;border:1px solid #333;border-radius:6px;padding:4px;}\n"
"        QSlider::groove:horizontal{height:6px;background:#1f1f1f;border-radius:3px;}\n"
"        QSlider::handle:horizontal{image:url(:/SliderPointer.png);width:16px;height:16px;margin:-5px 0;}\n"
"        QPushButton{background:#181818;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QPushButton:hover{background:#505050;}\n"
"        QPushButton:disabled{color:#4a4a4a;}\n"
"        QDoubleSpinBox::indicator:checked{image:url(:/Checked.png);width:16px;height:16px;}\n"
"        QDoubleSpinBox::indicator:unchecked{image:url(:/UnChecked.png);}\n"
"        QRadioButton::indi"
                        "cator:checked{image:url(:/RadioChecked.png);width:16px;height:16px;}\n"
"        QRadioButton::indicator:unchecked{image:url(:/RadioUnChecked.png);}\n"
"        QTabWidget::pane{border-top:none;background-color:#181818;color:#0ed145;border-radius:10px;}\n"
"        QTabBar::tab{background-color:#181818;border-bottom:none;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:selected{background-color:#303030;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QTabBar::tab:hover{background-color:#505050;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"        QToolButton {\n"
"        background: #181818;\n"
"        color: #0ed145;\n"
"        border: 1px solid #333;\n"
"        border-radius: 6px;\n"
"        padding: 3px 6px;\n"
"        }\n"
"        QToolButton:hover { background: #505050; }\n"
"        #titleBar {\n"
"        background:#181818;\n"
"        border-radius:10px 10px 0 0;\n"
"        padding:4px 6px;\n"
""
                        "        }\n"
"        #titleLabel {\n"
"        background:#181818;\n"
"        color:#0ed145;\n"
"        font-weight:bold;\n"
"        }\n"
"        QListWidget::item:selected { background:#123b12; color:#b6ffb6; }\n"
"        QListView::indicator { width:14px; height:14px; }\n"
"        QListView::indicator:unchecked { image:url(:/UnChecked.png); }\n"
"        QListView::indicator:checked   { image:url(:/Checked.png); }\n"
"\n"
"        QComboBox QAbstractItemView {\n"
"        background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color: #b6ffb6;}\n"
"        QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"        QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"        QComboBox QAbstractItemView::item:hover    { background:#1a471a; }\n"
"        QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"        QComboBox QAbstractItemView Q"
                        "ScrollBar::handle:vertical { background:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"        QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"        QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"      "));
        mainLayout = new QVBoxLayout(CalibrationBrowserView);
        mainLayout->setSpacing(18);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(18, 18, 18, 18);
        frameRoot = new QFrame(CalibrationBrowserView);
        frameRoot->setObjectName(QString::fromUtf8("frameRoot"));
        frameRoot->setFrameShape(QFrame::NoFrame);
        frameLayout = new QVBoxLayout(frameRoot);
        frameLayout->setSpacing(8);
        frameLayout->setObjectName(QString::fromUtf8("frameLayout"));
        frameLayout->setContentsMargins(12, 12, 12, 12);
        titleBar = new QWidget(frameRoot);
        titleBar->setObjectName(QString::fromUtf8("titleBar"));
        titleLayout = new QHBoxLayout(titleBar);
        titleLayout->setObjectName(QString::fromUtf8("titleLayout"));
        titleLayout->setContentsMargins(8, 4, 8, 4);
        spacerL = new QSpacerItem(20, 10, QSizePolicy::Expanding, QSizePolicy::Minimum);

        titleLayout->addItem(spacerL);

        titleLabel = new QLabel(titleBar);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setAlignment(Qt::AlignCenter);
        QFont font;
        font.setBold(true);
        titleLabel->setFont(font);

        titleLayout->addWidget(titleLabel);

        spacerR = new QSpacerItem(20, 10, QSizePolicy::Expanding, QSizePolicy::Minimum);

        titleLayout->addItem(spacerR);

        btnMin = new QToolButton(titleBar);
        btnMin->setObjectName(QString::fromUtf8("btnMin"));

        titleLayout->addWidget(btnMin);

        btnClose = new QToolButton(titleBar);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));

        titleLayout->addWidget(btnClose);


        frameLayout->addWidget(titleBar);

        contentLayout = new QHBoxLayout();
        contentLayout->setSpacing(10);
        contentLayout->setObjectName(QString::fromUtf8("contentLayout"));
        leftSplitter = new QSplitter(frameRoot);
        leftSplitter->setObjectName(QString::fromUtf8("leftSplitter"));
        leftSplitter->setOrientation(Qt::Vertical);
        listCalibrations = new QListWidget(leftSplitter);
        listCalibrations->setObjectName(QString::fromUtf8("listCalibrations"));
        listCalibrations->setSelectionMode(QAbstractItemView::SingleSelection);
        listCalibrations->setAlternatingRowColors(true);
        leftSplitter->addWidget(listCalibrations);
        detailsPanel = new CalibrationDetailsPanel(leftSplitter);
        detailsPanel->setObjectName(QString::fromUtf8("detailsPanel"));
        leftSplitter->addWidget(detailsPanel);

        contentLayout->addWidget(leftSplitter);

        rightPane = new QWidget(frameRoot);
        rightPane->setObjectName(QString::fromUtf8("rightPane"));
        rightLayout = new QVBoxLayout(rightPane);
        rightLayout->setSpacing(6);
        rightLayout->setObjectName(QString::fromUtf8("rightLayout"));
        rightLayout->setContentsMargins(0, 0, 0, 0);
        chartWidget = new CalibrationChartWidget(rightPane);
        chartWidget->setObjectName(QString::fromUtf8("chartWidget"));

        rightLayout->addWidget(chartWidget);

        bottomBar = new QHBoxLayout();
        bottomBar->setObjectName(QString::fromUtf8("bottomBar"));
        bottomBar->setContentsMargins(0, 0, 0, 0);
        bottomLeftOffset = new QSpacerItem(40, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        bottomBar->addItem(bottomLeftOffset);

        labelGraphType = new QLabel(rightPane);
        labelGraphType->setObjectName(QString::fromUtf8("labelGraphType"));

        bottomBar->addWidget(labelGraphType);

        graphTypeCombo = new QComboBox(rightPane);
        graphTypeCombo->setObjectName(QString::fromUtf8("graphTypeCombo"));

        bottomBar->addWidget(graphTypeCombo);

        hspc = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        bottomBar->addItem(hspc);


        rightLayout->addLayout(bottomBar);


        contentLayout->addWidget(rightPane);


        frameLayout->addLayout(contentLayout);


        mainLayout->addWidget(frameRoot);


        retranslateUi(CalibrationBrowserView);

        QMetaObject::connectSlotsByName(CalibrationBrowserView);
    } // setupUi

    void retranslateUi(QWidget *CalibrationBrowserView)
    {
        CalibrationBrowserView->setWindowTitle(QCoreApplication::translate("CalibrationBrowserView", "Calibration Analyzer", nullptr));
        titleLabel->setText(QCoreApplication::translate("CalibrationBrowserView", "Calibration Analyzer", nullptr));
        btnMin->setText(QCoreApplication::translate("CalibrationBrowserView", "\342\200\223", nullptr));
#if QT_CONFIG(tooltip)
        btnMin->setToolTip(QCoreApplication::translate("CalibrationBrowserView", "Minimize", nullptr));
#endif // QT_CONFIG(tooltip)
        btnClose->setText(QCoreApplication::translate("CalibrationBrowserView", "\303\227", nullptr));
#if QT_CONFIG(tooltip)
        btnClose->setToolTip(QCoreApplication::translate("CalibrationBrowserView", "Close", nullptr));
#endif // QT_CONFIG(tooltip)
        labelGraphType->setText(QCoreApplication::translate("CalibrationBrowserView", "Graph type:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CalibrationBrowserView: public Ui_CalibrationBrowserView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CALIBRATIONBROWSERVIEW_H

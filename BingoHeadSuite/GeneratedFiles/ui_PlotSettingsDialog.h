/********************************************************************************
** Form generated from reading UI file 'PlotSettingsDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLOTSETTINGSDIALOG_H
#define UI_PLOTSETTINGSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_PlotSettingsDialog
{
public:
    QVBoxLayout *vMain;
    QHBoxLayout *hTop;
    QGroupBox *grpX;
    QGridLayout *gridX;
    QCheckBox *chkAutoX;
    QLabel *lblMinX;
    QDoubleSpinBox *spinMinX;
    QLabel *lblMaxX;
    QDoubleSpinBox *spinMaxX;
    QCheckBox *chkShowHorizontalGrid;
    QCheckBox *chkShowHorizontalTick;
    QGroupBox *grpY;
    QGridLayout *gridY;
    QCheckBox *chkAutoY;
    QLabel *lblMinY;
    QDoubleSpinBox *spinMinY;
    QLabel *lblMaxY;
    QDoubleSpinBox *spinMaxY;
    QCheckBox *chkShowVerticalGrid;
    QCheckBox *chkShowVerticalTick;
    QGroupBox *grpGraphicalDetails;
    QVBoxLayout *hGrid;
    QCheckBox *chkShowLegend;
    QCheckBox *chkAntialias;
    QHBoxLayout *hBtns;
    QSpacerItem *sp2;
    QPushButton *btnOk;
    QPushButton *btnCancel;

    void setupUi(QDialog *PlotSettingsDialog)
    {
        if (PlotSettingsDialog->objectName().isEmpty())
            PlotSettingsDialog->setObjectName(QString::fromUtf8("PlotSettingsDialog"));
        PlotSettingsDialog->setStyleSheet(QString::fromUtf8("\n"
"      QDialog{background:#181818;color:#0ed145;border-radius:10px;}\n"
"      QLabel{color:#0ed145;}\n"
"      QGroupBox{border:1px solid #2a2a2a;border-radius:8px;margin-top:16px;padding-top:8px;}\n"
"      QGroupBox::title{subcontrol-origin:margin;left:10px;padding:0 4px;color:#0ed145; font-size:18px; font-weight:bold}\n"
"      QLineEdit,QDoubleSpinBox{background:#181818;color:#0ed145;border:1px solid #333;border-radius:6px;padding:4px;}\n"
"      QCheckBox{spacing:8px;}\n"
"      QCheckBox::indicator:checked{image:url(:/Checked.png);width:16px;height:16px;}\n"
"      QCheckBox::indicator:unchecked{image:url(:/UnChecked.png);}\n"
"      QPushButton{background:#181818;color:#0ed145;border:1px solid #333;border-radius:8px;padding:8px;}\n"
"      QPushButton:hover{background:#303030;}\n"
"      QPushButton:disabled{color:#4a4a4a;}\n"
"      QComboBox QAbstractItemView {\n"
"      background: #0f0f10;color: #0ed145;border: 1px solid #303030;outline: none;selection-background-color: #123b12;selection-color:"
                        " #b6ffb6;}\n"
"      QComboBox QAbstractItemView::item { padding: 4px 10px;height: 22px;}\n"
"      QComboBox QAbstractItemView::item:selected { background:#123b12; color:#b6ffb6; }\n"
"      QComboBox QAbstractItemView::item:hover    { background:#1a471a; }\n"
"      QComboBox QAbstractItemView QScrollBar:vertical { background:#0f0f10; width:10px; margin:0; }\n"
"      QComboBox QAbstractItemView QScrollBar::handle:vertical { background:#2a2a2a; min-height:24px; border-radius:4px; }\n"
"      QComboBox QAbstractItemView QScrollBar::add-line:vertical,\n"
"      QComboBox QAbstractItemView QScrollBar::sub-line:vertical { height:0; }\n"
"    "));
        vMain = new QVBoxLayout(PlotSettingsDialog);
        vMain->setSpacing(10);
        vMain->setObjectName(QString::fromUtf8("vMain"));
        vMain->setContentsMargins(10, 10, 10, 10);
        hTop = new QHBoxLayout();
        hTop->setSpacing(10);
        hTop->setObjectName(QString::fromUtf8("hTop"));
        grpX = new QGroupBox(PlotSettingsDialog);
        grpX->setObjectName(QString::fromUtf8("grpX"));
        gridX = new QGridLayout(grpX);
        gridX->setObjectName(QString::fromUtf8("gridX"));
        gridX->setHorizontalSpacing(8);
        gridX->setVerticalSpacing(6);
        gridX->setContentsMargins(8, 8, 8, 8);
        chkAutoX = new QCheckBox(grpX);
        chkAutoX->setObjectName(QString::fromUtf8("chkAutoX"));
        chkAutoX->setChecked(true);

        gridX->addWidget(chkAutoX, 0, 0, 1, 3);

        lblMinX = new QLabel(grpX);
        lblMinX->setObjectName(QString::fromUtf8("lblMinX"));

        gridX->addWidget(lblMinX, 1, 0, 1, 1);

        spinMinX = new QDoubleSpinBox(grpX);
        spinMinX->setObjectName(QString::fromUtf8("spinMinX"));
        spinMinX->setDecimals(6);
        spinMinX->setMinimum(-1000000000000.000000000000000);
        spinMinX->setMaximum(1000000000000.000000000000000);
        spinMinX->setValue(0.000000000000000);
        spinMinX->setEnabled(false);

        gridX->addWidget(spinMinX, 1, 1, 1, 2);

        lblMaxX = new QLabel(grpX);
        lblMaxX->setObjectName(QString::fromUtf8("lblMaxX"));

        gridX->addWidget(lblMaxX, 2, 0, 1, 1);

        spinMaxX = new QDoubleSpinBox(grpX);
        spinMaxX->setObjectName(QString::fromUtf8("spinMaxX"));
        spinMaxX->setDecimals(6);
        spinMaxX->setMinimum(-1000000000000.000000000000000);
        spinMaxX->setMaximum(1000000000000.000000000000000);
        spinMaxX->setValue(1.000000000000000);
        spinMaxX->setEnabled(false);

        gridX->addWidget(spinMaxX, 2, 1, 1, 2);

        chkShowHorizontalGrid = new QCheckBox(grpX);
        chkShowHorizontalGrid->setObjectName(QString::fromUtf8("chkShowHorizontalGrid"));
        chkShowHorizontalGrid->setChecked(true);

        gridX->addWidget(chkShowHorizontalGrid, 3, 0, 1, 3);

        chkShowHorizontalTick = new QCheckBox(grpX);
        chkShowHorizontalTick->setObjectName(QString::fromUtf8("chkShowHorizontalTick"));
        chkShowHorizontalTick->setChecked(true);

        gridX->addWidget(chkShowHorizontalTick, 4, 0, 1, 3);


        hTop->addWidget(grpX);

        grpY = new QGroupBox(PlotSettingsDialog);
        grpY->setObjectName(QString::fromUtf8("grpY"));
        gridY = new QGridLayout(grpY);
        gridY->setObjectName(QString::fromUtf8("gridY"));
        gridY->setHorizontalSpacing(8);
        gridY->setVerticalSpacing(6);
        gridY->setContentsMargins(8, 8, 8, 8);
        chkAutoY = new QCheckBox(grpY);
        chkAutoY->setObjectName(QString::fromUtf8("chkAutoY"));
        chkAutoY->setChecked(true);

        gridY->addWidget(chkAutoY, 0, 0, 1, 3);

        lblMinY = new QLabel(grpY);
        lblMinY->setObjectName(QString::fromUtf8("lblMinY"));

        gridY->addWidget(lblMinY, 1, 0, 1, 1);

        spinMinY = new QDoubleSpinBox(grpY);
        spinMinY->setObjectName(QString::fromUtf8("spinMinY"));
        spinMinY->setDecimals(6);
        spinMinY->setMinimum(-1000000000000.000000000000000);
        spinMinY->setMaximum(1000000000000.000000000000000);
        spinMinY->setValue(0.000000000000000);
        spinMinY->setEnabled(false);

        gridY->addWidget(spinMinY, 1, 1, 1, 2);

        lblMaxY = new QLabel(grpY);
        lblMaxY->setObjectName(QString::fromUtf8("lblMaxY"));

        gridY->addWidget(lblMaxY, 2, 0, 1, 1);

        spinMaxY = new QDoubleSpinBox(grpY);
        spinMaxY->setObjectName(QString::fromUtf8("spinMaxY"));
        spinMaxY->setDecimals(6);
        spinMaxY->setMinimum(-1000000000000.000000000000000);
        spinMaxY->setMaximum(1000000000000.000000000000000);
        spinMaxY->setValue(1.000000000000000);
        spinMaxY->setEnabled(false);

        gridY->addWidget(spinMaxY, 2, 1, 1, 2);

        chkShowVerticalGrid = new QCheckBox(grpY);
        chkShowVerticalGrid->setObjectName(QString::fromUtf8("chkShowVerticalGrid"));
        chkShowVerticalGrid->setChecked(true);

        gridY->addWidget(chkShowVerticalGrid, 3, 0, 1, 3);

        chkShowVerticalTick = new QCheckBox(grpY);
        chkShowVerticalTick->setObjectName(QString::fromUtf8("chkShowVerticalTick"));
        chkShowVerticalTick->setChecked(true);

        gridY->addWidget(chkShowVerticalTick, 4, 0, 1, 3);


        hTop->addWidget(grpY);


        vMain->addLayout(hTop);

        grpGraphicalDetails = new QGroupBox(PlotSettingsDialog);
        grpGraphicalDetails->setObjectName(QString::fromUtf8("grpGraphicalDetails"));
        hGrid = new QVBoxLayout(grpGraphicalDetails);
        hGrid->setObjectName(QString::fromUtf8("hGrid"));
        hGrid->setContentsMargins(8, 8, 8, 8);
        chkShowLegend = new QCheckBox(grpGraphicalDetails);
        chkShowLegend->setObjectName(QString::fromUtf8("chkShowLegend"));
        chkShowLegend->setChecked(true);

        hGrid->addWidget(chkShowLegend);

        chkAntialias = new QCheckBox(grpGraphicalDetails);
        chkAntialias->setObjectName(QString::fromUtf8("chkAntialias"));
        chkAntialias->setChecked(true);

        hGrid->addWidget(chkAntialias);


        vMain->addWidget(grpGraphicalDetails);

        hBtns = new QHBoxLayout();
        hBtns->setObjectName(QString::fromUtf8("hBtns"));
        hBtns->setContentsMargins(0, 0, 0, 0);
        sp2 = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hBtns->addItem(sp2);

        btnOk = new QPushButton(PlotSettingsDialog);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));

        hBtns->addWidget(btnOk);

        btnCancel = new QPushButton(PlotSettingsDialog);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));

        hBtns->addWidget(btnCancel);


        vMain->addLayout(hBtns);


        retranslateUi(PlotSettingsDialog);

        QMetaObject::connectSlotsByName(PlotSettingsDialog);
    } // setupUi

    void retranslateUi(QDialog *PlotSettingsDialog)
    {
        PlotSettingsDialog->setWindowTitle(QCoreApplication::translate("PlotSettingsDialog", "Plot Settings", nullptr));
        grpX->setTitle(QCoreApplication::translate("PlotSettingsDialog", "Horizontal axis (X)", nullptr));
        chkAutoX->setText(QCoreApplication::translate("PlotSettingsDialog", "Auto (fit curves)", nullptr));
        lblMinX->setText(QCoreApplication::translate("PlotSettingsDialog", "Min:", nullptr));
        lblMaxX->setText(QCoreApplication::translate("PlotSettingsDialog", "Max:", nullptr));
        chkShowHorizontalGrid->setText(QCoreApplication::translate("PlotSettingsDialog", "Show grid lines", nullptr));
        chkShowHorizontalTick->setText(QCoreApplication::translate("PlotSettingsDialog", "Show tick", nullptr));
        grpY->setTitle(QCoreApplication::translate("PlotSettingsDialog", "Vertical axis (Y)", nullptr));
        chkAutoY->setText(QCoreApplication::translate("PlotSettingsDialog", "Auto (fit curves)", nullptr));
        lblMinY->setText(QCoreApplication::translate("PlotSettingsDialog", "Min:", nullptr));
        lblMaxY->setText(QCoreApplication::translate("PlotSettingsDialog", "Max:", nullptr));
        chkShowVerticalGrid->setText(QCoreApplication::translate("PlotSettingsDialog", "Show grid lines", nullptr));
        chkShowVerticalTick->setText(QCoreApplication::translate("PlotSettingsDialog", "Show tick", nullptr));
        grpGraphicalDetails->setTitle(QCoreApplication::translate("PlotSettingsDialog", "Graphical Details", nullptr));
        chkShowLegend->setText(QCoreApplication::translate("PlotSettingsDialog", "Show Legend", nullptr));
        chkAntialias->setText(QCoreApplication::translate("PlotSettingsDialog", "Antialias", nullptr));
        btnOk->setText(QCoreApplication::translate("PlotSettingsDialog", "OK", nullptr));
        btnCancel->setText(QCoreApplication::translate("PlotSettingsDialog", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PlotSettingsDialog: public Ui_PlotSettingsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLOTSETTINGSDIALOG_H

/********************************************************************************
** Form generated from reading UI file 'AboutDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTDIALOG_H
#define UI_ABOUTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_AboutDialog
{
public:
    QVBoxLayout *root;
    QLabel *titleLabel;
    QLabel *pictureLabel;
    QFrame *card;
    QVBoxLayout *cardLayout;
    QLabel *descLabel;
    QGridLayout *grid;
    QLabel *verLbl;
    QLabel *verVal;
    QLabel *buildLbl;
    QLabel *buildVal;
    QLabel *supportLbl;
    QLabel *supportVal;
    QHBoxLayout *btnRow;
    QPushButton *okBtn;

    void setupUi(QDialog *AboutDialog)
    {
        if (AboutDialog->objectName().isEmpty())
            AboutDialog->setObjectName(QString::fromUtf8("AboutDialog"));
        AboutDialog->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
        AboutDialog->setStyleSheet(QString::fromUtf8("\n"
"      QDialog{ background:#181818; color:#0ed145; border-radius:10px; }\n"
"      QLabel{ color:#0ed145; }\n"
"      #titleLabel{ font-weight:bold; font-size:18px; }\n"
"      #descLabel{ color:#0ed145; font-size:18px; }\n"
"      QFrame#card{ background:#111; border:1px solid #2a2a2a; border-radius:10px; }\n"
"      QPushButton{\n"
"      background:#181818; color:#0ed145; border:1px solid #333;\n"
"      border-radius:12px; padding:12px 24px; font-weight:bold;\n"
"      }\n"
"      QPushButton:hover{ background:#303030; }\n"
"      QPushButton:pressed{ background:#222; }\n"
"    "));
        root = new QVBoxLayout(AboutDialog);
        root->setSpacing(12);
        root->setObjectName(QString::fromUtf8("root"));
        root->setContentsMargins(12, 12, 12, 12);
        titleLabel = new QLabel(AboutDialog);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setAlignment(Qt::AlignHCenter);

        root->addWidget(titleLabel);

        pictureLabel = new QLabel(AboutDialog);
        pictureLabel->setObjectName(QString::fromUtf8("pictureLabel"));
        pictureLabel->setAlignment(Qt::AlignHCenter);
        pictureLabel->setStyleSheet(QString::fromUtf8("\n"
"      QLabel{image:url(:/Head.png);}\n"
"    "));
        pictureLabel->setMinimumSize(QSize(256, 256));

        root->addWidget(pictureLabel);

        card = new QFrame(AboutDialog);
        card->setObjectName(QString::fromUtf8("card"));
        cardLayout = new QVBoxLayout(card);
        cardLayout->setSpacing(10);
        cardLayout->setObjectName(QString::fromUtf8("cardLayout"));
        cardLayout->setContentsMargins(16, 16, 16, 16);
        descLabel = new QLabel(card);
        descLabel->setObjectName(QString::fromUtf8("descLabel"));
        descLabel->setAlignment(Qt::AlignJustify);
        descLabel->setWordWrap(true);

        cardLayout->addWidget(descLabel);

        grid = new QGridLayout();
        grid->setObjectName(QString::fromUtf8("grid"));
        grid->setHorizontalSpacing(12);
        grid->setVerticalSpacing(6);
        verLbl = new QLabel(card);
        verLbl->setObjectName(QString::fromUtf8("verLbl"));

        grid->addWidget(verLbl, 0, 0, 1, 1);

        verVal = new QLabel(card);
        verVal->setObjectName(QString::fromUtf8("verVal"));

        grid->addWidget(verVal, 0, 1, 1, 1);

        buildLbl = new QLabel(card);
        buildLbl->setObjectName(QString::fromUtf8("buildLbl"));

        grid->addWidget(buildLbl, 1, 0, 1, 1);

        buildVal = new QLabel(card);
        buildVal->setObjectName(QString::fromUtf8("buildVal"));

        grid->addWidget(buildVal, 1, 1, 1, 1);

        supportLbl = new QLabel(card);
        supportLbl->setObjectName(QString::fromUtf8("supportLbl"));

        grid->addWidget(supportLbl, 2, 0, 1, 1);

        supportVal = new QLabel(card);
        supportVal->setObjectName(QString::fromUtf8("supportVal"));

        grid->addWidget(supportVal, 2, 1, 1, 1);


        cardLayout->addLayout(grid);


        root->addWidget(card);

        btnRow = new QHBoxLayout();
        btnRow->setObjectName(QString::fromUtf8("btnRow"));
        okBtn = new QPushButton(AboutDialog);
        okBtn->setObjectName(QString::fromUtf8("okBtn"));

        btnRow->addWidget(okBtn);


        root->addLayout(btnRow);


        retranslateUi(AboutDialog);

        QMetaObject::connectSlotsByName(AboutDialog);
    } // setupUi

    void retranslateUi(QDialog *AboutDialog)
    {
        AboutDialog->setWindowTitle(QCoreApplication::translate("AboutDialog", "About", nullptr));
        titleLabel->setText(QCoreApplication::translate("AboutDialog", "BingoHeadSuite", nullptr));
        descLabel->setText(QCoreApplication::translate("AboutDialog", "A tool for recording and playback of binaural (stereo) sound, featuring hardware calibration support.", nullptr));
        verLbl->setText(QCoreApplication::translate("AboutDialog", "Version:", nullptr));
        verVal->setText(QCoreApplication::translate("AboutDialog", "1.0.0.1673", nullptr));
        buildLbl->setText(QCoreApplication::translate("AboutDialog", "Build date:", nullptr));
        buildVal->setText(QCoreApplication::translate("AboutDialog", "2025.09.20", nullptr));
        supportLbl->setText(QCoreApplication::translate("AboutDialog", "Support:", nullptr));
        supportVal->setText(QCoreApplication::translate("AboutDialog", "bingo.head.lab@inbox.ru", nullptr));
        okBtn->setText(QCoreApplication::translate("AboutDialog", "OK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AboutDialog: public Ui_AboutDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTDIALOG_H

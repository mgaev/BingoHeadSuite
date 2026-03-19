#include "AboutDialog.h"
#include "ui_AboutDialog.h"
#include <QCoreApplication>
#include <QString>
#include <QDateTime>
#include <QGraphicsDropShadowEffect>

#include "..\Version\version.h"

AboutDialog::AboutDialog(QWidget* parent)
    : QDialog(parent), ui(new Ui::AboutDialog) {
    ui->setupUi(this);

    //auto *shadow = new QGraphicsDropShadowEffect(this);
    //shadow->setBlurRadius(24);
    //shadow->setOffset(0, 4);
    //shadow->setColor(QColor(20, 255, 20, 80));// QColor(0, 0, 0, 160));
    //setGraphicsEffect(shadow);

    connect(ui->okBtn, &QPushButton::clicked, this, &QDialog::accept);

    populate();
}

AboutDialog::~AboutDialog() { delete ui; }

void AboutDialog::setAppVersion(const QString& v) {
    ui->verVal->setText(v);
}

void AboutDialog::populate() {
    QString ver = QCoreApplication::applicationVersion();
    if (ver.isEmpty() && strlen(VER_FILEVERSION_STR)) ver = QString::fromUtf8(VER_FILEVERSION_STR);
    if (ver.isEmpty()) ver = "—";
    ui->verVal->setText(ver);

    ui->buildVal->setText(QStringLiteral("%1 %2").arg(QString::fromLatin1(__DATE__),
                                                      QString::fromLatin1(__TIME__)));
}

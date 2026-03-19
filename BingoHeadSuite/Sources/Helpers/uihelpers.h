#pragma once
#include <QMessageBox>

#define LevelWeightCoeff 3.5f

namespace ThemedMsgBox {

inline QString style() {
    return QStringLiteral(
        "QMessageBox { background-color:#111; color:#00ff00; }"
        "QLabel { color:#00ff00; }"
        "QPushButton { background:#222; color:#00ff00; border:none; border-radius:6px; padding:6px 12px; }"
        "QPushButton:hover { background:#2a2a2a; }"
        "QPushButton:disabled { color:#4a4a4a; }"
    );
}

inline int info(QWidget* parent, const QString& title, const QString& text,
                QMessageBox::StandardButtons btns = QMessageBox::Ok,
                QMessageBox::StandardButton def = QMessageBox::Ok)
{
    QMessageBox box(QMessageBox::Information, title, text, btns, parent);
    box.setStyleSheet(style());
    box.setDefaultButton(def);
    return box.exec();
}

inline int warn(QWidget* parent, const QString& title, const QString& text,
                QMessageBox::StandardButtons btns = QMessageBox::Ok,
                QMessageBox::StandardButton def = QMessageBox::Ok)
{
    QMessageBox box(QMessageBox::Warning, title, text, btns, parent);
    box.setStyleSheet(style());
    box.setDefaultButton(def);
    return box.exec();
}

inline int error(QWidget* parent, const QString& title, const QString& text,
                 QMessageBox::StandardButtons btns = QMessageBox::Ok,
                 QMessageBox::StandardButton def = QMessageBox::Ok)
{
    QMessageBox box(QMessageBox::Critical, title, text, btns, parent);
    box.setStyleSheet(style());
    box.setDefaultButton(def);
    return box.exec();
}

} // namespace ThemedMsgBox

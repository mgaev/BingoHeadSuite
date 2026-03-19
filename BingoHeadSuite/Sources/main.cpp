#include <QApplication>
#include <QSharedMemory>
#include <QMessageBox>
#include "Widgets\mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setWindowIcon(QIcon(":/appicon.ico"));

    QSharedMemory shared("BingoHeadSuiteInstance");
    if (!shared.create(1)) {
      QMessageBox::warning(nullptr, "Already running",
        "BingoHeadSuite is already running.");
      return 0;
    }

    QApplication::setApplicationName("BingoHeadSuite");
    QApplication::setOrganizationName("MG");

    // Set dark theme
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(30, 30, 30));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(20, 20, 20));
    darkPalette.setColor(QPalette::AlternateBase, QColor(30, 30, 30));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(50, 50, 50));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Highlight, QColor(100, 100, 255));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    app.setPalette(darkPalette);

    MainWindow w;
    w.show();

    return app.exec();
}

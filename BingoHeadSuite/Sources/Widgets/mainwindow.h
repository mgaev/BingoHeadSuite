#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include "recordview.h"
#include "playbackview.h"
#include "CalibrationView.h"
#include "settingswindow.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;

private slots:
    void showMenu();
    void switchToRecordMode();
    void switchToPlaybackMode();
    void switchToCalibrateMode();
    void openSettings();
    void switchMode();

private:
    void setupUI();
    void updateModeLabel(const QString &text);
    void updateWindowMask();
    void saveAppModeToSettings(AppMode mode);
    void showAbout();

private:
    QWidget *central;
    QStackedWidget *stack;
    QLabel *modeLabel;
    QPushButton *menuButton;
    QPushButton *minimizeButton;
    QPushButton *closeButton;

    RecordView *recordView;
    CalibrationView *calibrateView;
    PlaybackView *playbackView;
    SettingsWindow *settingsWindow = nullptr;

    bool m_dragging = false;
    QPoint m_dragOffset;
};

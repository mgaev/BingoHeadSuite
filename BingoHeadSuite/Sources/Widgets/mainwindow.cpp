#include "mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMenu>
#include <QApplication>
#include <QLabel>
#include <QPainterPath>
#include <QRegion>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>

#include "Engines/audio_init.h"
#include "AboutDialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    AudioEngine::instance()->initialize();
    ApplySavedAudioSelection();
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    setWindowFlags(Qt::FramelessWindowHint);
    resize(480, 320);
    setStyleSheet("QPushButton { background-color: #111; color: #0ed145; border: 1px solid #0ed145; border-radius: 6px; padding: 4px; }");

    central = new QWidget(this);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    // Верхняя панель
    QHBoxLayout *topBar = new QHBoxLayout();
    menuButton = new QPushButton("≡");
    menuButton->setStyleSheet("background-color: #252525; color: #0ed145; border: none; border-radius: 4px;");
    menuButton->setFixedSize(24, 24);
    connect(menuButton, &QPushButton::clicked, this, &MainWindow::showMenu);

    modeLabel = new QLabel("");
    modeLabel->setStyleSheet("color: #0ed145; font-weight: bold;");
    modeLabel->setAlignment(Qt::AlignCenter);

    minimizeButton = new QPushButton("-");
    minimizeButton->setStyleSheet("background-color: #252525; color: #0ed145; border: none; border-radius: 4px;");
    minimizeButton->setFixedSize(24, 24);
    connect(minimizeButton, &QPushButton::clicked, this, &QWidget::showMinimized);

    closeButton = new QPushButton("X");
    closeButton->setStyleSheet("background-color: #252525; color: #0ed145; border: none; border-radius: 4px;");
    closeButton->setFixedSize(24, 24);
    connect(closeButton, &QPushButton::clicked, qApp, &QApplication::quit);

    topBar->addWidget(menuButton);
    topBar->addStretch();
    topBar->addWidget(modeLabel);
    topBar->addStretch();
    topBar->addWidget(minimizeButton);
    topBar->addWidget(closeButton);

    // Центральный стек
    stack = new QStackedWidget(this);
    recordView = new RecordView(this);
    //
    calibrateView = new CalibrationView(this);
    //
    playbackView = new PlaybackView(this);


    settingsWindow = new SettingsWindow(this);
    settingsWindow->setWindowFlag(Qt::Window, true);

    stack->addWidget(recordView);
    stack->addWidget(calibrateView);
    stack->addWidget(playbackView);
    stack->addWidget(settingsWindow);

    mainLayout->addLayout(topBar);
    mainLayout->addWidget(stack);
    setCentralWidget(central);

    connect(calibrateView, &CalibrationView::showSettings, this, &MainWindow::openSettings);
    connect(recordView, &RecordView::showSettings, this, &MainWindow::openSettings);
    connect(playbackView, &PlaybackView::showSettings, this, &MainWindow::openSettings);
    connect(settingsWindow, &SettingsWindow::switchModeRequest, this, &MainWindow::switchMode);
    
    AppSettings st;
    switch (st.lastMode()) {
    case AppMode::Calibrate:  switchToCalibrateMode(); break;
    case AppMode::Playback:  switchToPlaybackMode(); break;
    case AppMode::Record:
    default:                 switchToRecordMode(); break;
    }
}

void MainWindow::resizeEvent(QResizeEvent *) {
    updateWindowMask();
}

void MainWindow::mousePressEvent(QMouseEvent *e) {
  if (e->button() == Qt::LeftButton) {
    m_dragging = true;
    m_dragOffset = e->globalPos() - frameGeometry().topLeft();
    e->accept();
  }
  else {
    QMainWindow::mousePressEvent(e);
  }
}

void MainWindow::mouseMoveEvent(QMouseEvent *e) {
  if (m_dragging && (e->buttons() & Qt::LeftButton)) {
    move(e->globalPos() - m_dragOffset);
    e->accept();
  }
  else {
    QMainWindow::mouseMoveEvent(e);
  }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *e) {
  m_dragging = false;
  QMainWindow::mouseReleaseEvent(e);
}

void MainWindow::updateWindowMask() {
    QPainterPath path;
    path.addRoundedRect(rect(), 10, 10);
    setMask(QRegion(path.toFillPolygon().toPolygon()));
}

void MainWindow::showMenu() {
  QMenu menu;

  menu.setStyleSheet(R"(
        QMenu {
            background-color: #111111;
            color: #0ed145;
            border: 1px solid #0ed145;
        }
        QMenu::item {
            padding: 4px 24px 4px 24px;
        }
        QMenu::item:selected {
            background-color: #222222;
        }
        QMenu::separator {
            height: 2px;
            background-color: #0ed145;
            border: 1px solid #0ed145;
        }
    )");

  QAction *recordAction = menu.addAction("Record");
  recordAction->setCheckable(true);

  QAction *calibrateAction = menu.addAction("Calibration");
  calibrateAction->setCheckable(true);

  QAction *playbackAction = menu.addAction("Playback");
  playbackAction->setCheckable(true);

  // Ставим галочку на текущем режиме
  switch (AppSettings().lastMode()) {
  case AppMode::Record:
    recordAction->setChecked(true);
    break;
  case AppMode::Calibrate:
    calibrateAction->setChecked(true);
    break;
  case AppMode::Playback:
    playbackAction->setChecked(true);
    break;
  }

  menu.addSeparator();
  QAction *settingsAction = menu.addAction("Settings");

  menu.addSeparator();
  QAction *aboutAction = menu.addAction("About");

  QAction *selected = menu.exec(menuButton->mapToGlobal(QPoint(0, menuButton->height())));
  if (selected == recordAction)
  {
    saveAppModeToSettings(AppMode::Record);
    switchToRecordMode();
  }
  else if (selected == calibrateAction)
  {
    saveAppModeToSettings(AppMode::Calibrate);
    switchToCalibrateMode();
  }
  else if (selected == playbackAction)
  {
    saveAppModeToSettings(AppMode::Playback);
    switchToPlaybackMode();
  }
  else if (selected == settingsAction)
  {
    openSettings();
  }
  else if (selected == aboutAction)
  {
    showAbout();
  }
}

void MainWindow::saveAppModeToSettings(AppMode mode) {
  AppSettings s;
  s.setLastMode(mode);
  s.save();
}

void MainWindow::switchToRecordMode() {
    stack->setCurrentWidget(recordView);
    updateModeLabel("Record");
}

void MainWindow::switchToCalibrateMode() {
    stack->setCurrentWidget(calibrateView);
    updateModeLabel("Calibration");
}

void MainWindow::switchToPlaybackMode() {
    stack->setCurrentWidget(playbackView);
    updateModeLabel("Playback");
}

void MainWindow::updateModeLabel(const QString &text) {
    modeLabel->setText(text);
}

void MainWindow::switchMode() {
  AppSettings st;
  switch (st.lastMode()) {
  case AppMode::Calibrate:  switchToCalibrateMode(); break;
  case AppMode::Playback:  switchToPlaybackMode(); break;
  case AppMode::Record:
  default:                 switchToRecordMode(); break;
  }
}

void MainWindow::openSettings() {
  settingsWindow->reloadSettings();
  stack->setCurrentWidget(settingsWindow);
  updateModeLabel("Settings");
}

void MainWindow::showAbout() {
  AboutDialog dlg(this);
  dlg.exec();
}
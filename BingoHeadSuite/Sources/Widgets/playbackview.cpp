#include "playbackview.h"
#include "ui_PlaybackView.h"
#include "Engines/playerengine.h"
#include "Helpers/uihelpers.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QMouseEvent>
#include <QDir>
#include <QFileInfo>
#include <QGraphicsDropShadowEffect>
#include <QDebug>

PlaybackView::PlaybackView(QWidget* parent)
    : QWidget(parent), ui(new Ui::PlaybackView)
{
    ui->setupUi(this);

    //auto *shadow = new QGraphicsDropShadowEffect(this);
    //shadow->setBlurRadius(24);
    //shadow->setOffset(0, 4);
    //shadow->setColor(QColor(20, 255, 20, 80));// QColor(0, 0, 0, 160));
    //ui->frameRoot->setGraphicsEffect(shadow);

    ui->singleFileRadio->setChecked(true);
    ui->prevButton->setEnabled(false);
    ui->nextButton->setEnabled(false);
    ui->pauseResumeButton->setEnabled(false);
    ui->positionSlider->setRange(0, 1000);
    ui->fileLineEdit->setText("");

    ui->leftChannelBar->setRange(0, 100);
    ui->rightChannelBar->setRange(0, 100);
    ui->leftChannelBar->setValue(0);
    ui->rightChannelBar->setValue(0);

    ui->calibrationLayout->setStretch(0, 0);
    ui->calibrationLayout->setStretch(1, 1);

    engine = new PlayerEngine(this);

    ui->playStopButton->setIcon(QIcon(":/Play.png"));
    ui->pauseResumeButton->setIcon(QIcon(":/Pause.png"));
    ui->prevButton->setIcon(QIcon(":/StepBack.png"));
    ui->nextButton->setIcon(QIcon(":/StepNext.png"));
    ui->settingsButton->setIcon(QIcon(":/Settings.png"));

    connect(ui->playStopButton, &QPushButton::clicked, this, &PlaybackView::onPlayStop);
    connect(ui->pauseResumeButton, &QPushButton::clicked, this, &PlaybackView::onPauseResume);
    connect(ui->prevButton, &QPushButton::clicked, this, &PlaybackView::onPrev);
    connect(ui->nextButton, &QPushButton::clicked, this, &PlaybackView::onNext);
    connect(ui->browseButton, &QPushButton::clicked, this, &PlaybackView::onBrowse);
    connect(ui->settingsButton, &QPushButton::clicked, this, &PlaybackView::onOpenSettings);

    connect(ui->positionSlider, &QSlider::sliderPressed,  this, &PlaybackView::onPositionSliderPressed);
    connect(ui->positionSlider, &QSlider::sliderReleased, this, &PlaybackView::onPositionSliderReleased);
    connect(ui->positionSlider, &QSlider::sliderMoved,    this, &PlaybackView::onPositionSliderMoved);

    connect(ui->timeLabel, &ThreeDLabel::clicked, this, &PlaybackView::onTimeLabelClicked);

    // Engine signals
    connect(engine, &PlayerEngine::tick, this, &PlaybackView::onTick);
    connect(engine, &PlayerEngine::stateChanged, this, &PlaybackView::onStateChanged);
    connect(engine, &PlayerEngine::errorOccurred, this, &PlaybackView::onError);
    connect(engine, &PlayerEngine::updateLevels, this, &PlaybackView::onLevelsUpdate);

    connect(ui->folderRadio, &QRadioButton::toggled, this, &PlaybackView::onPlaybackSourceChanged);
    connect(ui->singleFileRadio, &QRadioButton::toggled, this, &PlaybackView::onPlaybackSourceChanged);

    AppSettings s;
    m_calibrationIndex.setFolder(s.calibrationFolder());
    connect(&m_calibrationIndex, &CalibrationIndex::changed, this, &PlaybackView::refreshCalibrationCombo);
    refreshCalibrationCombo();

    const QString sel = s.playbackCalibrationProfile();
    if (!sel.isEmpty()) {
      int idx = ui->calibrationCombo->findData(sel);
      if (idx >= 0) ui->calibrationCombo->setCurrentIndex(idx);
    }

    connect(ui->calibrationCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
      this, &PlaybackView::onCalibrationChanged);

    const QString path = ui->calibrationCombo->currentData().toString();
    ui->calibrationUseIt->setChecked(!path.isEmpty());
    connect(ui->calibrationUseIt, &QCheckBox::toggled, this, &PlaybackView::onCalibrationUseItChanged);

    loadPlaybackSourceFromSettings();

    ui->displayModeCombo->setCurrentIndex(Display_Time);
    ui->displayStack->setCurrentIndex(Display_Time);

    connect(ui->displayModeCombo,
      QOverload<int>::of(&QComboBox::currentIndexChanged),
      this,
      &PlaybackView::onDisplayModeChanged);
}

PlaybackView::~PlaybackView() {
  if (engine) {
    QObject::disconnect(engine, nullptr, this, nullptr);
    engine->stop();
  }

  delete ui;
}

bool PlaybackView::playFile(const QString & fileName)
{
  if (!engine)
    return false;
  //
  engine->EnableProcessing(ui->calibrationUseIt->isChecked());
  return engine->playFile_(fileName);
}

void PlaybackView::onPlayStop() {
  //
  qDebug() << "[PlaybackView] onPlayStop()";
  //
  if (!engine->isPlaying()) {
        // Build playlist based on mode
        if (ui->folderRadio->isChecked()) {
            rebuildPlaylistIfFolderMode();
            if (m_playlist.isEmpty()) {
                ThemedMsgBox::warn(this, "Play", "No WAV files found in the configured folder.");
                return;
            }
            m_currentIndex = 0;
            ui->fileLineEdit->setText(QFileInfo(m_playlist[m_currentIndex]).fileName());
            if (!playFile(m_playlist[m_currentIndex])) return;
            //
            connect(
              engine->getPortAudioWatchdogPtr(),
              &PortAudioWatchdog::streamError,
              this,
              &PlaybackView::onPortAudioStreamError);
        } else {
            m_playlist.clear();
            QString path = ui->fileLineEdit->text().trimmed();
            if (path.isEmpty()) {
                // ask for a file
                path = QFileDialog::getOpenFileName(this, "Choose WAV file", QString(), "WAV files (*.wav)");
                if (path.isEmpty()) return;
                ui->fileLineEdit->setText(path);
            }
            if (!QFileInfo::exists(path)) {
                ThemedMsgBox::warn(this, "Play", "File does not exist.");
                return;
            }
            if (!playFile(path)) return;
            //
            connect(
              engine->getPortAudioWatchdogPtr(),
              &PortAudioWatchdog::streamError,
              this,
              &PlaybackView::onPortAudioStreamError);
        }
    } else {
        engine->stop();
    }
}

void PlaybackView::onPauseResume() {
    if (!engine->isPlaying()) return;
    if (!engine->isPaused()) engine->pause();
    else engine->resume();
}

void PlaybackView::onPrev() {
    if (m_playlist.isEmpty()) return;
    m_currentIndex = (m_currentIndex - 1 + m_playlist.size()) % m_playlist.size();
    ui->fileLineEdit->setText(QFileInfo(m_playlist[m_currentIndex]).fileName());
    if (playFile(m_playlist[m_currentIndex]))
    {
      connect(
        engine->getPortAudioWatchdogPtr(),
        &PortAudioWatchdog::streamError,
        this,
        &PlaybackView::onPortAudioStreamError);
    }
}

void PlaybackView::onNext() {
    if (m_playlist.isEmpty()) return;
    m_currentIndex = (m_currentIndex + 1) % m_playlist.size();
    //
    qDebug() << "[PlaybackView] onNext(" << m_currentIndex << ") :" << QFileInfo(m_playlist[m_currentIndex]).fileName();
    //
    ui->fileLineEdit->setText(QFileInfo(m_playlist[m_currentIndex]).fileName());
    if (playFile(m_playlist[m_currentIndex]))
    {
      connect(
        engine->getPortAudioWatchdogPtr(),
        &PortAudioWatchdog::streamError,
        this,
        &PlaybackView::onPortAudioStreamError);
    }
    else
    {
      engine->stop();
    }
}

void PlaybackView::onBrowse() {
    if (ui->singleFileRadio->isChecked()) {
        QString path = QFileDialog::getOpenFileName(this, "Choose WAV file", QString(), "WAV files (*.wav)");
        if (!path.isEmpty()) ui->fileLineEdit->setText(path);
    } else {
        ThemedMsgBox::info(this, "Folder mode", "Folder playback uses the Recording folder from Settings.");
    }
}

void PlaybackView::onOpenSettings() {
  emit showSettings();
}

void PlaybackView::onPositionSliderPressed() { m_sliderDragging = true; }
void PlaybackView::onPositionSliderReleased() {
    if (!engine->isPlaying()) { m_sliderDragging = false; return; }
    int v = ui->positionSlider->value();
    engine->seekNorm(qBound(0, v, 1000) / 1000.0);
    m_sliderDragging = false;
}
void PlaybackView::onPositionSliderMoved(int value) {
    if (m_sliderDragging && engine->isPlaying()) {
        // optional live preview
    }
}

void PlaybackView::onTimeLabelClicked() {
    m_showRemaining = !m_showRemaining;
}

void PlaybackView::onTick(qint64 posMs, qint64 totalMs) {
    updateTimeLabel(posMs, totalMs);
    if (!m_sliderDragging && totalMs > 0) {
        int norm = int((posMs * 1000) / totalMs);
        norm = qBound(0, norm, 1000);
        ui->positionSlider->setValue(norm);
    }
}

void PlaybackView::onStateChanged(bool playing, bool paused, bool isEOF, QString currentFile) {
  if (!ui) return;

  if (isEOF)
  {
    if ((m_currentIndex + 1) < m_playlist.size())
    {
      onNext();
      return;
    }
  }

  setTransportState(playing, paused, ui->folderRadio->isChecked());
  if (!currentFile.isEmpty()) {
    ui->fileLineEdit->setText(ui->folderRadio->isChecked()
      ? QFileInfo(currentFile).fileName()
      : currentFile);
  }
}

void PlaybackView::onError(const QString& msg) {
    ThemedMsgBox::error(this, "Playback error", msg);
}

void PlaybackView::onPortAudioStreamError(const QString& msg)
{
  ThemedMsgBox::error(this, "Playback error", msg);
  onPlayStop();
}

bool PlaybackView::eventFilter(QObject *obj, QEvent *ev) {
  if (obj == ui->timeLabel && ev->type() == QEvent::MouseButtonRelease) {
    auto *me = static_cast<QMouseEvent *>(ev);
    if (me->button() == Qt::LeftButton) {
      m_showRemaining = !m_showRemaining;
      return true;
    }
  }
  return QWidget::eventFilter(obj, ev);
}

void PlaybackView::onLevelsUpdate(float left, float right) {
  int l = qBound(0, int(LevelWeightCoeff * left * 100.0f + 0.5f), 100);
  int r = qBound(0, int(LevelWeightCoeff * right * 100.0f + 0.5f), 100);
  ui->leftChannelBar->setValue(l);
  ui->rightChannelBar->setValue(r);
  if ((m_currentDisplayMode != Display_Time) && engine)
  {
    ui->plotWidget->setData(
      engine->getLSamplesPtr(),
      engine->getRSamplesPtr(),
      engine->getSamplesPosition());
  }
}

void PlaybackView::rebuildPlaylistIfFolderMode() {
    m_playlist.clear();
    AppSettings s;
    QString folder = s.recordFolder();
    if (folder.isEmpty() || !QDir(folder).exists()) return;
    QDir d(folder);
    QStringList files = d.entryList(QStringList() << "*.wav" << "*.WAV", QDir::Files, QDir::Name);
    for (const QString& f : files) m_playlist << d.absoluteFilePath(f);
}

void PlaybackView::setTransportState(bool playing, bool paused, bool folderMode) {
  if (playing) {
    ui->playStopButton->setIcon(QIcon(":/Stop.png"));
    ui->playStopButton->setText("Stop");
  }
  else {
    ui->playStopButton->setIcon(QIcon(":/Play.png"));
    ui->playStopButton->setText("Play");
  }
    ui->pauseResumeButton->setEnabled(playing);
    ui->prevButton->setEnabled(playing && folderMode && m_playlist.size()>1);
    ui->nextButton->setEnabled(playing && folderMode && m_playlist.size()>1);

    if (paused)
    {
      ui->pauseResumeButton->setIcon(QIcon(":/Continue.png"));
      ui->pauseResumeButton->setText("Resume");
    }
    else
    {
      ui->pauseResumeButton->setIcon(QIcon(":/Pause.png"));
      ui->pauseResumeButton->setText("Pause");
    }

    if (!playing)
    {
      ui->leftChannelBar->setValue(0);
      ui->rightChannelBar->setValue(0);
    }
}

void PlaybackView::onPlaybackSourceChanged() {
  if (ui->folderRadio->isChecked()) {
    savePlaybackSourceToSettings(PlaybackSource::Folder);
    ui->browseButton->setIcon(QIcon(":/OpenFolder.png"));
    ui->browseButton->setEnabled(false);
  } 
  else if (ui->singleFileRadio->isChecked()) {
    savePlaybackSourceToSettings(PlaybackSource::SingleFile);
    ui->browseButton->setIcon(QIcon(":/OpenFile.png"));
    ui->browseButton->setEnabled(true);
  }
}

void PlaybackView::onCalibrationChanged(int)
{
  AppSettings s;
  const QString path = ui->calibrationCombo->currentData().toString();
  ui->calibrationUseIt->setChecked(!path.isEmpty());
  s.setPlaybackCalibrationProfile(path);
  s.save();

  // Applay setting
}

void PlaybackView::onCalibrationUseItChanged()
{
  engine->EnableProcessing(ui->calibrationUseIt->isChecked());
}

void PlaybackView::onDisplayModeChanged(int index)
{
  if (index < 0 || index > Display_Stage)
    index = Display_Time;

  m_currentDisplayMode = DisplayMode(index);
  ui->displayStack->setCurrentIndex(index == Display_Time ? 0 : 1);
  ui->plotWidget->setMode(m_currentDisplayMode);
}

void PlaybackView::loadPlaybackSourceFromSettings() {
  AppSettings s;
  if (s.playbackSource() == PlaybackSource::Folder) {
    ui->folderRadio->setChecked(true);
    ui->browseButton->setIcon(QIcon(":/OpenFolder.png"));
    ui->browseButton->setEnabled(false);
  }
  else {
    ui->singleFileRadio->setChecked(true);
    ui->browseButton->setIcon(QIcon(":/OpenFile.png"));
    ui->browseButton->setEnabled(true);
  }
}

void PlaybackView::savePlaybackSourceToSettings(PlaybackSource source) {
  AppSettings s;
  s.setPlaybackSource(source);
  s.save();
}

void PlaybackView::refreshCalibrationCombo()
{
  const auto block = QSignalBlocker(ui->calibrationCombo);
  QString keepData = ui->calibrationCombo->currentData().toString();

  ui->calibrationCombo->clear();
  ui->calibrationCombo->addItem("(none)", "");

  for (const auto &s : m_calibrationIndex.items()) {
    const QString txt = QString("[%1] %2  (%3, %4 Hz)")
      .arg(s.timestamp, s.name, s.dutMode, QString::number(s.sampleRate));
    ui->calibrationCombo->addItem(txt, s.path);
  }
  int idx = ui->calibrationCombo->findData(keepData);
  ui->calibrationCombo->setCurrentIndex(idx >= 0 ? idx : 0);
}

void PlaybackView::updateTimeLabel(qint64 posMs, qint64 totalMs) {
    auto fmt = [](qint64 ms)->QString{
        if (ms < 0) ms = 0;
        qint64 t = ms/1000, h=t/3600, m=(t%3600)/60, s=t%60;
        if (h>0) return QString("%1:%2:%3").arg(h,2,10,QChar('0')).arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
        return QString("%1:%2").arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
    };
    if (!m_showRemaining) {
        ui->timeLabel->setText(fmt(posMs));
    } else {
        qint64 remain = (totalMs>0) ? (totalMs - posMs) : 0;
        ui->timeLabel->setText(QString("-%1").arg(fmt(remain)));
    }
}


#include "recordview.h"
#include "ui_RecordView.h"
#include "Engines/audiorecorder.h"
#include "Helpers/uihelpers.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTime>
#include <QDir>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QGraphicsDropShadowEffect>

RecordView::RecordView(QWidget *parent) :
  QWidget(parent),
  ui(new Ui::RecordView),
  recorder(new AudioRecorder(this))
{
  ui->setupUi(this);

  //auto *shadow = new QGraphicsDropShadowEffect(this);
  //shadow->setBlurRadius(24);
  //shadow->setOffset(0, 4);
  //shadow->setColor(QColor(20, 255, 20, 80));// QColor(0, 0, 0, 160));
  //ui->frameRoot->setGraphicsEffect(shadow);

  ui->leftChannelBar->setRange(0, 100);
  ui->rightChannelBar->setRange(0, 100);
  ui->leftChannelBar->setValue(0);
  ui->rightChannelBar->setValue(0);

  ui->settingsButton->setIcon(QIcon(":/Settings.png"));

  connect(ui->recordButton, &QPushButton::clicked, this, &RecordView::handleRecordButton);
  connect(ui->settingsButton, &QPushButton::clicked, this, &RecordView::handleSettingsButton);
  connect(recorder, &AudioRecorder::updateLevels, this, &RecordView::onLevelsUpdate);
  connect(recorder, &AudioRecorder::updateDuration, this, &RecordView::onDurationUpdate);
  connect(recorder, &AudioRecorder::recordingFinished, this, &RecordView::onRecordingFinished);

  connect(recorder, &AudioRecorder::errorOccurred, this, [this](const QString &msg) {
    ThemedMsgBox::warn(this, "Record error", msg);
    ui->recordButton->setText("Record");
    ui->recordButton->setIcon(QIcon(":/Record.png"));
    });

  connect(ui->autoNamingRadio, &QRadioButton::toggled, this, &RecordView::onAutoManualChanged);
  connect(ui->manualNamingRadio, &QRadioButton::toggled, this, &RecordView::onAutoManualChanged);

  AppSettings s;
  m_calibrationIndex.setFolder(s.calibrationFolder());
  connect(&m_calibrationIndex, &CalibrationIndex::changed, this, &RecordView::refreshCalibrationCombo);
  refreshCalibrationCombo();

  const QString sel = s.recorderCalibrationProfile();
  if (!sel.isEmpty()) {
    int idx = ui->calibrationComboBox->findData(sel);
    if (idx >= 0) ui->calibrationComboBox->setCurrentIndex(idx);
  }

  connect(ui->calibrationComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
    this, &RecordView::onCalibrationChanged);

  loadNamingModeFromSettings();
  ui->recordButton->setText("Record");
  ui->recordButton->setIcon(QIcon(":/Record.png"));
  ui->durationLabel->setText("00:00");
  ui->labelLeft->setText("L");
  ui->labelRight->setText("R");
}

RecordView::~RecordView() {
  if (recorder && recorder->isRecording()) {
    recorder->stopRecording();
  }
  delete ui;
}

void RecordView::handleRecordButton() {
  if (!recorder->isRecording()) {
    QString filename;

    if (ui->manualNamingRadio->isChecked()) {
      saveNamingModeToSettings(NamingMode::Manual);
      filename = QFileDialog::getSaveFileName(this, "Save WAV File", "", "WAV files (*.wav)");
      if (filename.isEmpty()) return;

      QFileInfo fi(filename);
      if (!fi.dir().exists()) {
        ThemedMsgBox::warn(this, "Record", "Destination folder does not exist.");
        return;
      }
    }
    else {
      saveNamingModeToSettings(NamingMode::Auto);
      AppSettings s;
      QString folder = s.recordFolder();
      if (folder.isEmpty() || !QDir(folder).exists()) {
        ThemedMsgBox::warn(this, "Record", "Destination folder is not set or does not exist.");
        return;
      }

      QDir outputDir(folder);
      QString mask = s.filenameMask();
      if (mask.isEmpty()) mask = "rec_{yyyyMMdd}_{HHmmss}_{nnn}.wav";

      const QString tsDate = QDate::currentDate().toString("yyyyMMdd");
      const QString tsTime = QTime::currentTime().toString("HHmmss");

      QString base = mask;
      base.replace("{yyyyMMdd}", tsDate);
      base.replace("{HHmmss}", tsTime);

      int n = 1;
      QString candidate;
      do {
        const QString num = QString("%1").arg(n, 3, 10, QChar('0'));
        candidate = base;
        candidate.replace("{nnn}", num);
        n++;
      } while (outputDir.exists(candidate));
      filename = outputDir.filePath(candidate);
    }

    if (!recorder->startRecording_(filename)) {
      ThemedMsgBox::warn(this, "Record", "Failed to start recording.");
      ui->recordButton->setText("Record");
      ui->recordButton->setIcon(QIcon(":/Record.png"));
      return;
    }
    //
    connect(
      recorder->getPortAudioWatchdogPtr(),
      &PortAudioWatchdog::streamError,
      this,
      &RecordView::onPortAudioStreamError);
    //
    ui->recordButton->setText("Stop");
    ui->recordButton->setIcon(QIcon(":/Stop.png"));
  }
  else {
    recorder->stopRecording();
  }
}

void RecordView::handleSettingsButton() {
  emit showSettings();
}

void RecordView::onLevelsUpdate(float left, float right) {
  int l = qBound(0, int(LevelWeightCoeff * left * 100.0f + 0.5f), 100);
  int r = qBound(0, int(LevelWeightCoeff * right * 100.0f + 0.5f), 100);
  ui->leftChannelBar->setValue(l);
  ui->rightChannelBar->setValue(r);

  ui->labelLeft->setText(QStringLiteral("L  %1%").arg(l));
  ui->labelRight->setText(QStringLiteral("R  %1%").arg(r));
}

void RecordView::onDurationUpdate(qint64 ms) {
  ui->durationLabel->setText(formatDuration(ms));
}

void RecordView::onRecordingFinished() {
  ui->recordButton->setText("Record");
  ui->recordButton->setIcon(QIcon(":/Record.png"));
}

void RecordView::onPortAudioStreamError(const QString& msg)
{
  ThemedMsgBox::error(this, "Calibration error", msg);
  if (recorder->isRecording()) {
    recorder->stopRecording();
  }
}

void RecordView::onAutoManualChanged() {
  if (ui->autoNamingRadio->isChecked())
    saveNamingModeToSettings(NamingMode::Auto);
  else if (ui->manualNamingRadio->isChecked())
    saveNamingModeToSettings(NamingMode::Manual);
}

void RecordView::onCalibrationChanged(int)
{
  AppSettings s;
  const QString path = ui->calibrationComboBox->currentData().toString();
  s.setRecorderCalibrationProfile(path);
  s.save();

  // Applay setting
}

void RecordView::loadNamingModeFromSettings() {
  AppSettings s;
  if (s.recordNamingMode() == NamingMode::Manual) {
    ui->manualNamingRadio->setChecked(true);
  }
  else {
    ui->autoNamingRadio->setChecked(true);
  }
}

void RecordView::saveNamingModeToSettings(NamingMode mode) {
  AppSettings s;
  s.setRecordNamingMode(mode);
  s.save();
}

QString RecordView::formatDuration(qint64 ms) {
  if (ms < 0) ms = 0;
  qint64 totalSec = ms / 1000;
  qint64 min = totalSec / 60;
  qint64 sec = totalSec % 60;
  return QString("%1:%2").arg(min, 2, 10, QChar('0'))
    .arg(sec, 2, 10, QChar('0'));
}

void RecordView::refreshCalibrationCombo()
{
  const auto block = QSignalBlocker(ui->calibrationComboBox);
  int keep = ui->calibrationComboBox->currentIndex();
  QString keepData = ui->calibrationComboBox->currentData().toString();

  ui->calibrationComboBox->clear();
  ui->calibrationComboBox->addItem("(none)", "");

  for (const auto &s : m_calibrationIndex.items()) {
    const QString txt = QString("[%1] %2  (%3, %4 Hz)")
      .arg(s.timestamp, s.name, s.dutMode, QString::number(s.sampleRate));
    ui->calibrationComboBox->addItem(txt, s.path);
  }

  int idx = ui->calibrationComboBox->findData(keepData);
  if (idx >= 0) ui->calibrationComboBox->setCurrentIndex(idx);
  else ui->calibrationComboBox->setCurrentIndex(0);
}

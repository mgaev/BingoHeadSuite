#include "CalibrationView.h"
#include "ui_CalibrationView.h"
#include "Helpers/CalibrationSession.h"
#include "Helpers/uihelpers.h"
#include "CalibrationBrowserView.h"
#include "Helpers/appsettings.h"

#include <QFileDialog>
#include <QDateTime>
#include <QFileInfo>
#include <QGraphicsDropShadowEffect>

CalibrationView::CalibrationView(QWidget* parent)
    : QWidget(parent), ui(new Ui::CalibrationView), session(new CalibrationSession(this))
{
    ui->setupUi(this);

    //auto *shadow = new QGraphicsDropShadowEffect(this);
    //shadow->setBlurRadius(24);
    //shadow->setOffset(0, 4);
    //shadow->setColor(QColor(20, 255, 20, 80));// QColor(0, 0, 0, 160));
    //ui->frameRoot->setGraphicsEffect(shadow);

    applyInitialUi();

    ui->startButton->setIcon(QIcon(":/Record.png"));
    ui->computeButton->setIcon(QIcon(":/Compute.png"));
    ui->saveButton->setIcon(QIcon(":/SaveProfile.png"));
    ui->analyzeButton->setIcon(QIcon(":/Analyze.png"));
    ui->browseButton->setIcon(QIcon(":/OpenFile.png"));
    ui->settingsButton->setIcon(QIcon(":/Settings.png"));

    connect(ui->startButton, &QPushButton::clicked, this, &CalibrationView::onStart);
    connect(ui->computeButton,&QPushButton::clicked, this, &CalibrationView::onCompute);
    connect(ui->saveButton,  &QPushButton::clicked, this, &CalibrationView::onSave);
    connect(ui->analyzeButton,&QPushButton::clicked, this, &CalibrationView::onAnalyze);
    connect(ui->browseButton, &QPushButton::clicked, this, &CalibrationView::onBrowse);
    connect(ui->settingsButton, &QPushButton::clicked, this, &CalibrationView::onOpenSettings);

    connect(ui->refLeftRadio,  &QRadioButton::toggled, this, &CalibrationView::onRefChanged);
    connect(ui->refRightRadio, &QRadioButton::toggled, this, &CalibrationView::onRefChanged);
    connect(ui->dutSameRadio,  &QRadioButton::toggled, this, &CalibrationView::onDutModeChanged);
    connect(ui->dutDifferentRadio, &QRadioButton::toggled, this, &CalibrationView::onDutModeChanged);

    connect(ui->srcExternalRadio, &QRadioButton::toggled, this, &CalibrationView::onSourceChanged);
    connect(ui->srcFileRadio,     &QRadioButton::toggled, this, &CalibrationView::onSourceChanged);
    connect(ui->srcSineRadio,     &QRadioButton::toggled, this, &CalibrationView::onSourceChanged);
    connect(ui->srcWhiteRadio,    &QRadioButton::toggled, this, &CalibrationView::onSourceChanged);
    connect(ui->srcPinkRadio,     &QRadioButton::toggled, this, &CalibrationView::onSourceChanged);

    connect(session, &CalibrationSession::updateLevels, this, &CalibrationView::onLevels);
    connect(session, &CalibrationSession::updateTime,   this, &CalibrationView::onTime);
    connect(session, &CalibrationSession::stateChanged, this, &CalibrationView::onStateChanged);
    connect(session, &CalibrationSession::errorOccurred,this, &CalibrationView::onError);

    connect(ui->f0Spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &CalibrationView::onCalibrationSineF0Changed);
    connect(ui->sweepCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CalibrationView::onCalibrationSineSweepChanged);
    connect(ui->ampSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &CalibrationView::onCalibrationAmpDbChanged);
    connect(ui->durSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &CalibrationView::onCalibrationDurationSecChanged);

    AppSettings s;
    m_calibrationIndex.setFolder(s.calibrationFolder());

    updateUiState();
}

CalibrationView::~CalibrationView() {
    if (session) session->stop();
    delete ui;
}

void CalibrationView::applyInitialUi() {
  ui->leftChannelBar->setRange(0, 100);
  ui->rightChannelBar->setRange(0, 100);
  ui->leftChannelBar->setValue(0);
  ui->rightChannelBar->setValue(0);
  ui->timeLabel->setText("00:00");

  AppSettings s;

  ref = s.calibrationRefChannel();
  if (ref == RefChannel::Left) ui->refLeftRadio->setChecked(true);
  else                         ui->refRightRadio->setChecked(true);

  dutMode = s.calibrationDutMode();
  if (dutMode == DutMode::Same) ui->dutSameRadio->setChecked(true);
  else                          ui->dutDifferentRadio->setChecked(true);

  source = s.calibrationSource();
  switch (source) {
  case CalibrationSource::External: ui->srcExternalRadio->setChecked(true); break;
  case CalibrationSource::File:     ui->srcFileRadio->setChecked(true);     break;
  case CalibrationSource::Sine:     ui->srcSineRadio->setChecked(true);     break;
  case CalibrationSource::White:    ui->srcWhiteRadio->setChecked(true);    break;
  case CalibrationSource::Pink:     ui->srcPinkRadio->setChecked(true);     break;
  }

  ui->fileLineEdit->setText(s.calibrationStimulusFile());
  ui->f0Spin->setValue(s.calibrationSineF0());
  ui->sweepCombo->setCurrentIndex((int)s.calibrationSineSweep());
  ui->ampSpin->setValue(s.calibrationAmpDb());
  ui->durSpin->setValue(s.calibrationDurationSec());

  updateUiState();
}

void CalibrationView::updateUiState() {
    bool isDifferent = ui->dutDifferentRadio->isChecked();

    ui->computeButton->setEnabled(session->canCompute());
    ui->saveButton->setEnabled(session->canSave());
    ui->analyzeButton->setEnabled(m_calibrationIndex.items().size() > 0);
}

void CalibrationView::onStart() {
  if (session->isRecording()) {
    session->stop();
    ui->startButton->setIcon(QIcon(":/Record.png"));
    ui->startButton->setText("Start");
  }
  else
  {
    ref = ui->refLeftRadio->isChecked() ? RefChannel::Left : RefChannel::Right;
    dutMode = ui->dutDifferentRadio->isChecked() ? DutMode::Different : DutMode::Same;

    if (!session->start_(ref, dutMode)) {
      return;
    }
    ui->startButton->setIcon(QIcon(":/Cancel.png"));
    ui->startButton->setText("Cancel");
    //
    if (session->getPortAudioWatchdogPtr())
    connect(
      session->getPortAudioWatchdogPtr(),
      &PortAudioWatchdog::streamError,
      this,
      &CalibrationView::onPortAudioStreamError);
  }
}

void CalibrationView::onCompute() {
    if (!session->compute()) return;
    ui->saveButton->setEnabled(true);
}

void CalibrationView::onSave() {
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) {
        name = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
        ui->nameEdit->setText(name);
    }
    if (!session->saveProfile(name,
                              ui->locationEdit->text(),
                              ui->conditionsEdit->text(),
                              ui->descEdit->toPlainText())) {
        return;
    }
    ThemedMsgBox::info(this, "Calibration", "Profile saved.");
    ui->analyzeButton->setEnabled(m_calibrationIndex.items().size() > 0);
}

void CalibrationView::onAnalyze() {
  if (m_calibBrowser && m_calibBrowser->isVisible()) {
    m_calibBrowser->raise();
    m_calibBrowser->activateWindow();
    return;
  }

  m_calibBrowser = new CalibrationBrowserView(nullptr);
  m_calibBrowser->setWindowFlag(Qt::Window, true);
  connect(m_calibBrowser, &QObject::destroyed, this, [this]() {
    m_calibBrowser = nullptr;
    });

  m_calibBrowser->resize(1000, 700);
  m_calibBrowser->show();
}

void CalibrationView::onBrowse() {
    QString path = QFileDialog::getOpenFileName(this, "Choose WAV stimulus", QString(), "WAV files (*.wav)");
    if (!path.isEmpty()) ui->fileLineEdit->setText(path);
}

void CalibrationView::onOpenSettings() {
  emit showSettings();
}

void CalibrationView::onLevels(float l, float r) {
    int L = qBound(0, int(LevelWeightCoeff * l * 100.0f + 0.5f), 100);
    int R = qBound(0, int(LevelWeightCoeff * r * 100.0f + 0.5f), 100);
    ui->leftChannelBar->setValue(L);
    ui->rightChannelBar->setValue(R);
    ui->leftLabel->setText(QStringLiteral("L  %1%").arg(L));
    ui->rightLabel->setText(QStringLiteral("R  %1%").arg(R));
}

void CalibrationView::onTime(qint64 ms) { ui->timeLabel->setText(formatTime(ms)); }
void CalibrationView::onError(const QString& msg) 
{ 
  ThemedMsgBox::error(this, "Calibration error", msg); 
}

void CalibrationView::onPortAudioStreamError(const QString& msg)
{
  ThemedMsgBox::error(this, "Calibration error", msg);
  if (session->isRecording()) {
    session->stop();
    ui->startButton->setText("Start");
  }
}

void CalibrationView::onStateChanged(bool recording) {
    ui->computeButton->setEnabled(session->canCompute());
    ui->saveButton->setEnabled(session->canSave());
    if (!recording) {
      ui->startButton->setText("Start");
    }
}

void CalibrationView::onRefChanged() 
{ 
  ref = ui->refLeftRadio->isChecked() ? RefChannel::Left : RefChannel::Right; 

  AppSettings st;
  st.setCalibrationRefChannel(ref);
  st.save();

  session->setRefChannel(ref); 
}

void CalibrationView::onDutModeChanged() 
{ 
  dutMode = ui->dutDifferentRadio->isChecked() ? DutMode::Different : DutMode::Same; 

  AppSettings st;
  st.setCalibrationDutMode(dutMode);
  st.save();

  session->setDutMode(dutMode); 
  updateUiState(); 
}

void CalibrationView::onSourceChanged() 
{
    if (ui->srcFileRadio->isChecked()) source = CalibrationSource::File;
    else if (ui->srcSineRadio->isChecked()) source = CalibrationSource::Sine;
    else if (ui->srcWhiteRadio->isChecked()) source = CalibrationSource::White;
    else if (ui->srcPinkRadio->isChecked()) source = CalibrationSource::Pink;
    else source = CalibrationSource::External;

    AppSettings st;
    st.setCalibrationSource(source);
    st.save();
}

void CalibrationView::onCalibrationSineF0Changed(double v)
{
  AppSettings st;
  st.setCalibrationSineF0(v);
  st.save();
}

void CalibrationView::onCalibrationSineSweepChanged(int v)
{
  AppSettings st;
  st.setCalibrationSineSweep((SweepMode)v);
  st.save();
}

void CalibrationView::onCalibrationAmpDbChanged(double v)
{
  AppSettings st;
  st.setCalibrationAmpDb(v);
  st.save();
}

void CalibrationView::onCalibrationDurationSecChanged(double v)
{
  AppSettings st;
  st.setCalibrationDurationSec(v);
  st.save();
}

QString CalibrationView::formatTime(qint64 ms) const {
    if (ms < 0) ms = 0;
    qint64 t = ms/1000, m=(t%3600)/60, s=t%60, h=t/3600;
    if (h>0) return QString("%1:%2:%3").arg(h,2,10,QChar('0')).arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
    return QString("%1:%2").arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
}


#include "settingswindow.h"
#include "ui_SettingsWindow.h"
#include "Helpers/uihelpers.h"
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include <QApplication>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>

SettingsWindow::SettingsWindow(QWidget* parent)
    : QWidget(parent), ui(new Ui::SettingsWindow) {
    ui->setupUi(this);

    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setAttribute(Qt::WA_StyledBackground, true);
    setAttribute(Qt::WA_TranslucentBackground);

    //auto *shadow = new QGraphicsDropShadowEffect(this);
    //shadow->setBlurRadius(24);
    //shadow->setOffset(0, 4);
    //shadow->setColor(QColor(20, 255, 20, 80));// QColor(0, 0, 0, 160));
    //ui->frameRoot->setGraphicsEffect(shadow);

    ui->fftSizeCombo->clear();
    ui->fftSizeCombo->addItem("512", 512);
    ui->fftSizeCombo->addItem("1024", 512);
    ui->fftSizeCombo->addItem("2048", 512);
    ui->fftSizeCombo->addItem("4096", 512);
    ui->fftSizeCombo->addItem("8192", 512);

    ui->silenceLevel->setDecimals(8);

    ui->applyBtn->setIcon(QIcon(":/Applay.png"));
    ui->okBtn->setIcon(QIcon(":/OK.png"));
    ui->cancelBtn->setIcon(QIcon(":/Cancel.png"));

    ui->refreshApis->setIcon(QIcon(":/Refresh.png"));
    ui->refreshInput->setIcon(QIcon(":/Refresh.png"));
    ui->refreshOutput->setIcon(QIcon(":/Refresh.png"));

    ui->browseFolder->setIcon(QIcon(":/OpenFolder.png"));
    ui->browseCalibrationFolder->setIcon(QIcon(":/OpenFolder.png"));

    connect(ui->applyBtn, &QPushButton::clicked, this, &SettingsWindow::onApply);
    connect(ui->okBtn,    &QPushButton::clicked, this, &SettingsWindow::onOk);
    connect(ui->cancelBtn,&QPushButton::clicked, this, &SettingsWindow::onCancel);

    connect(ui->refreshApis,   &QPushButton::clicked, this, &SettingsWindow::refreshApis);
    connect(ui->refreshInput,  &QPushButton::clicked, this, &SettingsWindow::refreshInputDevices);
    connect(ui->refreshOutput, &QPushButton::clicked, this, &SettingsWindow::refreshOutputDevices);

    connect(ui->apiCombo,   QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsWindow::onApiChanged);
    connect(ui->inputCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsWindow::onInputChanged);
    connect(ui->outputCombo,QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsWindow::onOutputChanged);

    connect(ui->browseFolder,      &QPushButton::clicked, this, &SettingsWindow::browseRecordFolder);
    connect(ui->browseCalibrationFolder, &QPushButton::clicked, this, &SettingsWindow::browseCalibrationFolder);

    AudioEngine::instance()->initialize();
    reloadSettings();
}

SettingsWindow::~SettingsWindow() { delete ui; }

void SettingsWindow::reloadSettings() {
  m_settings.load();
  //
  fillApis();
  loadFromSettings();
  fillDevices();
  updateDeviceInfo();
}

void SettingsWindow::fillApis() {
    m_apis = AudioEngine::instance()->enumerateHostApis();
    ui->apiCombo->clear();
    for (const auto& a : m_apis) {
        ui->apiCombo->addItem(a.name, a.index);
    }
}

void SettingsWindow::fillDevices() {
    int apiId = ui->apiCombo->count() > 0 ? ui->apiCombo->currentData().toInt() : -1;
    m_devices = AudioEngine::instance()->enumerateDevices(apiId);

    ui->inputCombo->clear();
    ui->outputCombo->clear();
    for (const auto& d : m_devices) {
        if (d.isInput)  ui->inputCombo->addItem(d.name, d.index);
        if (d.isOutput) ui->outputCombo->addItem(d.name, d.index);
    }

    int inId  = m_settings.inputDeviceId();
    int outId = m_settings.outputDeviceId();

    auto belongsToApi = [apiId](int devId)->bool {
        if (devId < 0) return false;
        const PaDeviceInfo* di = Pa_GetDeviceInfo(devId);
        return di && di->hostApi == apiId;
    };

    if (!belongsToApi(inId))  inId  = AudioEngine::instance()->defaultInputDeviceForApi(apiId);
    if (!belongsToApi(outId)) outId = AudioEngine::instance()->defaultOutputDeviceForApi(apiId);

    int inIdx = deviceIndexToCombo(inId, true);
    if (inIdx < 0 && ui->inputCombo->count() > 0) inIdx = 0;
    ui->inputCombo->setCurrentIndex(inIdx);

    int outIdx = deviceIndexToCombo(outId, false);
    if (outIdx < 0 && ui->outputCombo->count() > 0) outIdx = 0;
    ui->outputCombo->setCurrentIndex(outIdx);
}

int SettingsWindow::deviceIndexToCombo(int deviceId, bool input) {
    QComboBox* cb = input ? ui->inputCombo : ui->outputCombo;
    for (int i = 0; i < cb->count(); ++i) {
        if (cb->itemData(i).toInt() == deviceId) return i;
    }
    return -1;
}

int SettingsWindow::comboToDeviceId(QComboBox* combo) const {
    int i = combo->currentIndex();
    return i >= 0 ? combo->itemData(i).toInt() : -1;
}

void SettingsWindow::loadFromSettings() {
    int apiId = m_settings.hostApiId();
    if (apiId < 0 && ui->apiCombo->count() > 0) {
        apiId = ui->apiCombo->itemData(0).toInt();
    }

    int apiIdx = -1;
    for (int i = 0; i < ui->apiCombo->count(); ++i) {
        if (ui->apiCombo->itemData(i).toInt() == apiId) { apiIdx = i; break; }
    }
    if (apiIdx < 0 && ui->apiCombo->count() > 0) apiIdx = 0;
    ui->apiCombo->setCurrentIndex(apiIdx);

    ui->folderEdit->setText(m_settings.recordFolder());
    ui->maskEdit->setText(m_settings.filenameMask());
    ui->maxMinutes->setValue(m_settings.maxFileMinutes());
    ui->calibrationFolderEdit->setText(m_settings.calibrationFolder());

    int fftSize = m_settings.calibrationFFTSize();
    if (fftSize == 512) ui->fftSizeCombo->setCurrentIndex(0);
    else if (fftSize == 1024) ui->fftSizeCombo->setCurrentIndex(1);
    else if (fftSize == 2048) ui->fftSizeCombo->setCurrentIndex(2);
    else if (fftSize == 4096) ui->fftSizeCombo->setCurrentIndex(3);
    else if (fftSize == 8192) ui->fftSizeCombo->setCurrentIndex(4);
    else ui->fftSizeCombo->setCurrentIndex(1);

    ui->smoothingDepth->setValue(m_settings.calibrationSmoothingDepth());
    ui->lowerProcessingFrequency->setValue(m_settings.calibrationLowerProcessingFrequency());
    ui->silenceLevel->setValue(m_settings.calibrationSilenceLevel());

    ui->ceilingDb->setValue(m_settings.stereoLimiterCeilingDb());
    ui->kneeDb->setValue(m_settings.stereoLimiterKneeDb());
    ui->lookaheadMs->setValue(m_settings.stereoLimiterLookaheadMs());
    ui->attackMs->setValue(m_settings.stereoLimiterAttackMs());
    ui->releaseMs->setValue(m_settings.stereoLimiterReleaseMs());
}

void SettingsWindow::saveToSettings() {
    int apiId = ui->apiCombo->count() > 0 ? ui->apiCombo->currentData().toInt() : -1;
    m_settings.setHostApiId(apiId);
    m_settings.setInputDeviceId(comboToDeviceId(ui->inputCombo));
    m_settings.setOutputDeviceId(comboToDeviceId(ui->outputCombo));
    m_settings.setRecordFolder(ui->folderEdit->text());
    m_settings.setFilenameMask(ui->maskEdit->text());
    m_settings.setMaxFileMinutes(ui->maxMinutes->value());
    m_settings.setCalibrationFolder(ui->calibrationFolderEdit->text());

    if (ui->fftSizeCombo->currentIndex() == 0) m_settings.setCalibrationFFTSize(512) ;
    else if (ui->fftSizeCombo->currentIndex() == 1) m_settings.setCalibrationFFTSize(1024);
    else if (ui->fftSizeCombo->currentIndex() == 2) m_settings.setCalibrationFFTSize(2048);
    else if (ui->fftSizeCombo->currentIndex() == 3) m_settings.setCalibrationFFTSize(4096);
    else if (ui->fftSizeCombo->currentIndex() == 4) m_settings.setCalibrationFFTSize(8192);

    m_settings.setCalibrationSmoothingDepth(ui->smoothingDepth->value());
    m_settings.setCalibrationLowerProcessingFrequency(ui->lowerProcessingFrequency->value());
    m_settings.setCalibrationSilenceLevel(ui->silenceLevel->value());

    m_settings.setStereoLimiterCeilingDb(ui->ceilingDb->value());
    m_settings.setStereoLimiterKneeDb(ui->kneeDb->value());
    m_settings.setStereoLimiterLookaheadMs(ui->lookaheadMs->value());
    m_settings.setStereoLimiterAttackMs(ui->attackMs->value());
    m_settings.setStereoLimiterReleaseMs(ui->releaseMs->value());

    m_settings.save();

    AudioEngine::instance()->setSelectedInput(m_settings.inputDeviceId());
    AudioEngine::instance()->setSelectedOutput(m_settings.outputDeviceId());
}
/*
void SettingsWindow::mousePressEvent(QMouseEvent *e) {
  if (e->button() == Qt::LeftButton) {
    m_dragging = true;
    m_dragOffset = e->globalPos() - frameGeometry().topLeft();
    e->accept();
  }
  else {
    QWidget::mousePressEvent(e);
  }
}

void SettingsWindow::mouseMoveEvent(QMouseEvent *e) {
  if (m_dragging && (e->buttons() & Qt::LeftButton)) {
    move(e->globalPos() - m_dragOffset);
    e->accept();
  }
  else {
    QWidget::mouseMoveEvent(e);
  }
}

void SettingsWindow::mouseReleaseEvent(QMouseEvent *e) {
  m_dragging = false;
  QWidget::mouseReleaseEvent(e);
}
*/
void SettingsWindow::onApply() {
    if (!QDir(ui->folderEdit->text()).exists()) {
      ThemedMsgBox::warn(this, "Settings", "Destination folder does not exist.");
        return;
    }
    if (!QDir(ui->calibrationFolderEdit->text()).exists()) {
      ThemedMsgBox::warn(this, "Settings", "Calibration folder does not exist.");
        return;
    }
    if (ui->maskEdit->text().trimmed().isEmpty()) {
      ThemedMsgBox::warn(this, "Settings", "Filename mask cannot be empty.");
        return;
    }
    saveToSettings();
    emit settingsApplied();
}

void SettingsWindow::onOk() 
{ 
  onApply(); 
  close(); 
  emit switchModeRequest();
}

void SettingsWindow::onCancel() 
{ 
  loadFromSettings(); 
  close(); 
  emit switchModeRequest();
}

void SettingsWindow::refreshApis() {
    fillApis();
    int savedApi = m_settings.hostApiId();
    int idx = -1;
    for (int i = 0; i < ui->apiCombo->count(); ++i) {
        if (ui->apiCombo->itemData(i).toInt() == savedApi) { idx = i; break; }
    }
    if (idx >= 0) ui->apiCombo->setCurrentIndex(idx);
    fillDevices();
    updateDeviceInfo();
}

void SettingsWindow::refreshInputDevices() {
    fillDevices();
    updateDeviceInfo();
}

void SettingsWindow::refreshOutputDevices() {
    fillDevices();
    updateDeviceInfo();
}

void SettingsWindow::onApiChanged(int) {
    fillDevices();
    updateDeviceInfo();
}

void SettingsWindow::onInputChanged(int) { updateDeviceInfo(); }
void SettingsWindow::onOutputChanged(int) { updateDeviceInfo(); }

void SettingsWindow::browseRecordFolder() {
    QString path = QFileDialog::getExistingDirectory(this, "Choose destination folder", m_settings.recordFolder());
    if (!path.isEmpty()) ui->folderEdit->setText(path);
}

void SettingsWindow::browseCalibrationFolder() {
    QString path = QFileDialog::getExistingDirectory(this, "Choose calibration folder", m_settings.calibrationFolder());
    if (!path.isEmpty()) ui->calibrationFolderEdit->setText(path);
}

void SettingsWindow::updateDeviceInfo() {
    int inId  = comboToDeviceId(ui->inputCombo);
    int outId = comboToDeviceId(ui->outputCombo);

    const PaDeviceInfo* in = inId  >= 0 ? Pa_GetDeviceInfo(inId)  : nullptr;
    const PaDeviceInfo* out= outId >= 0 ? Pa_GetDeviceInfo(outId) : nullptr;

    QString info;
    if (in) info += QString("Input: %1ch @ %2Hz, in-latency ~%3 ms  ")
                    .arg(in->maxInputChannels)
                    .arg((int)in->defaultSampleRate)
                    .arg(in->defaultLowInputLatency * 1000.0, 0, 'f', 1);
    if (out) info += QString(" | Output: %1ch @ %2Hz, out-latency ~%3 ms")
                    .arg(out->maxOutputChannels)
                    .arg((int)out->defaultSampleRate)
                    .arg(out->defaultLowOutputLatency * 1000.0, 0, 'f', 1);

    if (info.isEmpty()) info = "—";
    ui->deviceInfo->setText(info);
}

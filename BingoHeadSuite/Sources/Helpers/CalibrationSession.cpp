#include "CalibrationSession.h"
#include "appsettings.h"
#include "Engines/duplexengine.h"
#include "Engines/audioengine.h" 
#include "uihelpers.h"
#include "CalibrationStorage.h"

#include <QDir>
#include <QWidget>
#include <QFileInfo>
#include <QFile>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonDocument>

inline bool readWavPcm16Stereo(const QString &path,
  std::vector<float> &left,
  std::vector<float> &right,
  int &sampleRate,
  QString *error = nullptr)
{
  auto setErr = [&](const char *msg) {
    if (error) *error = QString::fromLatin1(msg);
    left.clear(); right.clear(); sampleRate = 0;
    return false;
    };

#if defined(_WIN32)
  FILE *f = nullptr;
  errno_t err = _wfopen_s(&f, (const wchar_t *)path.utf16(), L"rb");
  if ((!f) || (err != 0)) return setErr("Can't open file.");
#else
  FILE *f = std::fopen(path.toUtf8().constData(), "rb");
  if (!f) return setErr("Can't open file.");
#endif

  auto rd16 = [&](uint16_t &v)->bool { return std::fread(&v, 1, 2, f) == 2; };
  auto rd32 = [&](uint32_t &v)->bool { return std::fread(&v, 1, 4, f) == 4; };

  char id[4];
  uint32_t tmp32;

  // RIFF
  if (std::fread(id, 1, 4, f) != 4 || std::memcmp(id, "RIFF", 4) != 0) {
    std::fclose(f); return setErr("Not a RIFF file.");
  }
  if (!rd32(tmp32)) { std::fclose(f); return setErr("Corrupt RIFF header."); } // riff size

  // WAVE
  if (std::fread(id, 1, 4, f) != 4 || std::memcmp(id, "WAVE", 4) != 0) {
    std::fclose(f); return setErr("Not a WAVE file.");
  }

  // scan chunks
  bool haveFmt = false, haveData = false;
  uint16_t audioFmt = 0, channels = 0, bitsPerSample = 0, blockAlign = 0;
  uint32_t srate = 0;
  uint32_t dataSize = 0;
  long dataPos = 0;

  while (!std::feof(f)) {
    if (std::fread(id, 1, 4, f) != 4) break;
    uint32_t sz = 0; if (!rd32(sz)) break;

    if (std::memcmp(id, "fmt ", 4) == 0) {
      // PCM fmt
      if (!rd16(audioFmt) || !rd16(channels) || !rd32(srate)) { std::fclose(f); return setErr("Bad fmt chunk."); }
      uint32_t byteRate; uint16_t ba;
      if (!rd32(byteRate) || !rd16(ba) || !rd16(bitsPerSample)) { std::fclose(f); return setErr("Bad fmt chunk."); }
      blockAlign = ba;
      // skip any extra fmt bytes
      if (sz > 16) std::fseek(f, long(sz - 16), SEEK_CUR);
      haveFmt = true;
    }
    else if (std::memcmp(id, "data", 4) == 0) {
      dataSize = sz;
      dataPos = std::ftell(f);
      std::fseek(f, long(sz), SEEK_CUR);
      haveData = true;
    }
    else {
      // skip unknown chunk
      std::fseek(f, long(sz), SEEK_CUR);
    }

    if (haveFmt && haveData) break;
  }

  if (!haveFmt || !haveData) { std::fclose(f); return setErr("Missing fmt or data chunk."); }
  if (audioFmt != 1) { std::fclose(f); return setErr("Not PCM format."); }
  if (bitsPerSample != 16) { std::fclose(f); return setErr("Only 16-bit PCM supported."); }
  if (channels != 2) { std::fclose(f); return setErr("Only stereo WAV supported."); }
  if (blockAlign != 4) { std::fclose(f); return setErr("Unexpected blockAlign (expect 4)."); }
  if (dataSize == 0) { std::fclose(f); return setErr("Empty data chunk."); }

  // read PCM16 interleaved
  std::vector<int16_t> pcm(dataSize / 2);
  std::fseek(f, dataPos, SEEK_SET);
  size_t rd = std::fread(pcm.data(), 1, dataSize, f);
  std::fclose(f);
  if (rd != dataSize) return setErr("Short read from data chunk.");

  const size_t totalSamples = pcm.size();           // interleaved L R L R ...
  if (totalSamples % 2 != 0) return setErr("Corrupt stereo data (odd samples).");
  const size_t frames = totalSamples / 2;

  left.resize(frames);
  right.resize(frames);
  for (size_t i = 0, fidx = 0; fidx < frames; ++fidx, i += 2) {
    left[fidx] = std::max(-1.f, std::min(1.f, pcm[i + 0] / 32768.0f));
    right[fidx] = std::max(-1.f, std::min(1.f, pcm[i + 1] / 32768.0f));
  }
  sampleRate = int(srate);
  return true;
}


CalibrationTools::CalibrationTools()
{
  pCalibration = new Calibration();
  pEvaluation = new SpectralCalibrationEvaluator();
}

CalibrationTools::~CalibrationTools()
{
  if (pCalibration) delete pCalibration;
  if (pEvaluation) delete pEvaluation;
}


CalibrationSession::CalibrationSession(QObject *parent) : QObject(parent) {
}

CalibrationSession::~CalibrationSession() {
  if (m_dut1) delete m_dut1;
  if (m_dut2) delete m_dut2;

  stop();
}

void CalibrationSession::resetForNewRun() {
  m_hasResult = false;
}

QString CalibrationSession::ensureSessionFolder() {
  if (!m_sessionRoot.isEmpty()) return m_sessionRoot;
  AppSettings s;
  const QString root = s.calibrationFolder();
  if (root.isEmpty() || !QDir(root).exists()) return QString();
  const QString stamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
  const QString folder = root + "/" + stamp;
  if (!QDir().mkdir(folder)) return QString();
  m_sessionRoot = folder;
  return m_sessionRoot;
}

bool CalibrationSession::start_(RefChannel ref, DutMode mode)
{
  if (m_recording) {
    emit errorOccurred("Recording is already in progress.");
    return false;
  }

  if (mode == DutMode::Different) {
    ThemedMsgBox::info((QWidget *)parent(), "To DO:", "Connect left DUT microphone and press OK.");
  }
  else {
    ThemedMsgBox::info((QWidget *)parent(), "To DO:", "Connect connect DUT microphone and press OK.");
  }

  m_ref = ref;
  m_mode = mode;
  m_activeDut = 1;
  resetForNewRun();

  const QString sessionFolder = ensureSessionFolder();
  if (sessionFolder.isEmpty()) {
    emit errorOccurred("Calibration folder is not set or cannot create session folder.");
    return false;
  }

  if (m_dx) { m_dx->stop(); m_dx->deleteLater(); m_dx = nullptr; }
  m_dx = new DuplexEngine(this);

  m_dx->setDutFile(QString("dut1.wav"));

  connect(m_dx, &DuplexEngine::updateInputLevels, this, &CalibrationSession::updateLevels);
  connect(m_dx, &DuplexEngine::updateTimeMs, this, &CalibrationSession::updateTime);
  connect(m_dx, &DuplexEngine::errorOccurred, this, &CalibrationSession::errorOccurred);

  connect(m_dx, &DuplexEngine::finished, this, &CalibrationSession::onDuplexEngineFinished);
  connect(m_dx, &DuplexEngine::eofRecording, this, &CalibrationSession::onEOFRecording);

  m_isDut1Recorded = false;
  m_isDut2Recorded = false;
  if (!m_dx->start_()) {
    m_dx->deleteLater(); m_dx = nullptr;
    return false;
  }

  m_recording = true;
  emit stateChanged(true);
  return true;
}

bool CalibrationSession::re_start_() {
  if (m_mode != DutMode::Different || !m_dx || m_activeDut == 2)
    return false;

  ThemedMsgBox::info((QWidget *)parent(), "To DO:", "Connect right DUT microphone and press OK.");

  m_activeDut = 2;

  m_dx->setDutFile(QString("dut2.wav"));

  if (!m_dx->re_start_()) {
    m_dx->deleteLater(); m_dx = nullptr;
    return false;
  }

  m_recording = true;
  return true;
}


void CalibrationSession::clearPartialRecording(int dutIndex) {
  if (m_sessionRoot.isEmpty()) return;
  const QString p = QString("%1/dut%2.wav").arg(m_sessionRoot).arg(dutIndex);
  if (QFileInfo::exists(p)) QFile::remove(p);
}

void CalibrationSession::stop() {
  if (!m_recording && !m_dx) return;

  if (m_dx) {
    m_dx->stop();
    m_dx->deleteLater();
    m_dx = nullptr;
  }

  clearPartialRecording(m_activeDut);

  m_recording = false;
  emit stateChanged(false);
}

bool CalibrationSession::canCompute() const {
  if (m_computerRun) return false;
  if (m_mode == DutMode::Same) return (m_isDut1Recorded && !m_recording);
  return (m_isDut1Recorded && m_isDut2Recorded && !m_recording);
}

bool CalibrationSession::compute() {
  if (!canCompute()) {
    emit errorOccurred("Not enough recordings to compute.");
    return false;
  }

  m_computerRun.store(true);
  m_computerThread = std::thread([this] { calibrationCalculationThreadFunc(); });
  //
  //------------------------------------------------------------------
  {
    AppSettings s;

    if (m_dut1) delete m_dut1;
    if (m_dut2) delete m_dut2;

    m_dut1 = nullptr;
    m_dut2 = nullptr;

    QString dut1Name = s.calibrationFolder() + "/" + QString("dut1.wav");
    m_hasResult = DoOneCalibration(m_dut1, dut1Name);

    if (m_mode == DutMode::Different) {
      QString dut2Name = s.calibrationFolder() + "/" + QString("dut2.wav");
      m_hasResult &= DoOneCalibration(m_dut2, dut2Name);
    }
  }
  //------------------------------------------------------------------
  m_computerRun.store(false);
  //
  std::this_thread::sleep_for(std::chrono::milliseconds(10));
  if (m_computerThread.joinable()) m_computerThread.join();

  return m_hasResult;
}

void CalibrationSession::calibrationCalculationThreadFunc(){

  while (m_computerRun) {
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
}

bool CalibrationSession::DoOneCalibration(CalibrationTools * &dut, QString &waveName)
{
  std::vector<float> L, R;
  int sr = 0;
  QString err;

  AppSettings s;

  if (readWavPcm16Stereo(waveName, L, R, sr, &err))
  {
    dut = new CalibrationTools();
    if (s.calibrationRefChannel() == RefChannel::Left)
    {
      dut->pCalibration->SetAudioData(R.data(), L.data(), (int)R.size());
    }
    else
    {
      dut->pCalibration->SetAudioData(L.data(), R.data(), (int)R.size());
    }

    bool calibrationResult = dut->pCalibration->CalculatePaths(
      s.calibrationFFTSize(),
      s.calibrationSmoothingDepth(),
      s.calibrationLowerProcessingFrequency(),
      s.calibrationSilenceLevel(),
      sr);

    if (calibrationResult)
    {
      if (s.calibrationRefChannel() == RefChannel::Left)
      {
        dut->pEvaluation->Evaluate(
          L.data(),
          R.data(),
          (int)R.size(),
          dut->pCalibration->GetCalculatedPath());
      }
      else
      {
        dut->pEvaluation->Evaluate(
          R.data(),
          L.data(),
          (int)R.size(),
          dut->pCalibration->GetCalculatedPath());
      }
    }

    return calibrationResult;
  }

  return false;
}


bool CalibrationSession::saveProfile(const QString &name,
  const QString &location,
  const QString &conditions,
  const QString &description)
{
  if (!m_hasResult) {
    emit errorOccurred("Compute calibration first.");
    return false;
  }

  AppSettings s;
  const QString calibrationFolder = s.calibrationFolder();
  if (calibrationFolder.isEmpty() || !QDir(calibrationFolder).exists()) {
    emit errorOccurred("Calibration folder is not set or doesn't exist.");
    return false;
  }

  CalibrationProfile P;
  P.name = name;
  P.location = location;
  P.conditions = conditions;
  P.description = description;
  P.timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
  P.refChannel = m_ref;
  P.dutMode = m_mode;

  P.sampleRate = m_dx ? m_dx->sampleRate() : 48000;

  switch (s.calibrationSource()) {
  case CalibrationSource::External: P.stimulusType = "external"; break;
  case CalibrationSource::File:     P.stimulusType = "file"; break;
  case CalibrationSource::Sine:     P.stimulusType = "sine"; break;
  case CalibrationSource::White:    P.stimulusType = "white"; break;
  case CalibrationSource::Pink:     P.stimulusType = "pink"; break;
  }

  P.dut1.L.resize(m_dut1->pCalibration->GetNumSamples());
  P.dut1.R.resize(m_dut1->pCalibration->GetNumSamples());
  if (s.calibrationRefChannel() == RefChannel::Left)
  { 
    memcpy(P.dut1.L.data(), m_dut1->pCalibration->GetTgtSamples(), sizeof(float) * m_dut1->pCalibration->GetNumSamples());
    memcpy(P.dut1.R.data(), m_dut1->pCalibration->GetMicSamples(), sizeof(float) * m_dut1->pCalibration->GetNumSamples());
  }
  else
  { 
    for (int i = 0; i < m_dut1->pCalibration->GetNumSamples(); i++)
    {
      P.dut1.R[i] = m_dut1->pCalibration->GetTgtSamples()[i];
      P.dut1.L[i] = m_dut1->pCalibration->GetMicSamples()[i];
    }
  }

  if (m_dut2)
  {
    P.dut2.L.resize(m_dut2->pCalibration->GetNumSamples());
    P.dut2.R.resize(m_dut2->pCalibration->GetNumSamples());
    if (s.calibrationRefChannel() == RefChannel::Left)
    {
      memcpy(P.dut2.L.data(), m_dut2->pCalibration->GetTgtSamples(), sizeof(float) * m_dut2->pCalibration->GetNumSamples());
      memcpy(P.dut2.R.data(), m_dut2->pCalibration->GetMicSamples(), sizeof(float) * m_dut2->pCalibration->GetNumSamples());
    }
    else
    {
      memcpy(P.dut2.R.data(), m_dut2->pCalibration->GetTgtSamples(), sizeof(float) * m_dut2->pCalibration->GetNumSamples());
      memcpy(P.dut2.L.data(), m_dut2->pCalibration->GetMicSamples(), sizeof(float) * m_dut2->pCalibration->GetNumSamples());
    }
  }

  P.fftSize = m_dut1->pCalibration->GetFFTSize();
  P.spectrumSize = m_dut1->pCalibration->GetSpectrumSize();

  P.dut1.H_re.resize(P.spectrumSize), P.dut1.H_im.resize(P.spectrumSize);
  P.dut2.H_re.resize(P.spectrumSize), P.dut2.H_im.resize(P.spectrumSize);
  complex_type* resH1 = m_dut1->pCalibration->GetCalculatedPath();
  complex_type* resH2 = m_dut2 ? m_dut2->pCalibration->GetCalculatedPath() : m_dut1->pCalibration->GetCalculatedPath();
  for (int si = 0; si < P.spectrumSize; si++)
  {
    P.dut1.H_re[si] = resH1[si].re;
    P.dut1.H_im[si] = resH1[si].im;
    P.dut2.H_re[si] = resH2[si].re;
    P.dut2.H_im[si] = resH2[si].im;
  }


  P.dut1.targetMeanSpectrum_re.resize(P.spectrumSize);
  P.dut1.targetMeanSpectrum_im.resize(P.spectrumSize);
  P.dut1.rawMeanSpectrum_re.resize(P.spectrumSize);
  P.dut1.rawMeanSpectrum_im.resize(P.spectrumSize);
  P.dut1.calibratedMeanSpectrum_re.resize(P.spectrumSize);
  P.dut1.calibratedMeanSpectrum_im.resize(P.spectrumSize);
  P.dut1.frameMeanSignedErrorPerBin_re.resize(P.spectrumSize);
  P.dut1.frameMeanSignedErrorPerBin_im.resize(P.spectrumSize);
  P.dut1.meanSpectrumSignedErrorPerBin_re.resize(P.spectrumSize);
  P.dut1.meanSpectrumSignedErrorPerBin_im.resize(P.spectrumSize);

  for (int si = 0; si < P.spectrumSize; si++)
  {
    P.dut1.targetMeanSpectrum_im[si] = m_dut1->pEvaluation->result.targetMeanSpectrum[si].im;
    P.dut1.targetMeanSpectrum_re[si] = m_dut1->pEvaluation->result.targetMeanSpectrum[si].re;
    P.dut1.rawMeanSpectrum_re[si] = m_dut1->pEvaluation->result.rawMeanSpectrum[si].re;
    P.dut1.rawMeanSpectrum_im[si] = m_dut1->pEvaluation->result.rawMeanSpectrum[si].im;
    P.dut1.calibratedMeanSpectrum_re[si] = m_dut1->pEvaluation->result.calibratedMeanSpectrum[si].re;
    P.dut1.calibratedMeanSpectrum_im[si] = m_dut1->pEvaluation->result.calibratedMeanSpectrum[si].im;

    P.dut1.frameMeanSignedErrorPerBin_re[si] = m_dut1->pEvaluation->result.metrics.frameMeanSignedErrorPerBin[si].re;
    P.dut1.frameMeanSignedErrorPerBin_im[si] = m_dut1->pEvaluation->result.metrics.frameMeanSignedErrorPerBin[si].im;

    P.dut1.meanSpectrumSignedErrorPerBin_re[si] = m_dut1->pEvaluation->result.metrics.meanSpectrumSignedErrorPerBin[si].re;
    P.dut1.meanSpectrumSignedErrorPerBin_im[si] = m_dut1->pEvaluation->result.metrics.meanSpectrumSignedErrorPerBin[si].im;
  }
  P.dut1.frameMeanAbsErrorPerBin = m_dut1->pEvaluation->result.metrics.frameMeanAbsErrorPerBin;
  P.dut1.frameRmsePerBin = m_dut1->pEvaluation->result.metrics.frameRmsePerBin;
  P.dut1.meanSpectrumAbsErrorPerBin = m_dut1->pEvaluation->result.metrics.meanSpectrumAbsErrorPerBin;
  P.dut1.meanSpectrumRmsePerBin = m_dut1->pEvaluation->result.metrics.meanSpectrumRmsePerBin;
  //
  P.dut1.frameGlobalMae = m_dut1->pEvaluation->result.metrics.frameGlobalMae;
  P.dut1.frameGlobalRmse = m_dut1->pEvaluation->result.metrics.frameGlobalRmse;
  P.dut1.meanSpectrumGlobalMae = m_dut1->pEvaluation->result.metrics.meanSpectrumGlobalMae;
  P.dut1.meanSpectrumGlobalRmse = m_dut1->pEvaluation->result.metrics.meanSpectrumGlobalRmse;

  if (m_dut2)
  {
    P.dut2.targetMeanSpectrum_re.resize(P.spectrumSize);
    P.dut2.targetMeanSpectrum_im.resize(P.spectrumSize);
    P.dut2.rawMeanSpectrum_re.resize(P.spectrumSize);
    P.dut2.rawMeanSpectrum_im.resize(P.spectrumSize);
    P.dut2.calibratedMeanSpectrum_re.resize(P.spectrumSize);
    P.dut2.calibratedMeanSpectrum_im.resize(P.spectrumSize);
    P.dut2.frameMeanSignedErrorPerBin_re.resize(P.spectrumSize);
    P.dut2.frameMeanSignedErrorPerBin_im.resize(P.spectrumSize);
    P.dut2.meanSpectrumSignedErrorPerBin_re.resize(P.spectrumSize);
    P.dut2.meanSpectrumSignedErrorPerBin_im.resize(P.spectrumSize);

    for (int si = 0; si < P.spectrumSize; si++)
    {
      P.dut2.targetMeanSpectrum_im[si] = m_dut2->pEvaluation->result.targetMeanSpectrum[si].im;
      P.dut2.targetMeanSpectrum_re[si] = m_dut2->pEvaluation->result.targetMeanSpectrum[si].re;
      P.dut2.rawMeanSpectrum_re[si] = m_dut2->pEvaluation->result.rawMeanSpectrum[si].re;
      P.dut2.rawMeanSpectrum_im[si] = m_dut2->pEvaluation->result.rawMeanSpectrum[si].im;
      P.dut2.calibratedMeanSpectrum_re[si] = m_dut2->pEvaluation->result.calibratedMeanSpectrum[si].re;
      P.dut2.calibratedMeanSpectrum_im[si] = m_dut2->pEvaluation->result.calibratedMeanSpectrum[si].im;

      P.dut2.frameMeanSignedErrorPerBin_re[si] = m_dut2->pEvaluation->result.metrics.frameMeanSignedErrorPerBin[si].re;
      P.dut2.frameMeanSignedErrorPerBin_im[si] = m_dut2->pEvaluation->result.metrics.frameMeanSignedErrorPerBin[si].im;

      P.dut2.meanSpectrumSignedErrorPerBin_re[si] = m_dut2->pEvaluation->result.metrics.meanSpectrumSignedErrorPerBin[si].re;
      P.dut2.meanSpectrumSignedErrorPerBin_im[si] = m_dut2->pEvaluation->result.metrics.meanSpectrumSignedErrorPerBin[si].im;
    }
    P.dut2.frameMeanAbsErrorPerBin = m_dut2->pEvaluation->result.metrics.frameMeanAbsErrorPerBin;
    P.dut2.frameRmsePerBin = m_dut2->pEvaluation->result.metrics.frameRmsePerBin;
    P.dut2.meanSpectrumAbsErrorPerBin = m_dut2->pEvaluation->result.metrics.meanSpectrumAbsErrorPerBin;
    P.dut2.meanSpectrumRmsePerBin = m_dut2->pEvaluation->result.metrics.meanSpectrumRmsePerBin;
    //
    P.dut2.frameGlobalMae = m_dut2->pEvaluation->result.metrics.frameGlobalMae;
    P.dut2.frameGlobalRmse = m_dut2->pEvaluation->result.metrics.frameGlobalRmse;
    P.dut2.meanSpectrumGlobalMae = m_dut2->pEvaluation->result.metrics.meanSpectrumGlobalMae;
    P.dut2.meanSpectrumGlobalRmse = m_dut2->pEvaluation->result.metrics.meanSpectrumGlobalRmse;
  }
  else
  {
    P.dut2.targetMeanSpectrum_im = P.dut1.targetMeanSpectrum_im;
    P.dut2.targetMeanSpectrum_re = P.dut1.targetMeanSpectrum_re;
    P.dut2.rawMeanSpectrum_re = P.dut1.rawMeanSpectrum_re;
    P.dut2.rawMeanSpectrum_im = P.dut1.rawMeanSpectrum_im;
    P.dut2.calibratedMeanSpectrum_re = P.dut1.calibratedMeanSpectrum_re;
    P.dut2.calibratedMeanSpectrum_im = P.dut1.calibratedMeanSpectrum_im;

    P.dut2.frameMeanSignedErrorPerBin_re = P.dut1.frameMeanSignedErrorPerBin_re;
    P.dut2.frameMeanSignedErrorPerBin_im = P.dut1.frameMeanSignedErrorPerBin_im;
    P.dut2.frameMeanAbsErrorPerBin = P.dut1.frameMeanAbsErrorPerBin;
    P.dut2.frameRmsePerBin = P.dut1.frameRmsePerBin;

    P.dut2.meanSpectrumSignedErrorPerBin_re = P.dut1.meanSpectrumSignedErrorPerBin_re;
    P.dut2.meanSpectrumSignedErrorPerBin_im = P.dut1.meanSpectrumSignedErrorPerBin_im;
    P.dut2.meanSpectrumAbsErrorPerBin = P.dut1.meanSpectrumAbsErrorPerBin;
    P.dut2.meanSpectrumRmsePerBin = P.dut1.meanSpectrumRmsePerBin;

    P.dut2.frameGlobalMae = P.dut1.frameGlobalMae;
    P.dut2.frameGlobalRmse = P.dut1.frameGlobalRmse;
    P.dut2.meanSpectrumGlobalMae = P.dut1.meanSpectrumGlobalMae;
    P.dut2.meanSpectrumGlobalRmse = P.dut1.meanSpectrumGlobalRmse;
  }

  QString err;
  QString savedPath = CalibrationStorage::saveToJson(calibrationFolder, P, &err);
  if (savedPath.isEmpty()) {
    emit errorOccurred(QStringLiteral("Save JSON failed: %1").arg(err));
    return false;
  }

  return true;
}

void CalibrationSession::onDuplexEngineFinished() 
{
  m_recording = false;

  AppSettings s;
  const QString root = s.calibrationFolder();

  emit stateChanged(false);
}

void CalibrationSession::onEOFRecording()
{
  if (m_mode == DutMode::Same) {
      m_isDut1Recorded = true;
      stop();
  }
  else
  {
    if (m_activeDut == 1)
    {
      m_isDut1Recorded = true;
      re_start_();
    }
    else
    {
      m_isDut2Recorded = true;
      stop();
    }
  }
}

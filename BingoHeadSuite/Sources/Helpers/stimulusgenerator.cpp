#include "stimulusgenerator.h"
#include "AppSettings.h"

#include <cstdio>
#include <cstring>
#include <cmath>
#include <qmath.h>
#include <QFileInfo>

// ========== helpers WAV (LE) ==========
static uint16_t rd16(FILE *f) { uint16_t v; fread(&v, 1, 2, f); return v; }
static uint32_t rd32(FILE *f) { uint32_t v; fread(&v, 1, 4, f); return v; }

StimulusGenerator::StimulusGenerator() {
  std::random_device rd;
  m_rng.seed(rd());
}

void StimulusGenerator::clear() {
  m_buf.clear();
  m_totalFrames = 0;
  m_readPos = 0;
  m_lastError.clear();
  m_pink = PinkState{};
}

bool StimulusGenerator::generate(int sr)
{
  bool res = false;
  AppSettings s;

  m_sr = sr;

  switch (s.calibrationSource()) {
  case CalibrationSource::File:
    res = prepareFromFile();
    break;

  case CalibrationSource::Sine:
    res = prepareSine();
    break;

  case CalibrationSource::White:
    res = prepareNoise();
    break;

  case CalibrationSource::Pink:
    res = prepareNoise();
    break;

  default: /* External */ break;
  }

  return res;
}

// ====== PUBLIC: FILE ======
bool StimulusGenerator::prepareFromFile() {
  AppSettings s;

  clear();

  const QString wavPath = s.calibrationStimulusFile();

  if (m_sr <= 0) {
    m_lastError = "Invalid sample rate in StimulusGenerator.";
    return false;
  }

  QFileInfo fi(wavPath);
  if (!fi.exists() || !fi.isFile()) {
    m_lastError = "WAV file not found.";
    return false;
  }

  if (!loadWav16(wavPath, m_sr, m_buf, m_totalFrames, &m_lastError)) {
    return false;
  }

  applyFade(m_buf.data(), m_totalFrames, 2, m_sr, m_fadeSec);
  return true;
}

// ====== PUBLIC: SINE ======
bool StimulusGenerator::prepareSine()
{
  AppSettings s;

  clear();

  double f0 = s.calibrationSineF0();
  SweepMode mode = s.calibrationSineSweep();
  double ampDb = s.calibrationAmpDb();
  double durSec = s.calibrationDurationSec();

  if (m_sr <= 0) {
    m_lastError = "Invalid sample rate in StimulusGenerator.";
    return false;
  }

  if (durSec <= 0.0) {
    m_lastError = "Duration must be positive.";
    return false;
  }

  if (f0 <= 0.0 || f0 >= m_sr * 0.49) {
    m_lastError = "F0 must be within (0, Nyquist).";
    return false;
  }

  const double ampLin = std::pow(10.0, ampDb / 20.0);
  m_totalFrames = static_cast<size_t>(std::llround(durSec * m_sr));
  m_buf.assign(m_totalFrames * 2, 0.0f);

  const double f1 = m_sr * 0.5;
  genSweepSine(f0, f1, mode == SweepMode::Log, ampLin, m_totalFrames);

  applyFade(m_buf.data(), m_totalFrames, 2, m_sr, m_fadeSec);

  return true;
}

// ====== PUBLIC: NOISE ======
bool StimulusGenerator::prepareNoise() {
  AppSettings s;

  clear();

  bool white = s.calibrationSource() == CalibrationSource::White;
  double ampDb = s.calibrationAmpDb();
  double durSec = s.calibrationDurationSec();

  if (m_sr <= 0) {
    m_lastError = "Invalid sample rate in StimulusGenerator.";
    return false;
  }

  if (durSec <= 0.0) {
    m_lastError = "Duration must be positive.";
    return false;
  }

  const double ampLin = std::pow(10.0, ampDb / 20.0);
  m_totalFrames = static_cast<size_t>(std::llround(durSec * m_sr));
  m_buf.assign(m_totalFrames * 2, 0.0f);

  if (white) genWhite(ampLin, m_totalFrames);
  else       genPink(ampLin, m_totalFrames);

  applyFade(m_buf.data(), m_totalFrames, 2, m_sr, m_fadeSec);

  return true;
}

// ====== STREAMING PULL ======
size_t StimulusGenerator::pull(float *outInterleaved, size_t frames) {
  if (!ok() || frames == 0) return 0;
  const size_t remain = m_totalFrames - m_readPos;
  const size_t take = (frames < remain) ? frames : remain;
  if (take) {
    const size_t samples = take * 2;
    const float *src = m_buf.data() + m_readPos * 2;
    std::memcpy(outInterleaved, src, samples * sizeof(float));
    m_readPos += take;
  }
  return take;
}

// ====== WAV loader (PCM16 mono/stereo) ======
bool StimulusGenerator::loadWav16(const QString &path, int expectedSr,
  std::vector<float> &outLR,
  size_t &outFrames, QString *err)
{
  FILE *f = nullptr;
  errno_t ierr = _wfopen_s(&f, (wchar_t *)path.utf16(), L"rb");
  if ((!f) || (err != 0)) { if (err) *err = "Can't open WAV file."; return false; }

  char id[4]; if (fread(id, 1, 4, f) != 4 || std::memcmp(id, "RIFF", 4)) { fclose(f); if (err) *err = "Not a RIFF."; return false; }
  (void)rd32(f);
  if (fread(id, 1, 4, f) != 4 || std::memcmp(id, "WAVE", 4)) { fclose(f); if (err) *err = "Not a WAVE."; return false; }

  bool haveFmt = false, haveData = false;
  uint16_t audioFmt = 1, ch = 2, bits = 16; uint32_t srate = 0;
  uint32_t dataSize = 0;
  while (!feof(f)) {
    if (fread(id, 1, 4, f) != 4) break;
    uint32_t sz = rd32(f);
    if (!std::memcmp(id, "fmt ", 4)) {
      audioFmt = rd16(f);
      ch = rd16(f);
      srate = rd32(f);
      (void)rd32(f); // byteRate
      (void)rd16(f); // blockAlign
      bits = rd16(f);
      if (sz > 16) fseek(f, sz - 16, SEEK_CUR);
      haveFmt = true;
    }
    else if (!std::memcmp(id, "data", 4)) {
      dataSize = sz;
      haveData = true;
      break;
    }
    else {
      fseek(f, sz, SEEK_CUR);
    }
  }

  if (!haveFmt || !haveData) { fclose(f); if (err) *err = "WAV missing fmt/data."; return false; }
  if (audioFmt != 1 || (bits != 16) || (ch != 1 && ch != 2)) {
    fclose(f); if (err) *err = "Unsupported WAV format (expect PCM16 mono/stereo)."; return false;
  }
  if ((int)srate != expectedSr) {
    fclose(f); if (err) *err = "Sample-rate mismatch."; return false;
  }
  const size_t samples = dataSize / sizeof(int16_t);
  std::vector<int16_t> pcm(samples);
  const size_t read = fread(pcm.data(), sizeof(int16_t), samples, f);
  fclose(f);
  if (read != samples) { if (err) *err = "WAV read error."; return false; }

  if (ch == 2) {
    outFrames = samples / 2;
    outLR.resize(outFrames * 2);
    for (size_t i = 0; i < outFrames * 2; i++) outLR[i] = std::max(-1.f, std::min(1.f, (float)pcm[i] / 32768.f));
  }
  else {
    outFrames = samples;
    outLR.resize(outFrames * 2);
    for (size_t i = 0; i < outFrames; i++) {
      float x = std::max(-1.f, std::min(1.f, (float)pcm[i] / 32768.f));
      outLR[2 * i + 0] = x;
      outLR[2 * i + 1] = x;
    }
  }
  return true;
}

void StimulusGenerator::genSweepSine(double f0, double f1, bool logMode, double ampLin, size_t frames) {
  m_buf.resize(frames * 2);
  const double twopi = 2.0 * M_PI;
  double phase = 0.0;

  if (!logMode) {
    // Linear: f(t) = f0 + (f1-f0) * t/T
    for (size_t n = 0; n < frames; n++) {
      double t = double(n) / double(m_sr);
      double T = double(frames) / double(m_sr);
      double f = f0 + (f1 - f0) * (t / T);
      phase += twopi * f / double(m_sr);
      float v = clamp1((float)(std::sin(phase) * ampLin));
      m_buf[2 * n + 0] = v; m_buf[2 * n + 1] = v;
    }
  }
  else {
    // Log: f(t) = f0 * (f1/f0)^(t/T)
    double k = std::log(f1 / f0);
    for (size_t n = 0; n < frames; n++) {
      double t = double(n) / double(m_sr);
      double T = double(frames) / double(m_sr);
      double f = f0 * std::exp(k * (t / T));
      phase += twopi * f / double(m_sr);
      float v = clamp1((float)(std::sin(phase) * ampLin));
      m_buf[2 * n + 0] = v; m_buf[2 * n + 1] = v;
    }
  }
}

void StimulusGenerator::genWhite(double ampLin, size_t frames) {
  m_buf.resize(frames * 2);
  for (size_t n = 0; n < frames; n++) {
    float w = m_uni(m_rng) * (float)ampLin;
    w = clamp1(w);
    m_buf[2 * n + 0] = w;
    m_buf[2 * n + 1] = w;
  }
}

void StimulusGenerator::genPink(double ampLin, size_t frames) {
  m_buf.resize(frames * 2);
  for (size_t n = 0; n < frames; n++) {
    double w = (double)m_uni(m_rng); // [-1..1]
    m_pink.b0 = 0.99765 * m_pink.b0 + 0.0990460 * w;
    m_pink.b1 = 0.96300 * m_pink.b1 + 0.2965164 * w;
    m_pink.b2 = 0.57000 * m_pink.b2 + 1.0526913 * w;
    double pink = (m_pink.b0 + m_pink.b1 + m_pink.b2 + 0.1848 * w) * 0.05;
    float v = clamp1((float)(pink * ampLin));
    m_buf[2 * n + 0] = v;
    m_buf[2 * n + 1] = v;
  }
}

// ====== Fade in/out ======
void StimulusGenerator::applyFade(float *interleaved, size_t frames, int channels, int sr, double fadeSec) {
  if (!interleaved || frames == 0 || channels <= 0 || fadeSec <= 0.0) return;
  const size_t fadeN = (size_t)std::llround(fadeSec * sr);
  const size_t N = std::min(fadeN, frames / 2);

  // In
  for (size_t n = 0; n < N; ++n) {
    float g = float(n) / float(N);
    for (int c = 0; c < channels; c++) interleaved[n * channels + c] *= g;
  }
  // Out
  for (size_t i = 0; i < N; ++i) {
    size_t n = frames - 1 - i;
    float g = float(i) / float(N);
    float k = 1.0f - g;
    for (int c = 0; c < channels; c++) interleaved[n * channels + c] *= k;
  }
}

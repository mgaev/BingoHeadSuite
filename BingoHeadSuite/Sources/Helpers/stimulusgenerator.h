#pragma once
#include <vector>
#include <string>
#include <cstddef>
#include <cstdint>
#include <random>
#include <QString>

class StimulusGenerator
{
public:
  StimulusGenerator();
  ~StimulusGenerator() = default;

  bool generate(int sr);

  int  sampleRate() const { return m_sr; }
  const float *data() const { return m_buf.empty() ? nullptr : m_buf.data(); } // interleaved LR
  size_t totalFrames() const { return m_totalFrames; }
  size_t channels() const { return 2; }

  void   resetRead() { m_readPos = 0; }
  size_t pull(float *outInterleaved, size_t frames);

  void   clear();
  bool   ok() const { return !m_buf.empty() && m_totalFrames > 0; }
  QString lastError() const { return m_lastError; }

  void setFade(double fadeSec) { m_fadeSec = (fadeSec >= 0 ? fadeSec : 0); }

private:
  bool prepareFromFile();
  bool prepareSine();
  bool prepareNoise();

  bool loadWav16(const QString &path, int expectedSr, std::vector<float> &outLR,
    size_t &outFrames, QString *err);

  void genSweepSine(double f0, double f1, bool logMode, double ampLin, size_t frames);
  void genWhite(double ampLin, size_t frames);
  void genPink(double ampLin, size_t frames);

  void applyFade(float *interleaved, size_t frames, int channels, int sr, double fadeSec);
  static inline float clamp1(float x) {
    if (x > 1.f) return 1.f; if (x < -1.f) return -1.f; return x;
  }

private:
  int m_sr = 48000;

  std::vector<float> m_buf;     // interleaved L/R
  size_t m_totalFrames = 0;
  size_t m_readPos = 0;

  QString m_lastError;

  struct PinkState { double b0 = 0, b1 = 0, b2 = 0; } m_pink;

  std::mt19937 m_rng;
  std::uniform_real_distribution<float> m_uni{ -1.f, 1.f };

  double m_fadeSec = 0.005;
};

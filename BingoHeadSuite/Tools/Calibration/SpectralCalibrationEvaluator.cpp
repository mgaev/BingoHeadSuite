#include "SpectralCalibrationEvaluator.h"

SpectralCalibrationEvaluator::Metrics::Metrics()
    : frameGlobalMae(0.0f)
    , frameGlobalRmse(0.0f)
    , meanSpectrumGlobalMae(0.0f)
    , meanSpectrumGlobalRmse(0.0f)
{
}

SpectralCalibrationEvaluator::Result::Result():
    frameCount(0)
{
}

SpectralCalibrationEvaluator::SpectralCalibrationEvaluator()
{
}

SpectralCalibrationEvaluator::~SpectralCalibrationEvaluator()
{
}

bool SpectralCalibrationEvaluator::Evaluate(
  const float *targetSamples,
  const float *rawSamples,
  int length,
  complex_type *calibrationSpectrum)
{
  AppSettings s;

  int fftSize = s.calibrationFFTSize();
  int hopSize = fftSize / 2;
  int spectrumSize = hopSize + 1;

  if (!targetSamples || !rawSamples || length == 0)
    return false;

  if (!calibrationSpectrum)
    return false;

  {
    result.frameCount = 0;

    result.targetMeanSpectrum.assign(spectrumSize, complex_type());
    result.rawMeanSpectrum.assign(spectrumSize, complex_type());
    result.calibratedMeanSpectrum.assign(spectrumSize, complex_type());

    result.metrics.frameMeanSignedErrorPerBin.assign(spectrumSize, complex_type());
    result.metrics.frameMeanAbsErrorPerBin.assign(spectrumSize, 0.0f);
    result.metrics.frameRmsePerBin.assign(spectrumSize, 0.0f);

    result.metrics.meanSpectrumSignedErrorPerBin.assign(spectrumSize, complex_type());
    result.metrics.meanSpectrumAbsErrorPerBin.assign(spectrumSize, 0.0f);
    result.metrics.meanSpectrumRmsePerBin.assign(spectrumSize, 0.0f);

    {
      int i;
      for (i = 0; i < spectrumSize; ++i)
      {
        result.targetMeanSpectrum[i].Set(0.0f, 0.0f);
        result.rawMeanSpectrum[i].Set(0.0f, 0.0f);
        result.calibratedMeanSpectrum[i].Set(0.0f, 0.0f);

        result.metrics.frameMeanSignedErrorPerBin[i].Set(0.0f, 0.0f);
        result.metrics.meanSpectrumSignedErrorPerBin[i].Set(0.0f, 0.0f);
      }
    }

    Kiss_fft::kiss_fftr_cfg   m_directFftr = Kiss_fft::kiss_fftr_alloc(fftSize, false, NULL, 0);
    if (!m_directFftr)
      return false;

    std::vector<float> targetFrame(fftSize, 0.0f);
    std::vector<float> rawFrame(fftSize, 0.0f);

    std::vector<complex_type> targetOut(spectrumSize);
    std::vector<complex_type> rawOut(spectrumSize);

    float frameGlobalAbsSum = 0.0f;
    float frameGlobalSqSum = 0.0f;

    for (int i_pos = 0; i_pos < (length - fftSize); i_pos += hopSize, result.frameCount++)
    {
      for (int n = 0; n < fftSize; n++)
      {
        targetFrame[n] = targetSamples[i_pos + n];
        rawFrame[n] = rawSamples[i_pos + n];
      }

      Kiss_fft::kiss_fftr(m_directFftr, targetFrame.data(), targetOut.data());
      Kiss_fft::kiss_fftr(m_directFftr, rawFrame.data(), rawOut.data());

      for (int k = 0; k < spectrumSize; k++)
      {
        complex_type targetBin = targetOut[k];
        complex_type rawBin = rawOut[k];
        complex_type calibratedBin;
        complex_type errorBin;

        calibratedBin.Mult(rawOut[k], calibrationSpectrum[k]);
        errorBin.Sub(targetBin, calibratedBin);

        result.targetMeanSpectrum[k].Add(targetBin);
        result.rawMeanSpectrum[k].Add(rawBin);
        result.calibratedMeanSpectrum[k].Add(calibratedBin);

        result.metrics.frameMeanSignedErrorPerBin[k].Add(errorBin);

        const float errAbs = errorBin.abs();
        result.metrics.frameMeanAbsErrorPerBin[k] += errAbs;
        result.metrics.frameRmsePerBin[k] += errAbs * errAbs;

        frameGlobalAbsSum += errAbs;
        frameGlobalSqSum += errAbs * errAbs;
      }
    }

    kiss_fft_free(m_directFftr);

    const float invFrameCount = 1.0f / float(result.frameCount);
    const float totalCount = float(result.frameCount * spectrumSize);

    int k;
    for (k = 0; k < spectrumSize; ++k)
    {
      complex_type meanError;
      float meanErrorAbs;

      result.targetMeanSpectrum[k].RMult(invFrameCount);
      result.rawMeanSpectrum[k].RMult(invFrameCount);
      result.calibratedMeanSpectrum[k].RMult(invFrameCount);

      result.metrics.frameMeanSignedErrorPerBin[k].RMult(invFrameCount);

      result.metrics.frameMeanAbsErrorPerBin[k] *= invFrameCount;
      result.metrics.frameRmsePerBin[k] =
        std::sqrt(result.metrics.frameRmsePerBin[k] * invFrameCount);

      meanError.Sub(result.targetMeanSpectrum[k], result.calibratedMeanSpectrum[k]);
      meanErrorAbs = meanError.abs();

      result.metrics.meanSpectrumSignedErrorPerBin[k] = meanError;
      result.metrics.meanSpectrumAbsErrorPerBin[k] = meanErrorAbs;
      result.metrics.meanSpectrumRmsePerBin[k] = meanErrorAbs;
    }

    result.metrics.frameGlobalMae = frameGlobalAbsSum / totalCount;
    result.metrics.frameGlobalRmse = std::sqrt(frameGlobalSqSum / totalCount);

    float meanAbsSum = 0.0f;
    float meanSqSum = 0.0f;

    for (int k = 0; k < spectrumSize; ++k)
    {
      const float e = result.metrics.meanSpectrumAbsErrorPerBin[k];
      meanAbsSum += e;
      meanSqSum += e * e;
    }

    result.metrics.meanSpectrumGlobalMae =
      meanAbsSum / static_cast<float>(spectrumSize);
    result.metrics.meanSpectrumGlobalRmse =
      std::sqrt(meanSqSum / static_cast<float>(spectrumSize));
  }

  return true;
}
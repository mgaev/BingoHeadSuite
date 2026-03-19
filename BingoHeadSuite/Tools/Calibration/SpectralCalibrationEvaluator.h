#pragma once

#include <vector>

#include <QString>

#include "Helpers/appsettings.h"
#include "Helpers/CalibrationTypes.h"
#include "Helpers/CalibrationIndex.h"

#include "../kiss_fft/fftCommon.h"
#include "../kiss_fft/kiss_fft_std_cpx.h"
#include "../kiss_fft/kiss_fftr_std_cpx.h"

class SpectralCalibrationEvaluator
{
public:
  struct Metrics
  {
    std::vector<complex_type> frameMeanSignedErrorPerBin;
    std::vector<float> frameMeanAbsErrorPerBin;
    std::vector<float> frameRmsePerBin;

    std::vector<complex_type> meanSpectrumSignedErrorPerBin;
    std::vector<float> meanSpectrumAbsErrorPerBin;
    std::vector<float> meanSpectrumRmsePerBin;

    float frameGlobalMae;
    float frameGlobalRmse;
    float meanSpectrumGlobalMae;
    float meanSpectrumGlobalRmse;

    Metrics();
  };

  struct Result
  {
    int frameCount;

    std::vector<complex_type> targetMeanSpectrum;
    std::vector<complex_type> rawMeanSpectrum;
    std::vector<complex_type> calibratedMeanSpectrum;

    Metrics metrics;

    Result();
  };

public:
    SpectralCalibrationEvaluator();
    ~SpectralCalibrationEvaluator();

    bool Evaluate(const float *targetSamples,
      const float *rawSamples,
      int length,
      complex_type *calibrationSpectrum);

    Result result;
};

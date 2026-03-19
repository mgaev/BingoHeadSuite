#ifndef __MODEL_FR_Path_Calibration_h__
#define __MODEL_FR_Path_Calibration_h__

#include <vector>

#include "../kiss_fft/fftCommon.h"
#include "../kiss_fft/kiss_fft_std_cpx.h"
#include "../kiss_fft/kiss_fftr_std_cpx.h"

class Calibration
{
public:
  Calibration();
 ~Calibration();

  bool SetAudioData(float * mic_samples, float * tgt_samples, int num_sample);

  bool CalculatePaths(
    int fft_size,
    int smoothing_depth,
    int lower_processing_frequency,
    float silence_level,
    float sampling_rate);

  void           DeletePaths(void);
  complex_type * GetCalculatedPath(void);

  int            GetNumSamples(void) { return m_num_sample; }
  float *        GetTgtSamples(void) { return m_tgt_samples;}
  float *        GetMicSamples(void) { return m_mic_samples;}
  int            GetFFTSize(void) { return m_fft_size; }
  int            GetSpectrumSize(void) { return m_spectrum_size; }

private:
  void CorrectPointPower(complex_type& point, float base_power);

private:
  float        * m_mic_samples;
  float          m_mic_rms;
  float        * m_tgt_samples;
  float          m_tgt_rms;
  int            m_num_sample;

  complex_type * m_calculated_path;
  //
  int            m_fft_size;
  int            m_spectrum_size;
};

#endif // __MODEL_FR_Path_Calibration_h__

#include <QDebug>

#include "Calibration.h"
#include "../SmoothingMaker/SmoothingMaker.h"

#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

struct RadRange
{
  float l_rad;
  float h_rad;
};

Calibration :: Calibration()
{
  m_num_sample         =    0;
  //
  m_mic_samples        = NULL;
  m_mic_rms            =    0;
  m_tgt_samples        = NULL;
  m_tgt_rms            =    0;
  //
  m_calculated_path    = NULL;
}

Calibration :: ~Calibration()
{
  if (m_mic_samples)     delete [] m_mic_samples;
  if (m_tgt_samples)     delete [] m_tgt_samples;
  if (m_calculated_path) delete [] m_calculated_path;
}

bool Calibration :: SetAudioData(float * mic_samples, float * tgt_samples, int num_sample)
{
  bool is_data_valid = true;

  if (m_mic_samples)     delete[] m_mic_samples;
  m_mic_samples = new float[num_sample];
  memcpy(m_mic_samples, mic_samples, sizeof(float) * num_sample);

  m_mic_rms = 0;
  for (int i = 0; i < num_sample; i++)
    m_mic_rms += m_mic_samples[i] * m_mic_samples[i];

  if (m_mic_rms <= 0)
    is_data_valid = false;

  if (m_tgt_samples)     delete[] m_tgt_samples;
  m_tgt_samples = new float[num_sample];
  memcpy(m_tgt_samples, tgt_samples, sizeof(float) * num_sample);

  m_tgt_rms = 0;
  for (int i = 0; i < num_sample; i++)
    m_tgt_rms += m_tgt_samples[i] * m_tgt_samples[i];

  if (m_tgt_rms <= 0)
    is_data_valid = false;

  m_num_sample = num_sample;

  if (!is_data_valid) 
    return(false);

  return(true);
}

void SmoothCurve_(float* in_curve, int length, int depth)
{
  SmoothingMaker smoothingMaker;
  smoothingMaker.SetType(simpleWeighted050SmoothingTypes);
  smoothingMaker.SetLength(depth);
  smoothingMaker.DoSmoothin(in_curve, length);
}

bool Calibration :: CalculatePaths(
  int fft_size,
  int smoothing_depth,
  int lower_processing_frequency,
  float silence_level,
  float sampling_rate)
{
  int spectrum_size = 1 + (fft_size >> 1);
  if (m_calculated_path) delete [] m_calculated_path;

  float * tmp_func = new float[fft_size];
  float * avg_tgt_powers = new float[spectrum_size];
  float * tgt_thresh_powers = new float[spectrum_size];

  Kiss_fft::kiss_fftr_cfg   m_directFftr = Kiss_fft::kiss_fftr_alloc(fft_size, false, NULL, 0);
  //Kiss_fft::kiss_fftr_cfg   m_inverseFftr = Kiss_fft::kiss_fftr_alloc(fft_size, true, NULL, 0);
  complex_type * mic_specter = new complex_type[spectrum_size];
  complex_type * tgt_specter = new complex_type[spectrum_size];
  m_calculated_path = new complex_type[spectrum_size];

  memset(avg_tgt_powers, 0, sizeof(float) * spectrum_size);
  memset(tgt_thresh_powers, 0, sizeof(float) * spectrum_size);

  for (int i = 0; i < spectrum_size; i++)
    m_calculated_path[i].Set(0, 0);

  int lower_ = 1 + int(float(lower_processing_frequency) * float(spectrum_size - 1) / (sampling_rate * 0.5f));
  int upper_ = spectrum_size;

  // Calculate TGT-threshold
  for (int j = 0; j < (m_num_sample - fft_size); j += fft_size / 2)
  {
    for (int i = 0; i < fft_size; i++)
      tmp_func[i] = m_tgt_samples[i + j];

    Kiss_fft::kiss_fftr(m_directFftr, tmp_func, tgt_specter);
    for (int i = 0; i < spectrum_size; i++)
    {
      float power_tmp = tgt_specter[i].pow2();
      if (tgt_thresh_powers[i] < power_tmp)
        tgt_thresh_powers[i] = power_tmp;
    }
  }
  for (int i = 0; i < spectrum_size; i++)
  {
    tgt_thresh_powers[i] *= 0.05f;
  }

  for (int j = 0; j < (m_num_sample - fft_size); j += fft_size / 2)
  {
    for (int i = 0; i < fft_size; i++)
      tmp_func[i] = m_mic_samples[i + j];

    Kiss_fft::kiss_fftr(m_directFftr, tmp_func, mic_specter);

    for (int i = 0; i < fft_size; i++)
      tmp_func[i] = m_tgt_samples[i + j];

    Kiss_fft::kiss_fftr(m_directFftr, tmp_func, tgt_specter);

    for (int i = lower_; i < upper_; i++)
    {
      float power_tmp = tgt_specter[i].pow2();

      if ((power_tmp > silence_level) && (power_tmp > tgt_thresh_powers[i]))
      {
        complex_type tmp = tgt_specter[i];
        tmp.Div(mic_specter[i]);

        tmp.re *= power_tmp;
        tmp.im *= power_tmp;

        m_calculated_path[i].re += tmp.re;
        m_calculated_path[i].im += tmp.im;

        avg_tgt_powers[i] += power_tmp;
      }
    }
  }

  ////////////////////////////////////////////////////////////////////////////////
  memset(tgt_thresh_powers, 0, sizeof(float) * spectrum_size);
  for (int i = lower_; i < upper_; i++) 
  {
    if (avg_tgt_powers[i] > 0) 
    {
      float weight = (1.0f / avg_tgt_powers[i]);

      m_calculated_path[i].re *= weight;
      m_calculated_path[i].im *= weight;

      tgt_thresh_powers[i] = m_calculated_path[i].pow2();
    }
  }

  if (smoothing_depth > 0)
  {
    SmoothCurve_(tgt_thresh_powers, spectrum_size, smoothing_depth);
  }

  for (int i = lower_; i < upper_; i++)
  {
    if (m_calculated_path[i].pow2() > 0)
    {
      float weight = sqrtf(tgt_thresh_powers[i] / m_calculated_path[i].pow2());

      m_calculated_path[i].re *= weight;
      m_calculated_path[i].im *= weight;
    }
  }

  free(m_directFftr);
  //free(m_inverseFftr);
  delete[] mic_specter;
  delete[] tgt_specter;
  delete[] tmp_func;
  delete[] avg_tgt_powers;
  delete[] tgt_thresh_powers;

  m_fft_size = fft_size;
  m_spectrum_size = spectrum_size;

  return(true);
}

void Calibration :: CorrectPointPower(complex_type & point, float base_power)
{
  float point_power = point.pow2();
  if (point_power < base_power)
  {
    if (point_power > 0)
    {
      float coeff = sqrtf(base_power / point_power);
      point.re *= coeff;
      point.im *= coeff;
    }
  }
  else
    if (point_power > 1000.0f * base_power)
    {
      float coeff = sqrtf(1000.0f * base_power / point_power);
      point.re *= coeff;
      point.im *= coeff;
    }
}

complex_type * Calibration :: GetCalculatedPath(void)
{
  return(m_calculated_path);
}

void Calibration :: DeletePaths(void)
{
  if (m_mic_samples)     delete[] m_mic_samples;
  if (m_tgt_samples)     delete[] m_tgt_samples;
  if (m_calculated_path) delete[] m_calculated_path;
  //
  m_mic_samples     = NULL;
  m_tgt_samples     = NULL;
  m_calculated_path = NULL;
}

#include <stdlib.h>
#include <string.h>
#include "IRFilter.h"

using namespace std;

IRFilter::IRFilter()
{
  m_chunkLen              = 0;
  m_order                 = 0;
  m_directFftr            = NULL;
  m_inverseFftr           = NULL;
  m_pOlaBufferData        = NULL;
  m_fftSize               = 0;
  m_spectrumSize_2_1      = 0;
  m_pResultBufferData     = NULL;
  m_pResultBufferData_2   = NULL;
  m_tmpInputBufferData    = NULL;
  m_InOutDataBufferPWrk   = NULL;
  m_InOutDataBufferPProc  = NULL;
  m_InOutPos              = 0;
  m_InOutWrkDataBuffer_01 = NULL;
  m_InOutWrkDataBuffer_02 = NULL;
  m_BuffersSwapFlag       = false;
  m_pPreparedFilter       = NULL;
  m_outPos                = 0;
}

IRFilter::~IRFilter()
{
  KISS_FFT_FREE(m_directFftr);
  KISS_FFT_FREE(m_inverseFftr);
  KISS_FFT_FREE(m_pResultBufferData);
  KISS_FFT_FREE(m_pResultBufferData_2);
  KISS_FFT_FREE(m_tmpInputBufferData);
  KISS_FFT_FREE(m_pOlaBufferData);
  KISS_FFT_FREE(m_InOutWrkDataBuffer_01);
  KISS_FFT_FREE(m_InOutWrkDataBuffer_02);
  KISS_FFT_FREE(m_pPreparedFilter);
}

void IRFilter::Init(complex_type* filterSpectrum, int spectrumSize)
{
  m_fftSize          = 2 * (spectrumSize - 1);
  m_spectrumSize_2_1 = spectrumSize;
  m_order            = spectrumSize - 1;
  m_chunkLen         = m_fftSize - m_order;
  m_InOutPos         = 0;

  m_directFftr  = Kiss_fft::kiss_fftr_alloc(int(m_fftSize), false, NULL, 0);
  m_inverseFftr = Kiss_fft::kiss_fftr_alloc(int(m_fftSize),  true, NULL, 0);

  m_pResultBufferData     = (complex_type*)KISS_FFT_MALLOC(m_spectrumSize_2_1 * sizeof(complex_type));
  m_pResultBufferData_2   = (complex_type*)KISS_FFT_MALLOC(m_spectrumSize_2_1 * sizeof(complex_type));
  m_tmpInputBufferData    = (float*)KISS_FFT_MALLOC(m_fftSize * sizeof(float));
  m_InOutWrkDataBuffer_01 = (float*)KISS_FFT_MALLOC(m_fftSize * sizeof(float));
  m_InOutWrkDataBuffer_02 = (float*)KISS_FFT_MALLOC(m_fftSize * sizeof(float));
  m_pOlaBufferData        = (float*)KISS_FFT_MALLOC(m_fftSize * sizeof(float));

  memset(m_pResultBufferData,     0, sizeof(complex_type) * m_spectrumSize_2_1);
  memset(m_pResultBufferData_2,   0, sizeof(complex_type) * m_spectrumSize_2_1);
  memset(m_tmpInputBufferData,    0, sizeof(float)        * m_fftSize);
  memset(m_InOutWrkDataBuffer_01, 0, sizeof(float)        * m_fftSize);
  memset(m_InOutWrkDataBuffer_02, 0, sizeof(float)        * m_fftSize);
  memset(m_pOlaBufferData,        0, sizeof(float)        * m_fftSize);

  m_BuffersSwapFlag      = false;
  m_InOutDataBufferPWrk  = m_InOutWrkDataBuffer_01;
  m_InOutDataBufferPProc = m_InOutWrkDataBuffer_02;

  m_pPreparedFilter = (complex_type*)KISS_FFT_MALLOC(m_spectrumSize_2_1 * sizeof(complex_type));
  memcpy(m_pPreparedFilter, filterSpectrum, sizeof(complex_type) * m_spectrumSize_2_1);

  float tmp_coeff = float(m_fftSize);
  for (size_t k = 0; k < (size_t)m_spectrumSize_2_1; ++k)
  {
    m_pPreparedFilter[k].re /= tmp_coeff;
    m_pPreparedFilter[k].im /= tmp_coeff;
  }

  m_lastOutBlock.assign((size_t)m_chunkLen, 0.0f);
  m_outPos = 0;
}

void IRFilter::Process(float* srcSamples, float* dstSamples, int numSamples)
{
  for (int i = 0; i < numSamples; ++i)
    dstSamples[i] = PerformSampleFloat(srcSamples[i]);
}

void IRFilter::Process(float* srcSamples, float* dstSamples, int wrkPos, int numSamples)
{
  for (int i = 0; i < numSamples; ++i, ++wrkPos)
    if (wrkPos > 0) dstSamples[wrkPos] = PerformSampleFloat(srcSamples[wrkPos]);
}

float IRFilter::PerformSampleFloat(float sample)
{
  float outSample = m_lastOutBlock[(size_t)m_outPos++];
  m_InOutDataBufferPWrk[(size_t)m_InOutPos++] = sample;

  if (m_InOutPos == m_fftSize / 2)
  {
    PerformFastConv(m_InOutDataBufferPProc);

    m_BuffersSwapFlag = !m_BuffersSwapFlag;
    if (m_BuffersSwapFlag)
    {
      m_InOutDataBufferPWrk  = m_InOutWrkDataBuffer_02;
      m_InOutDataBufferPProc = m_InOutWrkDataBuffer_01;
    }
    else
    {
      m_InOutDataBufferPWrk  = m_InOutWrkDataBuffer_01;
      m_InOutDataBufferPProc = m_InOutWrkDataBuffer_02;
    }
    m_InOutPos = 0;
    m_outPos = 0;
  }

  return outSample;
}

void IRFilter::PerformFastConv(float* inOutBuffer)
{
  memset(inOutBuffer + m_chunkLen, 0, (m_fftSize - m_chunkLen) * sizeof(float));
  Kiss_fft::kiss_fftr(m_directFftr, inOutBuffer, m_pResultBufferData_2);

  for (size_t k = 0; k < (size_t)m_spectrumSize_2_1; k++)
  {
    float xr = m_pResultBufferData_2[k].re;
    float xi = m_pResultBufferData_2[k].im;
    float hr = m_pPreparedFilter[k].re;
    float hi = m_pPreparedFilter[k].im;
    m_pResultBufferData[k].re = xr * hr - xi * hi;
    m_pResultBufferData[k].im = xr * hi + xi * hr;
  }

  Kiss_fft::kiss_fftri(m_inverseFftr, m_pResultBufferData, inOutBuffer);

  for (size_t i = 0; i < (size_t)m_fftSize; i++)
    m_pOlaBufferData[i] += inOutBuffer[i];

  memcpy(m_lastOutBlock.data(), m_pOlaBufferData, (size_t)m_chunkLen * sizeof(float));
  memmove(m_pOlaBufferData, m_pOlaBufferData + m_chunkLen, (size_t)(m_fftSize - m_chunkLen) * sizeof(float));
  memset (m_pOlaBufferData + (m_fftSize - m_chunkLen), 0, (size_t)m_chunkLen * sizeof(float));
}

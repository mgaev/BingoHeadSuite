#ifndef I_R_Filter_CM_H
#define I_R_Filter_CM_H

#include <vector>

#include "../kiss_fft/fftCommon.h"
#include "../kiss_fft/kiss_fft_std_cpx.h"
#include "../kiss_fft/kiss_fftr_std_cpx.h"

// The class that performs signal filtering
class IRFilter
{
public:
  IRFilter();
 ~IRFilter();

  void Init(complex_type * filterSpectrum, int spectrumSize);


	// Processing an array of samples
  void Process(float * srcSamples, float * dstSamples, int numSamples);

  // Processing an array of samples
  void Process(float * srcSamples, float * dstSamples, int wrkPos, int numSamples);

  // processing function for a single sample in the float format
  float    PerformSampleFloat(float sample);

private:
	// Step by step sample buffer processing
	void     PerformFastConv(float * inOutBuffer);

private:
    size_t                    m_chunkLen;            // The length of the audio data frame
    size_t                    m_order;               // The order used filter

    float        *            m_pOlaBufferData;      // Operating array for calculating the fast convolution

    unsigned                  m_fftSize;             // Spectrum length
    unsigned                  m_spectrumSize_2_1;    // == m_fftSize / 2 + 1

    // fft-plans for the transform
    Kiss_fft::kiss_fftr_cfg   m_directFftr;
    Kiss_fft::kiss_fftr_cfg   m_inverseFftr;

    // buffers to input/result values
    complex_type * m_pResultBufferData;
    complex_type *            m_pResultBufferData_2;
    float        *            m_tmpInputBufferData;

    // Switchable pointers on working / processed buffer
    float        *            m_InOutDataBufferPWrk;
    float        *            m_InOutDataBufferPProc;
    size_t                    m_InOutPos;

    // Pointers on working / processed buffer
    float        *            m_InOutWrkDataBuffer_01;
    float        *            m_InOutWrkDataBuffer_02;
    bool                      m_BuffersSwapFlag;

    // prepared filters
    complex_type *           m_pPreparedFilter; // A pointer to the applied filter
    int                      m_outPos = 0;
    std::vector<float>       m_lastOutBlock;
};

#endif // I_R_Filter_H

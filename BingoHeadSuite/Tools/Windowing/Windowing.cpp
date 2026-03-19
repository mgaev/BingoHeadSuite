#include <string.h>
#include <math.h>
#include "Windowing.h"

Windowing :: Windowing()
{
  m_windowCoeff =            NULL;
  m_windowSize  =               0;
  m_windowType  = ewUnknownWindow;
}

Windowing ::  ~Windowing()
{
  if (m_windowCoeff) delete [] m_windowCoeff;
  m_windowCoeff = NULL;
}

int Windowing :: Create(int startPos, int stopPos, TypeOfWindowFunction type)
{
  int iRet = Create(stopPos - startPos, type);

  if (iRet) return(iRet);

  m_startPos = startPos;
  m_stopPos  =  stopPos;

  return(0);
}

int Windowing :: Create(int size, TypeOfWindowFunction type)
{
  if (m_windowCoeff) delete [] m_windowCoeff;
  m_windowCoeff = NULL;

  if (size < 1)
  {
    m_windowSize  =               0;
    m_windowType  = ewUnknownWindow;
    return(-1);
  }

  m_windowSize  = size;
  m_windowType  = type;
  m_startPos    =    0;
  m_stopPos     = size;

  int   i;
  float tmp_2 = 2.0f*3.1415926536f/float(m_windowSize - 1);
  float tmp_4 = 4.0f*3.1415926536f/float(m_windowSize - 1);
  float tmp_6 = 6.0f*3.1415926536f/float(m_windowSize - 1);
  float tmp_8 = 8.0f*3.1415926536f/float(m_windowSize - 1);

  m_windowCoeff = (float *) new float[size];

  switch(m_windowType)
  {
    case ewTriangleWindow:  // triangle
      for(i = 0; i < m_windowSize; i++) 
        m_windowCoeff[i] = float(1.0f - fabs((float(i)-float(m_windowSize-1)/2.0f)/(float(m_windowSize-1)/2.0f)));
    break;

    case ewWelchWindow:  // welch
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float(1.0f - ((float(i)-float(m_windowSize-1)/2.0f)/(float(m_windowSize-1)/2.0f))*((float(i)-float(m_windowSize-1)/2.0f)/(float(m_windowSize-1)/2.0f)));
    break;

    case ewHannWindow:  // Hann
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float((1.0f - cos(tmp_2*float(i)))/2.0f);
    break;

    case ewHammingWindow:  // Hamming
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float((25.0f/46.0f) - (21.0f/46.0f)*cos(tmp_2*float(i)));
    break;

    case ewBlackmanWindow:  // Blackman
      for(i = 0; i < m_windowSize; i++)
      m_windowCoeff[i] = float((7938.0f/18608.0f) - (9240.0f/18608.0f)*cos(tmp_2*float(i))
                                                  + (1430.0f/18608.0f)*cos(tmp_4*float(i)));
    break;

    case ewNuttallWindow:  // Nuttall
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float(0.355768f - 0.487396f*cos(tmp_2*float(i))
                                           + 0.144232f*cos(tmp_4*float(i)) 
                                           - 0.012604f*cos(tmp_6*float(i)));
    break;

    case ewBlackmanNuttallWindow:  // Blackman-Nuttall
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float(0.3635819f - 0.4891775f*cos(tmp_2*float(i)) 
                                            + 0.1365995f*cos(tmp_4*float(i)) 
                                            - 0.0106411f*cos(tmp_6*float(i)));
    break;

    case ewBlackmanHarrisWindow:  // Blackman-Harris
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float(0.35875f - 0.48829f*cos(tmp_2*float(i)) 
                                          + 0.14128f*cos(tmp_4*float(i)) 
                                          - 0.01168f*cos(tmp_6*float(i)));
    break;

    case ewFlattopWindow:  // Flat top
      for(i = 0; i < m_windowSize; i++)
        m_windowCoeff[i] = float(1.0f - 1.93f *cos(tmp_2*float(i))
                                      + 1.29f *cos(tmp_4*float(i))
                                      - 0.388f*cos(tmp_6*float(i))
                                      + 0.028f*cos(tmp_8*float(i)));
    break;

    case ewDefaultWindow:  // default
    default:
      for (i = 0; i < m_windowSize; i++) 
        m_windowCoeff[i] = (0.6f - 0.4f*float(cos(tmp_2*float(i))));
    break;
  }

  return(0);
}

float Windowing :: GetCoeff(int position)
{
  if (!m_windowCoeff) return(1.0f);
  if (position >= m_stopPos) return(0.0f);
  if (position < m_startPos) return(0.0f);

  position -= m_startPos;
  return(m_windowCoeff[position]);
}

float * Windowing :: GetWindow(void)
{
  return(m_windowCoeff);
}

void Windowing :: SetHalfToOne(bool isFirst)
{
  if (isFirst)
  {
    for(int i = 0;              i < m_windowSize/2; i++) m_windowCoeff[i] = 1.0;
  }
  else
  {
    for(int i = m_windowSize/2; i < m_windowSize;   i++) m_windowCoeff[i] = 1.0;
  }
}
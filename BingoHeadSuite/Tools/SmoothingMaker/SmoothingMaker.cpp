#include <memory.h>
#include <vector>
#include <algorithm>
#include <stdlib.h>
#include "SmoothingMaker.h"

SmoothingMaker :: SmoothingMaker()
{
  m_type   = averagingSmoothingTypes;
  m_length =                       3;

  m_first_max_pos = -1;
  m_first_max_val =  0;

  m_total_max_pos = -1;
  m_total_max_val =  0;

  m_max_val       =  0;
  m_min_val       =  0;
}

SmoothingMaker :: ~SmoothingMaker()
{
}

void SmoothingMaker :: SetType(SmoothingTypes type)
{
  m_type = type;
}

void SmoothingMaker :: SetLength(int length)
{
  m_length = length;
}

int SmoothingMaker :: DoSmoothin(float * function, int size)
{
  int ret = -1;

  m_first_max_pos = -1;
  m_first_max_val =  0;

  m_total_max_pos = -1;
  m_total_max_val =  0;

  m_max_val       =  0;
  m_min_val       =  0;

  switch(m_type)
  {
    case noSmoothingTypes:
      ret = 0;
    break;

    case averagingSmoothingTypes:
      ret = DoAveragingSmoothing(function, size);
    break;

    case simpleWeighted050SmoothingTypes:
      ret = DoSimpleWeighted050Smoothing(function, size);
    break;

    case simpleWeighted075SmoothingTypes:
      ret = DoSimpleWeighted075Smoothing(function, size);
    break;

    case medianSmoothingTypes:
      ret = DoMedianSmoothing(function, size);
    break;
  }

  if (ret == 0)
  {
    FindFirstMax(function, size);
    FindTotalMax(function, size);
    FindMinMax(function, size);
  }

  return(ret);
}

int SmoothingMaker :: GetFirstMaxPosition(void)
{
  return(m_first_max_pos);
}

int SmoothingMaker :: GetTotalMaxPosition(void)
{
  return(m_total_max_pos);
}

float SmoothingMaker :: GetFirstMaxValue(void)
{
  return(m_first_max_val);
}

float SmoothingMaker :: GetTotalMaxValue(void)
{
  return(m_total_max_val);
}

float SmoothingMaker :: GetMaxValue(void)
{
  return(m_max_val);
}

float SmoothingMaker :: GetMinValue(void)
{
  return(m_min_val);
}

int SmoothingMaker :: DoAveragingSmoothing(float * function, int size)
{
  int     len_2 = m_length / 2;
  float * resultData = new float[size];
  memcpy(resultData, function, sizeof(float)*size);

  for (int i = 0; i < size; i++)
  {
    int startPos, stopPos;
    if (i < len_2) startPos = 0;
    else           startPos = i - len_2;

    stopPos = i + len_2;
    if (m_length&1) stopPos += 1;
    if (stopPos > size) stopPos = size;

    float avgSum = 0;
    for(int j = startPos; j < stopPos; j++)
      avgSum += function[j];
    avgSum /= float(stopPos - startPos);

    resultData[i] = avgSum;
  }

  memcpy(function, resultData, sizeof(float)*size);
  delete [] resultData;

  return(0);
}

int SmoothingMaker :: DoSimpleWeighted050Smoothing(float * function, int size)
{
  float * resultData = new float[size];
  memcpy(resultData, function, sizeof(float)*size);

  for (int step = 0; step < m_length; step++)
  {
    resultData[0]      = function[0];
    resultData[size-1] = function[size-1];

    for(int i = 1; i < size-1; i++)
      resultData[i] = 0.5f * function[i] + 0.25f*(function[i-1] + function[i+1]);

    memcpy(function, resultData, sizeof(float)*size);
  }

  delete [] resultData;

  return(0);
}

int SmoothingMaker :: DoSimpleWeighted075Smoothing(float * function, int size)
{
  float * resultData = new float[size];
  memcpy(resultData, function, sizeof(float)*size);

  for (int step = 0; step < m_length; step++)
  {
    resultData[0]      = function[0];
    resultData[size-1] = function[size-1];

    for(int i = 1; i < size-1; i++)
      resultData[i] = 0.75f * function[i] + 0.125f*(function[i-1] + function[i+1]);

    memcpy(function, resultData, sizeof(float)*size);
  }

  delete [] resultData;

  return(0);
}

int SmoothingMaker :: DoMedianSmoothing(float * function, int size)
{
  int     len_2 = m_length / 2;
  float * resultData = new float[size];
  memcpy(resultData, function, sizeof(float)*size);

  for (int i = 0; i < size; i++)
  {
    int startPos, stopPos, vec_size;
    if (i < len_2) startPos = 0;
    else           startPos = i - len_2;

    stopPos = i + len_2;
    if (m_length & 1) stopPos += 1;
    if (stopPos > size) stopPos = size;

    vec_size = stopPos - startPos;

    std::vector<float> med_vect;
    med_vect.resize(vec_size);

    for (int j = startPos, l = 0; j < stopPos; j++, l++)
      med_vect[l] = function[j];

    if (vec_size >= 3)
    {
      std::sort(med_vect.begin(), med_vect.end());

      if (vec_size&1) resultData[i] = med_vect[vec_size / 2];
      else            
      {
        vec_size /= 2;
        resultData[i] = 0.5f * (med_vect[vec_size - 1] + med_vect[vec_size]);
      }
    }
    else
    {
      resultData[i] = 0.5f * (med_vect[0] + med_vect[1]);
    }
  }

  memcpy(function, resultData, sizeof(float)*size);
  delete [] resultData;

  return(0);
}

void SmoothingMaker :: FindFirstMax(float * function, int size)
{
  m_first_max_pos = -1;
  m_first_max_val = function[0];

  for(int i = 1; i < size - 1; i++)
    if ((function[i] > function[i - 1]) && (function[i] > function[i + 1]))
    {
      m_first_max_pos = i;
      m_first_max_val = function[i];
      break;
    }
}

void SmoothingMaker :: FindTotalMax(float * function, int size)
{
  m_total_max_pos = 0;
  m_total_max_val = function[0];

  for (int i = 1; i < size; i++)
    if (function[i] > m_total_max_val)
    {
      m_total_max_pos = i;
      m_total_max_val = function[i];
    }
}

void SmoothingMaker :: FindMinMax(float* function, int size)
{
  m_max_val = m_min_val = function[0];

  for (int i = 1; i < size; i++)
  {
    if (function[i] < m_min_val) m_min_val = function[i];
    if (function[i] > m_max_val) m_max_val = function[i];
  }
}


#include "fftCommon.h"

float atanImplf(float x)
{
  return (((-0.076413f) * x + (-0.13167f)) * x + 1.0f) * x;
}

float atan2mf(float y, float x)
{
  if ((x == 0) && (y == 0)) return(0);
  if (y >= 0.0f)
  {
    if (x >= 0.0f)
    {
      if (x >= y)
      {
        if (x == 0) return(0);
        return atanImplf(y / x);
      }
      else
      {
        if (y == 0) return(0);
        return 0.5f * M_PI_flt - atanImplf(x / y);
      }
    }
    else
    {
      x = -x;
      if (x < y)
      {
        if (y == 0) return(0);
        return 0.5f * M_PI_flt + atanImplf(x / y);
      }
      else
      {
        if (x == 0) return(0);
        return M_PI_flt - atanImplf(y / x);
      }
    }
  }
  else
  {
    if (x <= 0.0f)
    {
      if (x <= y)
      {
        if (x == 0) return(0);
        return -M_PI_flt + atanImplf(y / x);
      }
      else
      {
        if (y == 0) return(0);
        return -0.5f*M_PI_flt - atanImplf(x / y);
      }
    }
    else
    {
      x = -x;
      if (x > y)
      {
        if (y == 0) return(0);
        return -0.5f*M_PI_flt + atanImplf(x / y);
      }
      else
      {
        if (x == 0) return(0);
        return -atanImplf(y / x);
      }
    }
  }
}

float CalcTheta(const complex_type & fp1, const complex_type &fp2)
{
  return(float(atan2mf(fp1.im * fp2.re - fp1.re * fp2.im, fp1.re * fp2.re + fp1.im * fp2.im)));
}

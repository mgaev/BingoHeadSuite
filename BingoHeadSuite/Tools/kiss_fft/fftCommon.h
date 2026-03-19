#ifndef COMPLEX_TYPE_STRUCT
#define COMPLEX_TYPE_STRUCT

#include <cmath>

struct complex_type {
	float re;
	float im;

  void Set(float _re, float _im) { re = _re; im = _im; }
  void RMult(float k) { re *= k; im *= k; }
  void MSet(float k, complex_type & fp) { re = k * fp.re; im = k * fp.im; }
  float pow2(void) { return(re * re + im * im); }
  float abs(void) { return(std::sqrtf(re * re + im * im)); }
  void Accumulation(complex_type & fp)
  {
    //re = 0.95f * re + 0.05f * fp.re;
    //im = 0.95f * im + 0.05f * fp.im;
    //re = 0.90f * re + 0.10f * fp.re;
    //im = 0.90f * im + 0.10f * fp.im;
    //re = 0.99f * re + 0.01f * fp.re;
    //im = 0.99f * im + 0.01f * fp.im;
    re = 0.98f * re + 0.01f * fp.re;
    im = 0.98f * im + 0.01f * fp.im;
  }

  void Mult(complex_type & fp1, complex_type & fp2)
  {
    re = fp1.re * fp2.re - fp1.im * fp2.im;
    im = fp1.re * fp2.im + fp2.re * fp1.im;
  }

  void Sum(complex_type & fp1, complex_type & fp2)
  {
    re = fp1.re + fp2.re;
    im = fp1.im + fp2.im;
  }

  void Add(complex_type& fp)
  {
    re += fp.re;
    im += fp.im;
  }

  void Sub(complex_type & fp1, complex_type & fp2)
  {
    re = fp1.re - fp2.re;
    im = fp1.im - fp2.im;
  }

  void Mul(complex_type & fp)
  {
    float tmp_re = re * fp.re - im * fp.im;
    float tmp_im = re * fp.im + fp.re * im;
    //
    re = tmp_re;
    im = tmp_im;
  }

  void Div(complex_type & fp)
  {
    float div = fp.re*fp.re + fp.im*fp.im;
    if (div > 0)
    {
      float tmp_re = (re * fp.re + im * fp.im) / div;
      float tmp_im = (im * fp.re - re * fp.im) / div;

      re = tmp_re;
      im = tmp_im;
    }
    else
    {
      re = 0.0f;//000001f;
      im = 0.0f;//000001f;
    }
  }
};

#ifndef M_PI_flt
#define M_PI_flt 3.14159265358979323846f
#endif

float atanImplf(float x);

float atan2mf(float y, float x);

float CalcTheta(const complex_type & fp1, const complex_type &fp2);

#endif // COMPLEX_TYPE_STRUCT

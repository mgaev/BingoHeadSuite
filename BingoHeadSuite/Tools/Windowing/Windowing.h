#ifndef Windowing_h
#define Windowing_h

enum TypeOfWindowFunction
{
  ewDefaultWindow,
  ewTriangleWindow,
  ewWelchWindow,
  ewHannWindow,
  ewHammingWindow,
  ewBlackmanWindow,
  ewNuttallWindow,
  ewBlackmanNuttallWindow,
  ewBlackmanHarrisWindow,
  ewFlattopWindow,
  ewUnknownWindow
};

class Windowing
{
public:
  Windowing();
 ~Windowing();

  int Create(int size, TypeOfWindowFunction type);

  int Create(int startPos, int stopPos, TypeOfWindowFunction type);

  float GetCoeff(int position);

  float * GetWindow(void);

  void SetHalfToOne(bool isFirst);

private:
  float                           * m_windowCoeff;
  int                               m_windowSize;
  TypeOfWindowFunction              m_windowType;
  int                               m_startPos;
  int                               m_stopPos;
};

#endif // Windowing_h

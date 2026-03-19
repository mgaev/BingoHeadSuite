#ifndef __Smoothing_Maker_h__
#define __Smoothing_Maker_h__

enum SmoothingTypes
{
  noSmoothingTypes,
  averagingSmoothingTypes,
  simpleWeighted050SmoothingTypes,
  simpleWeighted075SmoothingTypes,
  medianSmoothingTypes
};

class SmoothingMaker
{
public:
  SmoothingMaker();
 ~SmoothingMaker();

  void SetType(SmoothingTypes type);
  void SetLength(int length);

  int DoSmoothin(float * function, int size);

  int GetFirstMaxPosition(void);
  int GetTotalMaxPosition(void);

  float GetFirstMaxValue(void);
  float GetTotalMaxValue(void);

  float GetMaxValue(void);
  float GetMinValue(void);

private:
  int DoAveragingSmoothing(float * function, int size);
  int DoSimpleWeighted050Smoothing(float * function, int size);
  int DoSimpleWeighted075Smoothing(float * function, int size);
  int DoMedianSmoothing(float * function, int size);
  //
  void FindFirstMax(float * function, int size);
  void FindTotalMax(float * function, int size);
  void FindMinMax(float* function, int size);

private:
  SmoothingTypes m_type;
  int            m_length;

  int            m_first_max_pos;
  float          m_first_max_val;

  int            m_total_max_pos;
  float          m_total_max_val;

  float          m_max_val;
  float          m_min_val;
};

#endif // __Smoothing_Maker_h__

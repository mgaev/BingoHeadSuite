#pragma once

#include <QWidget>
#include <QVector>
#include <QPointF>

#include <vector>

#include "./Tools/kiss_fft/fftCommon.h"
#include "./Tools/kiss_fft/kiss_fft_std_cpx.h"
#include "./Tools/kiss_fft/kiss_fftr_std_cpx.h"

#define PLOT_LOG_EPSILON 0.00000000000001f

enum DisplayMode
{
  Display_Time = 0,
  Display_Waveform,
  Display_Amplitude,
  Display_Phase,
  Display_Stage
};

struct DeltaData
{
  float m_pow_l;
  float m_pow_r;
  float m_phases_delta;
};

class PlaybackPlotWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PlaybackPlotWidget(QWidget *parent = nullptr);
    ~PlaybackPlotWidget()
    {
      if (m_directFftr) free(m_directFftr);
      m_directFftr = nullptr;
    }

    void setMode(DisplayMode m);

    void setData(
      float * pLSamples,
      float * pRSamples,
      int samplesPosition);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void drawGrid(QPainter &p, const QRectF &r);
    void drawCurves(QPainter &p,
                    const QVector<QPointF> &left,
                    const QVector<QPointF> &right,
                    const QRectF &r);

private:
  DisplayMode m_mode = DisplayMode::Display_Time;
  QVector<QPointF> m_left;
  QVector<QPointF> m_right;
  QVector<DeltaData> m_delta;

  const int m_fft_size = 2048;
  const int m_spectrum_size = 1025;
  float m_l_samples[2048];
  float m_r_samples[2048];
  complex_type m_l_spectrum[1025];
  complex_type m_r_spectrum[1025];
  Kiss_fft::kiss_fftr_cfg   m_directFftr = nullptr;
};

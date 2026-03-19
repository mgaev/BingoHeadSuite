#include "PlaybackPlotWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

PlaybackPlotWidget::PlaybackPlotWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumHeight(120);

    m_left.resize(m_spectrum_size-1);
    m_right.resize(m_spectrum_size-1);
    m_delta.resize(m_spectrum_size-1);

    m_directFftr = Kiss_fft::kiss_fftr_alloc(m_fft_size, false, NULL, 0);
}

void PlaybackPlotWidget::setMode(DisplayMode m)
{
    if (m_mode == m) return;
    m_mode = m;
    update();
}

static void BuildUnwrappedPhases(QVector<QPointF> &phase_spectrum)
{
  QVector<QPointF> out_phase_spectrum = phase_spectrum;

  {
    float delta = phase_spectrum[0].y();
    delta = delta > M_PI ? delta - 2.0f * M_PI : (delta < -M_PI ? delta + 2.0f * M_PI : delta);
    out_phase_spectrum[0].setY(delta);
  }
  for (int si = 1; si < phase_spectrum.size(); si++)
  {
    float delta = phase_spectrum[si].y() - phase_spectrum[si - 1].y();
    delta = delta > M_PI ? delta - 2.0f * M_PI : (delta < -M_PI ? delta + 2.0f * M_PI : delta);
    out_phase_spectrum[si].setY(out_phase_spectrum[si - 1].y() + delta);
  }

  phase_spectrum = out_phase_spectrum;
}

void PlaybackPlotWidget::setData(
  float *pLSamples,
  float *pRSamples,
  int samplesPosition)
{
  static int counter = 0;
  counter++;
  if (counter < 32) return;
  counter = 0;

  // ----------------------------
  int pos = samplesPosition;
  for (int i = 0; i < m_fft_size; i++)
  {
    m_l_samples[i] = pLSamples[pos];
    m_r_samples[i] = pRSamples[pos];
    pos++;
    if (pos >= 2048) pos = 0;
  }

  Kiss_fft::kiss_fftr(m_directFftr, m_l_samples, m_l_spectrum);
  Kiss_fft::kiss_fftr(m_directFftr, m_r_samples, m_r_spectrum);

  switch (m_mode) {
  case DisplayMode::Display_Waveform: 
  {
    for (int pos = 0, i = 0; pos < m_spectrum_size - 1; pos++, i+=2)
    {
      float tmp = std::max(m_l_samples[i], m_l_samples[i + 1]);
      m_left[pos].setY(tmp);
      m_left[pos].setX(pos);

      tmp = std::max(m_r_samples[i], m_r_samples[i + 1]);
      m_right[pos].setY(tmp);
      m_right[pos].setX(pos);
    }
  }
  break;
  
  case DisplayMode::Display_Amplitude:
  {
    for (int pos = 0; pos < m_spectrum_size - 1; pos++)
    {
      float tmp = 20.0f * log10(m_l_spectrum[pos + 1].pow2() + PLOT_LOG_EPSILON);
      m_left[pos].setY(tmp);
      m_left[pos].setX(pos);

      tmp = 20.0f * log10(m_r_spectrum[pos + 1].pow2() + PLOT_LOG_EPSILON);
      m_right[pos].setY(tmp);
      m_right[pos].setX(pos);
    }
  }
  break;
  
  case DisplayMode::Display_Phase: 
  case DisplayMode::Display_Stage:
  {
    for (int pos = 0; pos < m_spectrum_size - 1; pos++)
    {
      double x = 0.5f * 48000 * float(pos+1) / float(m_spectrum_size - 1);
      double y_l = atan2(m_l_spectrum[pos + 1].im, m_l_spectrum[pos + 1].re);
      double y_r = atan2(m_r_spectrum[pos + 1].im, m_r_spectrum[pos + 1].re);
      m_left[pos].setY(y_l);
      m_left[pos].setX(x);
      //
      m_right[pos].setY(y_r);
      m_right[pos].setX(x);
    }
    BuildUnwrappedPhases(m_left);
    BuildUnwrappedPhases(m_right);

    for (int pos = 0; pos < m_spectrum_size - 1; pos++)
    {
      m_delta[pos].m_pow_l = m_left[pos].x() * m_left[pos].x() + m_left[pos].y() * m_left[pos].y();
      m_delta[pos].m_pow_r = m_right[pos].x() * m_right[pos].x() + m_right[pos].y() * m_right[pos].y();
      float delta = m_left[pos].y() - m_right[pos].y();
      while (delta > M_PI) delta = delta - 2.0f * M_PI;
      while (delta < -M_PI) delta = delta + 2.0f * M_PI;
      m_delta[pos].m_phases_delta = delta;
    }
  }
  break;
  }

  update();
}

void PlaybackPlotWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF r = rect().adjusted(8, 8, -8, -8);
    p.fillRect(r, palette().base());

    drawGrid(p, r);

    const QVector<QPointF> *L = &m_left;
    const QVector<QPointF> *R = &m_right;

    if (L && !L->isEmpty())
        drawCurves(p, *L, *R, r);
}

void PlaybackPlotWidget::drawGrid(QPainter &p, const QRectF &r)
{
    QPen grid(palette().mid().color());
    grid.setStyle(Qt::DotLine);
    p.setPen(grid);

    const int vLines = 8;
    const int hLines = 4;

    for (int i = 1; i < vLines; ++i) {
        const double x = r.left() + r.width() * i / double(vLines);
        p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
    }

    for (int j = 1; j < hLines; ++j) {
        const double y = r.top() + r.height() * j / double(hLines);
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
    }
}

static void drawOneCurve(QPainter &p,
                         const QVector<QPointF> &pts,
                         const QRectF &r,
                         const QColor &color)
{
    if (pts.size() < 2) return;

    double xmin = pts.first().x(), xmax = xmin;
    double ymin = pts.first().y(), ymax = ymin;

    for (const auto &pt : pts) {
        xmin = qMin(xmin, pt.x());
        xmax = qMax(xmax, pt.x());
        ymin = qMin(ymin, pt.y());
        ymax = qMax(ymax, pt.y());
    }
    if (qFuzzyCompare(xmin, xmax) || qFuzzyCompare(ymin, ymax))
        return;

    const double sx = r.width()  / (xmax - xmin);
    const double sy = r.height() / (ymax - ymin);

    QPainterPath path;
    for (int i = 0; i < pts.size(); ++i) {
        const double x = r.left() + (pts[i].x() - xmin) * sx;
        const double y = r.bottom() - (pts[i].y() - ymin) * sy;
        if (i == 0) path.moveTo(x, y);
        else        path.lineTo(x, y);
    }

    QPen pen(color);
    pen.setWidthF(1.2);
    p.setPen(pen);
    p.drawPath(path);
}

static inline float clampf(float x, float lo, float hi)
{
  return (x < lo) ? lo : (x > hi ? hi : x);
}

float EstimateAzimuth(float energyL, float energyR, float phaseDiffRad)
{
  const float eps = 1e-12f;

  // --- ILD: level difference ---
  float ildDb = 10.0f * log10f((energyR + eps) / (energyL + eps)); // R-L
  const float ILD_MAX_DB = 10.0f;
  float ildNorm = ildDb / ILD_MAX_DB;
  ildNorm = clampf(ildNorm, -M_PI, M_PI);

  // --- Phase diff > normalized direction cue ---
  //const float PHASE_MAX = float(M_PI) / 2.0f;
  //float phaseNorm = phaseDiffRad / PHASE_MAX;
  //phaseNorm = clampf(phaseNorm, -1.0f, 1.0f);

  // --- Combine cues ---
  const float W_PHASE = 0.7f;
  const float W_ILD = 0.3f;
  float dirNorm = W_PHASE * phaseDiffRad + W_ILD * ildNorm;
  dirNorm = clampf(dirNorm, -M_PI, M_PI);

  return dirNorm;
}

float PowAzimuth(float powL, float powR)
{
  float bal = (powL - powR) / (powL + powR + 1e-9f);
  return M_PI * bal;
}
static void drawRadialCurve(QPainter &p,
                         const QVector<DeltaData> &pts,
                         const QRectF &r,
                         const QColor &color)
{
    if (pts.size() < 2) return;

    const double rx = r.width() / 2;
    const double ry = r.height() / 2;

    const double cx = r.left() + rx;
    const double cy = r.top()  + ry;

    QPainterPath path;
    for (int i = 0; i < pts.size(); ++i) {
      double cur_rx = double(i) * rx / double(pts.size());
      double cur_ry = double(i) * ry / double(pts.size());

      const float azimute = pts[i].m_phases_delta + PowAzimuth(pts[i].m_pow_l, pts[i].m_pow_r);// EstimateAzimuth(pts[i].m_pow_l, pts[i].m_pow_r, pts[i].m_phases_delta);
      const double x = cx + cur_rx * cos(azimute - M_PI / 2.0);
      const double y = cy + cur_ry * sin(azimute - M_PI / 2.0);

      //const double x = cx + cur_rx * cos(pts[i].m_phases_delta - M_PI / 2.0);
      //const double y = cy + cur_ry * sin(pts[i].m_phases_delta - M_PI / 2.0);
      // -- DEBUG
      //const double x = cx + rx * cos(2 * M_PI * double(i) / double(pts.size()));
      //const double y = cy + ry * sin(2 * M_PI * double(i) / double(pts.size()));
      // -- DEBUG
      path.addEllipse(x, y, 1, 1);
    }

    QPen pen(color);
    pen.setWidthF(1.2);
    p.setPen(pen);
    p.drawPath(path);
}

void PlaybackPlotWidget::drawCurves(QPainter &p,
                                    const QVector<QPointF> &left,
                                    const QVector<QPointF> &right,
                                    const QRectF &r)
{
    const QColor cL("#56B4E9");
    const QColor cR("#E69F00");
    

    if (m_mode == DisplayMode::Display_Stage) {
      drawRadialCurve(p, m_delta, r, cR);
    }
    else {
      drawOneCurve(p, left,  r, cL);
      if (!right.isEmpty())
          drawOneCurve(p, right, r, cR);
    }
}

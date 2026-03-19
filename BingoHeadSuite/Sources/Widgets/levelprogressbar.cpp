#include "levelprogressbar.h"
#include <QPainter>
#include <QStyleOptionProgressBar>
#include <QtGlobal>       // qBound
#include <QPainterPath>

template<typename T>
inline const T &clampRef(const T &v, const T &lo, const T &hi) {
  return (v < lo) ? lo : (v > hi) ? hi : v;
}

LevelProgressBar::LevelProgressBar(QWidget* parent)
    : QProgressBar(parent)
{
    setTextVisible(false);
    setMinimum(0);
    setMaximum(100);
}

void LevelProgressBar::setLowThreshold(double v)  { m_low  = clampRef(v, 0.0, 1.0); if (m_high < m_low) m_high = m_low;  update(); }
void LevelProgressBar::setHighThreshold(double v) { m_high = clampRef(v, 0.0, 1.0); if (m_high < m_low) m_low  = m_high; update(); }

QColor LevelProgressBar::colorForValue(double t) const
{
    t = clampRef(t, 0.0, 1.0);
    if (t <= m_low) {
        double k = (m_low == 0.0) ? 0.0 : (t / m_low);
        return QColor::fromRgbF(
            m_lowColor.redF()  * (1.0 - k) + m_midColor.redF()  * k,
            m_lowColor.greenF()* (1.0 - k) + m_midColor.greenF()* k,
            m_lowColor.blueF() * (1.0 - k) + m_midColor.blueF() * k
        );
    } else if (t <= m_high) {
        double k = (m_high - m_low) == 0.0 ? 1.0 : ( (t - m_low) / (m_high - m_low) );
        return QColor::fromRgbF(
            m_midColor.redF()  * (1.0 - k) + m_midColor.redF()  * (1.0 - k) + m_highColor.redF()  * k,
            m_midColor.greenF()* (1.0 - k) + m_midColor.greenF()* (1.0 - k) + m_highColor.greenF()* k,
            m_midColor.blueF() * (1.0 - k) + m_midColor.blueF() * (1.0 - k) + m_highColor.blueF() * k
        );
    } else {
        return m_highColor;
    }
}

void LevelProgressBar::paintEvent(QPaintEvent *)
{
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing, true);

  QStyleOptionProgressBar opt;
  initStyleOption(&opt);

  QRectF barRect = rect().adjusted(1, 1, -1, -1);

  p.setPen(Qt::NoPen);
  p.setBrush(m_trackColor);
  p.drawRoundedRect(barRect, m_radius, m_radius);

  const double range = (maximum() - minimum()) > 0 ? (maximum() - minimum()) : 1;
  const double t = qBound(0.0, (value() - minimum()) / range, 1.0);

  QRectF chunkRect = barRect;
  if (opt.orientation == Qt::Horizontal) {
    const double w = barRect.width() * t;
    chunkRect.setRight(barRect.left() + w);
  }
  else {
    const double h = barRect.height() * t;
    chunkRect.setTop(barRect.bottom() - h);
  }

  if ((opt.orientation == Qt::Horizontal && chunkRect.width() <= 0.5) ||
    (opt.orientation == Qt::Vertical && chunkRect.height() <= 0.5))
    return;

  QLinearGradient grad;
  if (opt.orientation == Qt::Horizontal) {
    grad = QLinearGradient(barRect.left(), barRect.center().y(),
      barRect.right(), barRect.center().y());
  }
  else {
    grad = QLinearGradient(barRect.center().x(), barRect.bottom(),
      barRect.center().x(), barRect.top());
  }
  grad.setColorAt(0.0, m_lowColor);
  grad.setColorAt(0.25, m_midColor);
  grad.setColorAt(1.0, m_highColor);

  QPainterPath clipPath;
  clipPath.addRoundedRect(chunkRect, m_radius, m_radius);

  p.save();
  p.setClipPath(clipPath);
  p.setBrush(grad);
  p.drawRoundedRect(barRect, m_radius, m_radius);
  p.restore();

  if (isTextVisible()) {
    p.setPen(QColor(0, 255, 0));
    p.drawText(rect(), Qt::AlignCenter, text());
  }
}
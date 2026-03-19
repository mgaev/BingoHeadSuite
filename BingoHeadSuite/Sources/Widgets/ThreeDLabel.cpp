#include "ThreeDLabel.h"
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QFontMetricsF>

ThreeDLabel::ThreeDLabel(QWidget *p) : QWidget(p)
{
  QFont f = font(); f.setBold(true); f.setPointSize(28);
  QWidget::setFont(f);
  setAttribute(Qt::WA_TranslucentBackground, true);
}

void ThreeDLabel::setText(const QString &t) { if (m_text != t) { m_text = t; update(); } }
void ThreeDLabel::setBaseColor(const QColor &c) { m_base = c; update(); }

void ThreeDLabel::paintEvent(QPaintEvent *)
{
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing, true);
  p.setRenderHint(QPainter::TextAntialiasing, true);
  p.setFont(font());

  const QFontMetricsF fm(font());
  const QRectF R = rect();

  qreal totalW = 0.0;
  for (QChar ch : m_text) totalW += fm.horizontalAdvance(ch);

  qreal baselineY;
  if (m_align & Qt::AlignVCenter)      baselineY = R.center().y() + (fm.ascent() - fm.descent()) / 2.0;
  else if (m_align & Qt::AlignBottom)  baselineY = R.bottom() - fm.descent();
  else                                  baselineY = R.top() + fm.ascent();

  qreal x;
  if (m_align & Qt::AlignHCenter)      x = R.center().x() - totalW / 2.0;
  else if (m_align & Qt::AlignRight)   x = R.right() - totalW;
  else                                  x = R.left();

  const QColor core = m_base;
  const QColor edgeD = core.darker(170);
  const QColor edgeL = core.lighter(160);
  const QColor innerD = core.darker(135);
  const QColor spec = QColor(255, 255, 255, m_specA);
  const QColor shadow = QColor(0, 0, 0, m_shadowA);

  auto drawGlyph3D = [&](const QPainterPath &gp, const QRectF &gb)
    {
      for (int i = 3; i >= 1; --i) {
        QPainterPath sh = gp.translated(i * 0.8, i * 0.8);
        QColor c = shadow; c.setAlpha(int(shadow.alpha() * (0.45 * i / 3.0)));
        p.fillPath(sh, c);
      }

      const qreal minSide = qMin(gb.width(), gb.height());
      const qreal rimPx = qMax<qreal>(2.0, minSide * m_rimW);
      const qreal bevPx = qMax<qreal>(1.5, minSide * m_bevelW);

      {
        QPainterPathStroker s; s.setWidth(rimPx); s.setJoinStyle(Qt::RoundJoin);
        QPainterPath ring = s.createStroke(gp);

        QPointF c(gb.center().x(), gb.top() + gb.height() * 0.35);
        qreal   r = qMax(gb.width(), gb.height()) * 0.65;
        QRadialGradient g(c, r);
        g.setColorAt(0.00, edgeL);
        g.setColorAt(0.55, core.darker(120));
        g.setColorAt(1.00, edgeD);
        p.fillPath(ring, g);
      }

      {
        QPointF c(gb.center().x(), gb.top() + gb.height() * 0.40);
        qreal   r = qMax(gb.width(), gb.height()) * 0.85;
        QRadialGradient body(c, r);
        /*
        body.setColorAt(0.00, core.lighter(120));
        body.setColorAt(0.45, core);
        body.setColorAt(1.00, innerD);
        QLinearGradient body(gb.topLeft(), gb.bottomLeft());
        */
        body.setColorAt(0.0, core.lighter(120));
        body.setColorAt(0.25, core.lighter(105));
        body.setColorAt(0.50, core);
        body.setColorAt(0.75, core.darker(105));
        body.setColorAt(1.0, core.darker(120));
        p.fillPath(gp, body);
      }

      {
        QPainterPathStroker s; s.setWidth(bevPx); s.setJoinStyle(Qt::RoundJoin);
        QPainterPath ring = (s.createStroke(gp) & gp);

        QPointF lightDir(-1.0, -1.0);
        QPointF darkDir(1.0, 1.0);

        p.save();
        p.setClipPath(gp);
        QLinearGradient hl(gb.topLeft(), gb.center());
        QColor hl0 = QColor(255, 255, 255, m_highA);
        hl.setColorAt(0.00, hl0);
        hl.setColorAt(1.00, QColor(255, 255, 255, 0));
        p.fillPath(ring.translated(lightDir * 0.8), hl);
        p.restore();

        p.save();
        p.setClipPath(gp);
        QLinearGradient sh(gb.bottomRight(), gb.center());
        QColor sh0 = QColor(0, 0, 0, qMin(170, m_highA + 40));
        sh.setColorAt(0.00, sh0);
        sh.setColorAt(1.00, QColor(0, 0, 0, 0));
        p.fillPath(ring.translated(darkDir * 0.8), sh);
        p.restore();
      }

      {
        QRectF topCap = gb.adjusted(-gb.width() * 0.05,
          -gb.height() * 0.42,
          gb.width() * 0.05,
          -gb.height() * 0.12);
        QPainterPath clipTop; clipTop.addRect(QRectF(gb.left(), gb.top(),
          gb.width(), gb.height() * 0.42));
        p.save();
        p.setClipPath(clipTop, Qt::IntersectClip);
        QRadialGradient glare(topCap.center(), topCap.width() * 0.55);
        glare.setColorAt(0.0, spec);
        glare.setColorAt(1.0, QColor(255, 255, 255, 0));
        p.fillPath(gp, glare);
        p.restore();
      }

      QPen outline(QColor(0, 0, 0, 160), 1.0);
      outline.setJoinStyle(Qt::RoundJoin);
      p.strokePath(gp, outline);
    };

  for (int i = 0; i < m_text.size(); ++i)
  {
    const QChar ch = m_text.at(i);
    QPainterPath gp; gp.addText(QPointF(x, baselineY), font(), QString(ch));
    drawGlyph3D(gp, gp.boundingRect());
    x += fm.horizontalAdvance(ch);
  }
}

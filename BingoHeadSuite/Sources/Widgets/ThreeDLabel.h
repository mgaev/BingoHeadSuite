#pragma once
#include <QWidget>
#include <QColor>
#include <QFont>

class ThreeDLabel : public QWidget
{
  Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(QColor  baseColor READ baseColor WRITE setBaseColor)
    Q_PROPERTY(QFont   font READ font WRITE setFont)
    Q_PROPERTY(Qt::Alignment alignment READ alignment WRITE setAlignment)

    Q_PROPERTY(qreal rimWidthFactor    READ rimWidthFactor    WRITE setRimWidthFactor)
    Q_PROPERTY(qreal bevelWidthFactor  READ bevelWidthFactor  WRITE setBevelWidthFactor)
    Q_PROPERTY(int   shadowAlpha       READ shadowAlpha       WRITE setShadowAlpha)
    Q_PROPERTY(int   highlightAlpha    READ highlightAlpha    WRITE setHighlightAlpha)
    Q_PROPERTY(int   specularAlpha     READ specularAlpha     WRITE setSpecularAlpha)

public:
  explicit ThreeDLabel(QWidget *parent = nullptr);

protected:
  void mousePressEvent(QMouseEvent* event) override {
    emit clicked(event);
  }

signals:
  void clicked(QMouseEvent*);

public:
  void setText(const QString &t);
  QString text() const { return m_text; }

  void setBaseColor(const QColor &c);
  QColor baseColor() const { return m_base; }

  void setFont(const QFont &f) { QWidget::setFont(f); update(); }
  QFont font() const { return QWidget::font(); }

  void setAlignment(Qt::Alignment a) { m_align = a; update(); }
  Qt::Alignment alignment() const { return m_align; }

  qreal rimWidthFactor()   const { return m_rimW; }
  qreal bevelWidthFactor() const { return m_bevelW; }
  int   shadowAlpha()      const { return m_shadowA; }
  int   highlightAlpha()   const { return m_highA; }
  int   specularAlpha()    const { return m_specA; }

  void setRimWidthFactor(qreal v) { m_rimW = qBound<qreal>(0.0, v, 0.30); update(); }
  void setBevelWidthFactor(qreal v) { m_bevelW = qBound<qreal>(0.0, v, 0.20); update(); }
  void setShadowAlpha(int a) { m_shadowA = qBound(0, a, 255); update(); }
  void setHighlightAlpha(int a) { m_highA = qBound(0, a, 255); update(); }
  void setSpecularAlpha(int a) { m_specA = qBound(0, a, 255); update(); }

protected:
  void paintEvent(QPaintEvent *) override;

private:
  QString       m_text = QStringLiteral("00:00");
  QColor        m_base = QColor("#0ed145");
  Qt::Alignment m_align = Qt::AlignCenter;

  qreal m_rimW = 0.14;// 0.10;
  qreal m_bevelW = 0.12;//  0.08;
  int   m_shadowA = 110;
  int   m_highA = 170;// 120;
  int   m_specA = 220;// 180;
};

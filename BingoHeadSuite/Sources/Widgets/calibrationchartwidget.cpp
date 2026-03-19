#include "calibrationchartwidget.h"
#include "PlotSettingsDialog.h"
#include "Helpers/appsettings.h"

#include <QPainter>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QPainterPath>
#include <QtMath>
#include <QContextMenuEvent>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QDateTime>
#include <QTextStream>
#include <QFontMetrics>
#include <QFile>
#include <QLocale>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <limits>

static const QColor pal[] = {
  QColor("#56B4E9"), QColor("#E69F00"), QColor("#009E73"),
  QColor("#D55E00"), QColor("#CC79A7"), QColor("#F0E442"),
  QColor("#0072B2"), QColor("#999999")
};

static QColor pickColor(int i) {
  return pal[i % (int)(sizeof(pal) / sizeof(pal[0]))];
}

Qt::PenStyle GetPenStyleByCurveNumber(int number)
{
  if (number == 0) return Qt::PenStyle::SolidLine;
  if (number == 1) return Qt::PenStyle::DashLine;
  if (number == 2) return Qt::PenStyle::DotLine;
  if (number == 3) return Qt::PenStyle::DashDotLine;
  //if (number == 4) 
  return Qt::PenStyle::DashDotDotLine;
}

CalibrationChartWidget::CalibrationChartWidget(QWidget *parent)
  : QWidget(parent)
{
  setMinimumSize(300, 200);
  m_currentViewPort = QRectF(0, 0, 1, 1);
  m_baseViewPort = QRectF(0, 0, 1, 1);
}

void CalibrationChartWidget::clearAllSeries()
{
  m_series.clear();
  update();
}

void CalibrationChartWidget::setSeries(const QList<Series> &series)
{
  m_series = series;
  recomputeBaseViewportFromData();
  loadCurrentPlotState();
  update();
}

void CalibrationChartWidget::setSeries(const QMap<QString, QVector<QVector<QPointF>>> &map)
{
  QList<Series> list;
  list.reserve(map.size());
  int i = 0; 
  //int mapSize = map.size();
  for (auto it = map.constBegin(); it != map.constEnd(); ++it, ++i) 
  {
    int num_curves = it.value().size();
    //bool isIncColor = (mapSize == 1) && (num_curves > 2);
    for (int curve = 0; curve < num_curves; curve++)
    {
      Series s;
      s.name = it.key();
      s.points = it.value()[curve];
      s.color = pickColor(i); 
      //if (isIncColor) i++;
      s.style = GetPenStyleByCurveNumber(curve);
      s.visible = true;
      list.push_back(std::move(s));
    }
  }
  setSeries(list);
}

int CalibrationChartWidget::getNextColorId()
{
  if (m_series.size() == 0)
    return 0;

  int lastPos = m_series.size() - 1;
  QColor curColor = m_series[lastPos].color;

  for (int i = 0; i < (int)(sizeof(pal) / sizeof(pal[0])); i++)
    if (pal[i] == curColor)
      return(i+1);

  return 0;
}

void CalibrationChartWidget::appendSeries(const QMap<QString, QVector<QPointF>> &map)
{
  QList<Series> list = m_series;

  int i = getNextColorId();
  for (auto it = map.constBegin(); it != map.constEnd(); ++it, ++i) {
    Series s;
    s.name = it.key();
    s.style = Qt::PenStyle::SolidLine;

    if (s.name.endsWith("_r")) {
      const QString base = s.name.left(s.name.size() - 2);
      s.name = base;
    }
    else if (s.name.endsWith("_l")) {
      const QString base = s.name.left(s.name.size() - 2);
      s.name = base;
      s.style = Qt::PenStyle::DashLine;
    }

    s.name += " imp";

    s.points = it.value();
    s.color = pickColor(i);
    list.push_back(std::move(s));
  }
  setSeries(list);
}

void CalibrationChartWidget::resetViewIfEmptyRange()
{
  if (m_currentViewPort.width() <= 0 || m_currentViewPort.height() <= 0)
  {
    m_currentViewPort = QRectF(0, 0, 1, 1);
    update();
  }
}

void CalibrationChartWidget::setGraphType(GraphType type)
{
  QRectF defaultViewPort(0, 0, 1, 1);
  if (m_currentViewPort != defaultViewPort)
  {
    saveCurrentPlotState();
  }

  m_graphType = type;
  loadCurrentPlotState();
  update();
}

void CalibrationChartWidget::saveCurrentPlotState() 
{
  AppSettings s;

  s.setCalibrationPlotMinX(int(m_graphType), m_currentViewPort.left());
  s.setCalibrationPlotMaxX(int(m_graphType), m_currentViewPort.right());
  s.setCalibrationPlotMinY(int(m_graphType), m_currentViewPort.top());
  s.setCalibrationPlotMaxY(int(m_graphType), m_currentViewPort.bottom());
  s.setCalibrationPlotShowVerticalGrid(int(m_graphType), m_showVerticalGrid);
  s.setCalibrationPlotShowHorizontalGrid(int(m_graphType), m_showHorizontalGrid);
  s.setCalibrationPlotShowVerticalTick(int(m_graphType), m_showVerticalTick);
  s.setCalibrationPlotShowHorizontalTick(int(m_graphType), m_showHorizontalTick);
  s.setCalibrationPlotShowLegend(int(m_graphType), m_showLegend);
  s.setCalibrationPlotAntialias(int(m_graphType), m_antialias);

  s.save();
}

void CalibrationChartWidget::loadCurrentPlotState()
{
  AppSettings s;

  m_showVerticalGrid = s.calibrationPlotShowVerticalGrid(int(m_graphType));
  m_showHorizontalGrid = s.calibrationPlotShowHorizontalGrid(int(m_graphType));
  m_showVerticalTick = s.calibrationPlotShowVerticalTick(int(m_graphType));
  m_showHorizontalTick = s.calibrationPlotShowHorizontalTick(int(m_graphType));
  m_showLegend = s.calibrationPlotShowLegend(int(m_graphType));
  m_antialias = s.calibrationPlotAntialias(int(m_graphType));

  QRectF newViewPort(
    s.calibrationPlotMinX(int(m_graphType)),
    s.calibrationPlotMinY(int(m_graphType)),
    (s.calibrationPlotMaxX(int(m_graphType)) - s.calibrationPlotMinX(int(m_graphType))),
    (s.calibrationPlotMaxY(int(m_graphType)) - s.calibrationPlotMinY(int(m_graphType))));

  QRectF defaultViewPort(0, 0, 1, 1);
  if (newViewPort == defaultViewPort)
  {
    recomputeBaseViewportFromData();
    newViewPort = m_baseViewPort;
    m_currentViewPort = m_baseViewPort;
    saveCurrentPlotState();
  }

  setViewport(newViewPort);
}

void CalibrationChartWidget::recomputeBaseViewportFromData()
{
  if (m_series.isEmpty()) { resetViewIfEmptyRange(); return; }

  qreal minX = std::numeric_limits<qreal>::max();
  qreal maxX = -std::numeric_limits<qreal>::max();
  qreal minY = std::numeric_limits<qreal>::max();
  qreal maxY = -std::numeric_limits<qreal>::max();

  bool any = false;
  for (const auto &s : m_series) {
    if (s.points.isEmpty()) continue;
    any = true;
    for (const auto &p : s.points) {
      minX = qMin(minX, p.x()); maxX = qMax(maxX, p.x());
      minY = qMin(minY, p.y()); maxY = qMax(maxY, p.y());
    }
  }
  if (!any || !(minX < maxX) || !(minY < maxY)) {
    resetViewIfEmptyRange();
    return;
  }

  qreal dx = (maxX - minX) * 0.05;
  qreal dy = (maxY - minY) * 0.05;
  if ((minX - dx) <= 0)
  {
    dx = 0;
  }

  m_baseViewPort = QRectF(minX - dx, minY - dy, (maxX - minX) + 2 * dx, (maxY - minY) + 2 * dy);
}

void CalibrationChartWidget::paintEvent(QPaintEvent *)
{
  QPainter p(this);
  if (m_antialias) p.setRenderHint(QPainter::Antialiasing, true);
  p.fillRect(rect(), QColor(20, 20, 20));

  QRect plotRect = currentPlotRect();

  drawAxes(p, plotRect);

  p.save();
  p.setClipRect(plotRect);

  const qreal sx = plotRect.width() / m_currentViewPort.width();
  const qreal sy = -plotRect.height() / m_currentViewPort.height();
  const qreal tx = plotRect.left() - m_currentViewPort.left() * sx;
  const qreal ty = plotRect.bottom() - m_currentViewPort.top() * sy;

  p.translate(tx, ty);
  p.scale(sx, sy);

  for (const auto &s : m_series) {
    if (!s.visible || s.points.size() < 2) continue;

    QPainterPath path;
    path.moveTo(s.points[0]);
    for (int i = 1; i < s.points.size(); ++i)
      path.lineTo(s.points[i]);

    QPen pen(s.color, 2.0);
    pen.setCosmetic(true);
    pen.setStyle(s.style);
    p.setPen(pen);
    p.drawPath(path);
  }

  p.restore();

  drawLegend(p, plotRect);

  if (m_selecting) {
    const QRect r = selRectPx();
    if (!r.isNull()) {
      QPainterPath path;
      path.addRoundedRect(r, 6, 6);
      QPen pen(QColor(14, 209, 69)); // #0ed145
      pen.setWidth(2);
      if (m_antialias) p.setRenderHint(QPainter::Antialiasing, true);
      p.setPen(pen);
      p.setBrush(QColor(14, 209, 69, 60));
      p.drawPath(path);
    }
  }

}

/*
void CalibrationChartWidget::drawAxes(QPainter &p, const QRect &r)
{
  const QColor axis(120, 130, 130);
  const QColor grid(70, 70, 70);
  const int ticks = 6;
  const int tickLen = 6;
  QFontMetrics fm(font());

  p.setPen(axis);
  p.drawRect(r);
  if (m_showVerticalGrid)
  {
    for (int i = 0; i <= ticks; ++i) {
      const qreal t = qreal(i) / ticks;
      const int x = r.left() + t * r.width();
      const double xv = m_currentViewPort.left() + t * m_currentViewPort.width();

      p.setPen(grid);
      p.drawLine(QPoint(x, r.top()), QPoint(x, r.bottom()));

      if (m_showXTicks)
      {
        p.setPen(axis);
        p.drawLine(QPoint(x, r.bottom()), QPoint(x, r.bottom() + tickLen));

        QString lbl;
        switch (m_graphType) {
        case GraphType::Time:        lbl = QString::number(xv, 'f', (fabs(m_currentViewPort.width()) < 10 ? 2 : 0)); break;
        case GraphType::Frequency:   lbl = (xv >= 1000.0) ? QString::number(xv / 1000.0, 'f', 1) + "k" : QString::number(xv, 'f', 0); break;
        case GraphType::Phase:
        case GraphType::PhaseUnwrapped:
        case GraphType::Delay:       lbl = QString::number(xv, 'f', 2); break;
        }
        int tw = fm.horizontalAdvance(lbl);
        p.drawText(x - tw / 2, r.bottom() + tickLen + fm.ascent(), lbl);
      }
    }
  }

  QString xt;
  switch (m_graphType) {
  case GraphType::Time:           xt = tr("Time, s"); break;
  case GraphType::Frequency:      xt = tr("Frequency, Hz"); break;
  case GraphType::Phase:          xt = tr("Phase, rad"); break;
  case GraphType::PhaseUnwrapped: xt = tr("Phase (unwrapped), rad"); break;
  case GraphType::Delay:          xt = tr("Frequency, Hz"); break;
  }
  p.drawText(QRect(r.left(), r.bottom() + tickLen + fm.height(), r.width(), fm.height()),
    Qt::AlignHCenter | Qt::AlignTop, xt);

  if (m_showHorizontalGrid)
  {
    for (int i = 0; i <= ticks; ++i) {
      const qreal t = qreal(i) / ticks;
      const int y = r.bottom() - t * r.height();
      const double yv = m_currentViewPort.top() + t * m_currentViewPort.height();

      p.setPen(grid);
      p.drawLine(QPoint(r.left(), y), QPoint(r.right(), y));

      if (m_showYTicks)
      {
        p.setPen(axis);
        p.drawLine(QPoint(r.left() - tickLen, y), QPoint(r.left(), y));

        QString lbl;
        switch (m_graphType) {
        case GraphType::Time:           lbl = QString::number(yv, 'f', 2); break;
        case GraphType::Frequency:      lbl = QString::number(yv, 'f', 1); break;
        case GraphType::Phase:
        case GraphType::PhaseUnwrapped: lbl = QString::number(yv, 'f', 2); break;
        case GraphType::Delay:          lbl = QString::number(yv * 1000.0, 'f', 2) + " ms"; break;
        }
        int tw = fm.horizontalAdvance(lbl);
        p.drawText(r.left() - tickLen - 6 - tw, y + fm.ascent() / 2 - 2, lbl);
      }
    }
  }

  QString yt;
  switch (m_graphType) {
  case GraphType::Time:           yt = tr("Amplitude"); break;
  case GraphType::Frequency:      yt = tr("Amplitude, dB"); break;
  case GraphType::Phase:          yt = tr("Phase, rad"); break;
  case GraphType::PhaseUnwrapped: yt = tr("Phase (unwrapped), rad"); break;
  case GraphType::Delay:          yt = tr("Group delay, s"); break;
  }
  p.save();
  p.translate(20, r.center().y());
  p.rotate(-90);
  p.drawText(QRect(-r.height() / 2, -fm.height() / 2, r.height(), fm.height()),
    Qt::AlignCenter, yt);
  p.restore();
}
*/

void CalibrationChartWidget::drawAxes(QPainter &p, const QRect &r)
{
  if (m_antialias)
  {
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
  }

  const QColor axis(120, 130, 130);
  const QColor grid(70, 70, 70);
  const int    targetTicksX = 6;
  const int    targetTicksY = 6;
  const int    tickLen = 6;

  QRectF vp = m_currentViewPort;
  if (vp.left() < 0.0) {
    double dx = 0.0 - vp.left();
    vp.setLeft(0.0);
    vp.setRight(vp.right() + dx);
  }

  auto xToScreen = [&](double xv)->int {
    const double t = (xv - vp.left()) / vp.width();
    return r.left() + int(std::round(t * r.width()));
    };
  auto yToScreen = [&](double yv)->int {
    const double t = (yv - vp.top()) / vp.height();
    return r.bottom() - int(std::round(t * r.height()));
    };

  p.setPen(axis);
  p.drawRect(r);

  QVector<double> xticks;
  buildTicks(vp.left(), vp.right(), targetTicksX, xticks);

  QFontMetrics fm(p.font());
  for (double xv : xticks) {
    const int xs = xToScreen(xv);
    if (m_showVerticalGrid)
    {
      p.setPen(grid);
      p.drawLine(xs, r.top(), xs, r.bottom());
    }

    if (m_showVerticalTick)
    {
      QString lbl;
      switch (m_graphType) {
      case GraphType::Time:        lbl = QString::number(xv, 'f', (fabs(m_currentViewPort.width()) < 10 ? 4 : 0)); break;
      case GraphType::Frequency:
      case GraphType::Phase:
      case GraphType::PhaseUnwrapped:
      case GraphType::Delay_:
      case GraphType::TargetSpectrum:
      case GraphType::RawSpectrum:
      case GraphType::CalibratedSpectrum:
        lbl = (xv >= 1000.0) ? QString::number(xv / 1000.0, 'f', 1) + "k" : QString::number(xv, 'f', 0); break;
      }

      const int w = fm.horizontalAdvance(lbl);
      p.setPen(axis);
      p.drawLine(xs, r.bottom(), xs, r.bottom() + tickLen);
      p.drawText(xs - w / 2, r.bottom() + tickLen + fm.ascent(), lbl);
    }
  }

  QVector<double> yticks;
  buildTicks(vp.bottom(), vp.top(), targetTicksY, yticks);
  std::sort(yticks.begin(), yticks.end(), [](double a, double b) {return a > b; });

  for (double yv : yticks) {
    const int ys = yToScreen(yv);
    if (m_showHorizontalGrid)
    {
      p.setPen(grid);
      p.drawLine(r.left(), ys, r.right(), ys);
    }

    if (m_showHorizontalTick)
    {
      QString lbl;
      switch (m_graphType) {
      case GraphType::Time:           lbl = QString::number(yv, 'f', 2); break;
      case GraphType::Frequency:      lbl = QString::number(yv, 'f', 1); break;
      case GraphType::Phase:
      case GraphType::PhaseUnwrapped: lbl = QString::number(yv, 'f', 2); break;
      case GraphType::Delay_:          lbl = QString::number(yv * 1000.0, 'f', 2) + " ms"; break;
      case GraphType::TargetSpectrum:
      case GraphType::RawSpectrum:
      case GraphType::CalibratedSpectrum:     lbl = QString::number(yv, 'f', 1); break;
      }

      const int w = fm.horizontalAdvance(lbl);
      p.setPen(axis);
      p.drawLine(r.left() - tickLen, ys, r.left(), ys);
      p.drawText(r.left() - tickLen - 4 - w, ys + fm.ascent() / 2 - 2, lbl);
    }
  }

  p.setPen(axis);
  {
    QString sx;

    switch (m_graphType) {
    case GraphType::Time:           sx = tr("Time, s"); break;
    case GraphType::Frequency:      sx = tr("Frequency, Hz"); break;
    case GraphType::Phase:          sx = tr("Frequency, Hz"); break;
    case GraphType::PhaseUnwrapped: sx = tr("Frequency, Hz"); break;
    case GraphType::Delay_:          sx = tr("Frequency, Hz"); break;
    case GraphType::TargetSpectrum:      sx = tr("Frequency, Hz"); break;
    case GraphType::RawSpectrum:      sx = tr("Frequency, Hz"); break;
    case GraphType::CalibratedSpectrum:      sx = tr("Frequency, Hz"); break;
    }


    const int w = fm.horizontalAdvance(sx);
    p.drawText(r.center().x() - w / 2, r.bottom() + tickLen + fm.ascent() * 2, sx);
  }

  {
    QString sy;
    switch (m_graphType) {
    case GraphType::Time:           sy = tr("Amplitude"); break;
    case GraphType::Frequency:      sy = tr("Amplitude, dB"); break;
    case GraphType::Phase:          sy = tr("Phase, rad"); break;
    case GraphType::PhaseUnwrapped: sy = tr("Phase (unwrapped), rad"); break;
    case GraphType::Delay_:          sy = tr("Group delay, s"); break;
    case GraphType::TargetSpectrum:      sy = tr("Amplitude, dB"); break;
    case GraphType::RawSpectrum:      sy = tr("Amplitude, dB"); break;
    case GraphType::CalibratedSpectrum:      sy = tr("Amplitude, dB"); break;
    }

    p.save();
    p.translate(r.left() - tickLen - 40, r.center().y());
    p.rotate(-90);
    const int w = fm.horizontalAdvance(sy);
    p.drawText(-w / 2, -fm.descent(), sy);
    p.restore();
  }
}

double CalibrationChartWidget::niceStep(double range, int targetTicks)
{
  if (range <= 0 || targetTicks <= 0) return 1.0;
  const double raw = range / targetTicks;
  const double pow10 = std::pow(10.0, std::floor(std::log10(raw)));
  const double n = raw / pow10;
  double base;
  if (n < 1.5)      base = 1.0;
  else if (n < 3.5) base = 2.0;
  else if (n < 7.5) base = 5.0;
  else              base = 10.0;
  return base * pow10;
}

void CalibrationChartWidget::buildTicks(double vmin, double vmax, int targetTicks,
  QVector<double> &out)
{
  out.clear();
  if (vmax < vmin) std::swap(vmin, vmax);
  const double step = niceStep(vmax - vmin, targetTicks);
  const double start = std::ceil(vmin / step) * step;
  for (double v = start; v <= vmax + 1e-12; v += step)
    out.push_back(v);
}

void CalibrationChartWidget::drawLegend(QPainter &p, const QRect &r)
{
  if (!m_showLegend)
    return;

  QFontMetrics fm(font());
  int sw = 12, pad = 6;
  int rowH = qMax(fm.height(), sw) + 2;
  int textW = 0, rows = 0;
  for (const auto &s : m_series) {
    if (!s.visible) continue;
    textW = qMax(textW, fm.horizontalAdvance(s.name));
    ++rows;
  }
  if (!rows) return;

  int boxW = pad + sw + 6 + textW + pad;
  int boxH = pad + rows * rowH + pad;

  QRect box(r.right() - boxW - 12, r.top() + 12, boxW, boxH);
  QPainterPath path; path.addRoundedRect(box, 6, 6);
  p.fillPath(path, QColor(0, 0, 0, 120));
  p.setPen(QColor(80, 80, 80));
  p.drawPath(path);

  int y = box.top() + pad;
  for (const auto &s : m_series) {
    if (!s.visible) continue;
    if (s.style == Qt::PenStyle::DashLine) continue;

    QRect swr(box.left() + pad, y + (rowH - sw) / 2, sw, sw);
    p.fillRect(swr, s.color);
    p.setPen(Qt::black); p.drawRect(swr);
    p.setPen(Qt::white);
    p.drawText(swr.right() + 6, y + fm.ascent() + (rowH - fm.height()) / 2, s.name);
    y += rowH;
  }
}

void CalibrationChartWidget::wheelEvent(QWheelEvent *e)
{
  const QRectF plotRect = QRectF(rect()).adjusted(60, 20, -20, -60);
  const QPointF pos = e->position();
  if (!plotRect.contains(pos)) return;

  const qreal scale = (e->angleDelta().y() > 0) ? 0.9 : 1.1;

  const qreal sx = (pos.x() - plotRect.left()) / plotRect.width();
  const qreal sy = 1.0 - (pos.y() - plotRect.top()) / plotRect.height();

  const qreal cx = m_currentViewPort.left() + sx * m_currentViewPort.width();
  const qreal cy = m_currentViewPort.top() + sy * m_currentViewPort.height();

  const qreal minX = cx - (cx - m_currentViewPort.left()) * scale;
  m_currentViewPort = QRectF(
    minX < 0 ? 0 : minX,
    cy - (cy - m_currentViewPort.top()) * scale,
    m_currentViewPort.width() * scale,
    m_currentViewPort.height() * scale
  );
  update();
}

QRect CalibrationChartWidget::currentPlotRect() const
{
  return rect().adjusted(60, 20, -20, -60);
}

QPointF CalibrationChartWidget::screenToData(const QPoint &p) const
{
  const QRect pr = currentPlotRect();
  if (pr.width() <= 0 || pr.height() <= 0 || m_currentViewPort.width() <= 0 || m_currentViewPort.height() <= 0)
    return QPointF(0, 0);

  const qreal sx_inv = m_currentViewPort.width() / pr.width();
  const qreal sy_inv = m_currentViewPort.height() / pr.height();

  const qreal x = (p.x() - pr.left()) * sx_inv + m_currentViewPort.left();
  const qreal y = (pr.bottom() - p.y()) * sy_inv + m_currentViewPort.top();

  return QPointF(x, y);
}

void CalibrationChartWidget::setViewport(const QRectF &vp)
{
  m_currentViewPort = vp;
  //
  if (m_currentViewPort.x() < 0)
    m_currentViewPort.setX(0);
  //
  resetViewIfEmptyRange();
  update();
}

QRect CalibrationChartWidget::selRectPx() const
{
  QRect r = QRect(m_selStart, m_selEnd).normalized();
  if (r.width() < 5 || r.height() < 5) return QRect();
  r = r.intersected(currentPlotRect());
  if (r.width() < 5 || r.height() < 5) return QRect();
  return r;
}

void CalibrationChartWidget::mousePressEvent(QMouseEvent *e)
{
  if (e->button() == Qt::LeftButton) {
    m_selecting = true;
    m_selStart = m_selEnd = e->pos();
    update();
    return;
  }
  QWidget::mousePressEvent(e);
}

void CalibrationChartWidget::mouseMoveEvent(QMouseEvent *e)
{
  if (m_selecting) {
    m_selEnd = e->pos();
    update();
    return;
  }
  QWidget::mouseMoveEvent(e);
}

void CalibrationChartWidget::mouseReleaseEvent(QMouseEvent *e)
{
  if (m_selecting && e->button() == Qt::LeftButton) {
    m_selEnd = e->pos();
    const QRect r = selRectPx();
    m_selecting = false;
    update();

    if (!r.isNull()) {
      const QPointF d0 = screenToData(r.topLeft());
      const QPointF d1 = screenToData(r.bottomRight());

      const qreal minX = std::min(d0.x(), d1.x());
      const qreal maxX = std::max(d0.x(), d1.x());
      const qreal minY = std::min(d0.y(), d1.y());
      const qreal maxY = std::max(d0.y(), d1.y());

      const qreal dx = (maxX - minX) * 0.05;
      const qreal dy = (maxY - minY) * 0.05;

      QRectF newVp(minX - dx, minY - dy,
        (maxX - minX) + 2 * dx,
        (maxY - minY) + 2 * dy);

      if (newVp.width() > 0 && newVp.height() > 0)
        setViewport(newVp);
    }
    return;
  }
  QWidget::mouseReleaseEvent(e);
}

void CalibrationChartWidget::contextMenuEvent(QContextMenuEvent *e)
{
  QMenu menu(this);

  menu.setStyleSheet(R"(
        QMenu {
            background-color: #111111;
            color: #0ed145;
            border: 1px solid #0ed145;
        }
        QMenu::item {
            padding: 4px 24px 4px 24px;
        }
        QMenu::item:selected {
            background-color: #222222;
        }
        QMenu::separator {
            height: 1px;
            background-color: #0ed145;
            border: 1px solid #0ed145;
        }
    )");

  QAction *aPng = menu.addAction(tr("Export image (PNG)"));
  QObject::connect(aPng, &QAction::triggered, this, &CalibrationChartWidget::onExportImage);

  menu.addSeparator();

  QMenu *expData = menu.addMenu(tr("Export data"));
  QAction *aExportCsv = expData->addAction(tr("CSV"));
  QAction *aExportJson = expData->addAction(tr("JSON"));
  QObject::connect(aExportCsv, &QAction::triggered, this, &CalibrationChartWidget::onExportDataCsv);
  QObject::connect(aExportJson, &QAction::triggered, this, &CalibrationChartWidget::onExportDataJson);

  QMenu *impData = menu.addMenu(tr("Import data"));
  QAction *aImportCsv = impData->addAction(tr("CSV"));
  QAction *aImportJson = impData->addAction(tr("JSON"));
  QObject::connect(aImportCsv, &QAction::triggered, this, &CalibrationChartWidget::onImportDataCsv);
  QObject::connect(aImportJson, &QAction::triggered, this, &CalibrationChartWidget::onImportDataJson);

  menu.addSeparator();

  QAction *aReset = menu.addAction(tr("Reset zoom"));
  QObject::connect(aReset, &QAction::triggered, this, &CalibrationChartWidget::onResetZoom);

  menu.addSeparator();

  QAction *aPlotSettings = menu.addAction(tr("Plot Settings"));
  QObject::connect(aPlotSettings, &QAction::triggered, this, &CalibrationChartWidget::onPlotSettings);

  menu.exec(e->globalPos());
}

void CalibrationChartWidget::onExportImage()
{
  const QString fn = QFileDialog::getSaveFileName(
    this, tr("Save PNG"),
    m_lastDir + "/chart_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".png",
    tr("PNG Image (*.png)")
  );
  if (fn.isEmpty()) return;
  m_lastDir = QFileInfo(fn).absolutePath();
  if (!saveAsPng(fn)) {
    QMessageBox::warning(this, tr("Export"), tr("Failed to save PNG."));
  }
}

void CalibrationChartWidget::onExportDataCsv()
{
  QString filePath = QFileDialog::getSaveFileName(
    this,
    tr("Export chart data"),
    QString(),
    tr("CSV file (*.csv)")
  );
  
  if (filePath.isEmpty()) return;

  exportCsv(filePath);
}

void CalibrationChartWidget::onExportDataJson()
{
  QString filePath = QFileDialog::getSaveFileName(
    this,
    tr("Export chart data"),
    QString(),
    tr("JSON file (*.json)")
  );

  if (filePath.isEmpty()) return;

  exportJson(filePath);
}

void CalibrationChartWidget::onImportDataCsv()
{
  QString filePath = QFileDialog::getOpenFileName(
    this,
    tr("Import chart data"),
    QString(),
    tr("CSV file (*.csv)")
  );

  if (filePath.isEmpty()) return;

  importCsv(filePath);
}

void CalibrationChartWidget::onImportDataJson()
{
  QString filePath = QFileDialog::getOpenFileName(
    this,
    tr("Import chart data"),
    QString(),
    tr("JSON file (*.json)")
  );

  if (filePath.isEmpty()) return;

  importJson(filePath);
}

void CalibrationChartWidget::onResetZoom()
{
  recomputeBaseViewportFromData();
  setViewport(m_baseViewPort);
  saveCurrentPlotState();
}

void CalibrationChartWidget::onPlotSettings()
{
  PlotSettingsDialog dlg(this);

  PlotSettings ps;
  ps.autoX = (m_currentViewPort.left() == m_baseViewPort.left()) && (m_currentViewPort.right() == m_baseViewPort.right());
  ps.autoY = (m_currentViewPort.top()  == m_baseViewPort.top())  && (m_currentViewPort.bottom() == m_baseViewPort.bottom());

  ps.showVerticalGrid_ = m_showVerticalGrid;
  ps.showHorizontalGrid_ = m_showHorizontalGrid;
  ps.showVerticalTick = m_showVerticalTick;
  ps.showHorizontalTick = m_showHorizontalTick;
  ps.showLegend = m_showLegend;
  ps.antialias = m_antialias;

  ps.minXcurrent = m_currentViewPort.left();  ps.maxXcurrent = m_currentViewPort.right();
  ps.minYcurrent = m_currentViewPort.top();   ps.maxYcurrent = m_currentViewPort.bottom();
  ps.minXauto    = m_baseViewPort.left();     ps.maxXauto = m_baseViewPort.right();
  ps.minYauto    = m_baseViewPort.top();      ps.maxYauto = m_baseViewPort.bottom();
  dlg.setFrom(ps);

  if (dlg.exec() == QDialog::Accepted) {
    auto s = dlg.get();

    m_showVerticalGrid = s.showVerticalGrid_;
    m_showHorizontalGrid = s.showHorizontalGrid_;
    m_showVerticalTick = s.showVerticalTick;
    m_showHorizontalTick = s.showHorizontalTick;
    m_showLegend = s.showLegend;
    m_antialias = s.antialias;

    QRectF newViewPort(s.minXcurrent, s.minYcurrent, (s.maxXcurrent - s.minXcurrent), (s.maxYcurrent - s.minYcurrent));
    setViewport(newViewPort);
  }
}

bool CalibrationChartWidget::saveAsPng(const QString &path) const
{
  const qreal dpr = devicePixelRatioF();
  QPixmap pm(size() * dpr);
  pm.setDevicePixelRatio(dpr);
  pm.fill(Qt::transparent);

  QPainter p(&pm);
  if (m_antialias) p.setRenderHint(QPainter::Antialiasing, true);
  const_cast<CalibrationChartWidget *>(this)->render(&p);
  p.end();
  return pm.save(path, "PNG");
}

bool CalibrationChartWidget::exportCsv(const QString &filePath) const
{
  QFile f(filePath);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    return false;

  if (m_series.isEmpty()) { f.close(); return true; }

  QStringList headers;
  for (auto it = m_series.constBegin(); it != m_series.constEnd(); ++it) {
    auto next = it;
    next++;
    if (next != m_series.constEnd())
    {
      if (next->style == Qt::PenStyle::DashLine)
      {
        headers << (it->name + "_l" + "_x") << (it->name + "_l" + "_y");
        headers << (it->name + "_r" + "_x") << (it->name + "_r" + "_y");
        it = next;
      }
      else
      {
        headers << (it->name + "_x") << (it->name + "_y");
      }
    }
    else
    {
      headers << (it->name + "_x") << (it->name + "_y");
    }
  }

  QTextStream ts(&f);
  ts.setCodec("UTF-8");
  ts << headers.join(',') << '\n';

  int maxRows = 0;
  for (const auto &v : m_series) maxRows = qMax(maxRows, v.points.size());

  const QLocale c = QLocale::c();
  for (int row = 0; row < maxRows; ++row) {
    QStringList cols;
    for (auto it = m_series.constBegin(); it != m_series.constEnd(); ++it) {
      const auto &v = it->points;
      if (row < v.size()) {
        cols << c.toString(v[row].x()) << c.toString(v[row].y());
      }
      else {
        cols << "" << "";
      }
    }
    ts << cols.join(',') << '\n';
  }

  f.close();
  return true;
}

bool CalibrationChartWidget::importCsv(const QString &filePath)
{
  QFile f(filePath);
  if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
    return false;

  QTextStream ts(&f);
  ts.setCodec("UTF-8");
  const QLocale c = QLocale::c();

  if (ts.atEnd()) { f.close(); return false; }
  const QStringList headers = ts.readLine().split(',', Qt::KeepEmptyParts);

  struct ColPair { int ix = -1; int iy = -1; };
  QMap<QString, ColPair> cols;
  for (int i = 0; i < headers.size(); ++i) {
    const QString h = headers[i].trimmed();
    if (h.endsWith("_x")) {
      const QString base = h.left(h.size() - 2);
      cols[base].ix = i;
    }
    else if (h.endsWith("_y")) {
      const QString base = h.left(h.size() - 2);
      cols[base].iy = i;
    }
  }

  QMap<QString, QVector<QPointF>> map;
  for (auto it = cols.constBegin(); it != cols.constEnd(); ++it) {
    if (it.value().ix >= 0 && it.value().iy >= 0)
      map.insert(it.key(), {});
  }
  if (map.isEmpty()) { f.close(); return false; }

  while (!ts.atEnd()) {
    const QStringList parts = ts.readLine().split(',', Qt::KeepEmptyParts);
    for (auto it = cols.constBegin(); it != cols.constEnd(); ++it) {
      const auto pair = it.value();
      if (pair.ix < 0 || pair.iy < 0) continue;
      if (pair.ix >= parts.size() || pair.iy >= parts.size()) continue;

      bool okx = false, oky = false;
      const double x = c.toDouble(parts[pair.ix], &okx);
      const double y = c.toDouble(parts[pair.iy], &oky);
      if (okx && oky) map[it.key()].push_back(QPointF(x, y));
    }
  }

  f.close();
  appendSeries(map);
  return true;
}

bool CalibrationChartWidget::exportJson(const QString &filePath) const
{
  QJsonObject root;

  root["graphType"] = int(m_graphType);

  QJsonArray arrSeries;
  for (auto it = m_series.constBegin(); it != m_series.constEnd(); ++it) {
    QJsonObject s;
    s["name"] = it->name;
    QJsonArray pts;
    for (const QPointF &p : it->points) {
      QJsonArray pt; pt.append(p.x()); pt.append(p.y());
      pts.append(pt);
    }
    s["points"] = pts;
    arrSeries.append(s);
  }
  root["series"] = arrSeries;

  QJsonDocument doc(root);
  QFile f(filePath);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
  f.write(doc.toJson(QJsonDocument::Indented));
  f.close();
  return true;
}

bool CalibrationChartWidget::importJson(const QString &filePath)
{
  QFile f(filePath);
  if (!f.open(QIODevice::ReadOnly)) return false;
  const QByteArray data = f.readAll();
  f.close();

  QJsonParseError pe;
  const QJsonDocument doc = QJsonDocument::fromJson(data, &pe);
  if (pe.error != QJsonParseError::NoError || !doc.isObject()) return false;

  const QJsonObject root = doc.object();
  const QJsonArray series = root.value("series").toArray();
  if (series.isEmpty()) return false;

  QMap<QString, QVector<QPointF>> map;
  for (const QJsonValue &v : series) {
    const QJsonObject s = v.toObject();
    const QString name = s.value("name").toString();
    if (name.isEmpty()) continue;
    QVector<QPointF> pts;
    const QJsonArray a = s.value("points").toArray();
    pts.reserve(a.size());
    for (const QJsonValue &pv : a) {
      const QJsonArray xy = pv.toArray();
      if (xy.size() != 2) continue;
      pts.push_back(QPointF(xy.at(0).toDouble(), xy.at(1).toDouble()));
    }
    map.insert(name, std::move(pts));
  }

  appendSeries(map);
  return true;
}

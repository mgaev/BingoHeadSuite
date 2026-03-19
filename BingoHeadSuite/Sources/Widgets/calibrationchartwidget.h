#pragma once
#include <QWidget>
#include <QList>
#include <QPointF>
#include <QColor>
#include <QMap>
#include <QMenu>
#include <QPointer>

class CalibrationChartWidget : public QWidget
{
  Q_OBJECT
public:
  explicit CalibrationChartWidget(QWidget *parent = nullptr);

  enum class GraphType {
    Time,
    Frequency,
    Phase,
    PhaseUnwrapped,
    Delay_,
    TargetSpectrum,
    RawSpectrum,
    CalibratedSpectrum
  };

  struct Series {
    QString name;
    QVector<QPointF> points;
    QColor color;
    Qt::PenStyle style;
    bool visible = true;
  };

  void clearAllSeries();
  void setSeries(const QList<Series> &series);
  void setSeries(const QMap<QString, QVector<QVector<QPointF>>> &map);
  int getNextColorId();
  void appendSeries(const QMap<QString, QVector<QPointF>> &map);
  void resetViewIfEmptyRange();

  void setGraphType(GraphType type);
  GraphType graphType() const { return m_graphType; }

  void saveCurrentPlotState();
private:
  void loadCurrentPlotState();

protected:
  void paintEvent(QPaintEvent *event) override;
  void wheelEvent(QWheelEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;
  void contextMenuEvent(QContextMenuEvent *e) override;

private slots:
  void onExportImage();
  void onExportDataCsv();
  void onExportDataJson();
  void onImportDataCsv();
  void onImportDataJson();
  void onResetZoom();
  void onPlotSettings();

private:
  void recomputeBaseViewportFromData();

  void drawAxes(QPainter &painter, const QRect &rect);
  void drawLegend(QPainter &painter, const QRect &rect);

  QRect selRectPx() const;

  QRect currentPlotRect() const;
  QPointF screenToData(const QPoint &p) const;

  void setViewport(const QRectF &vp);

  bool saveAsPng(const QString &path) const;
  bool exportCsv(const QString &filePath) const;
  bool importCsv(const QString &filePath);
  bool exportJson(const QString &filePath) const;
  bool importJson(const QString &filePath);

  double niceStep(double range, int targetTicks);
  void   buildTicks(double vmin, double vmax, int targetTicks, QVector<double> &out);

private:
  QList<Series> m_series;
  QRectF m_currentViewPort;
  QRectF m_baseViewPort;

  GraphType m_graphType = GraphType::Time;

  QPoint m_lastMousePos;
  bool m_panning = false;

  bool   m_selecting = false;
  QPoint m_selStart;
  QPoint m_selEnd;

  bool     m_showVerticalGrid = true;
  bool     m_showHorizontalGrid = true;
  bool     m_showVerticalTick = true;
  bool     m_showHorizontalTick = true;
  bool     m_showLegend = true;
  bool     m_antialias = true;

  mutable QString m_lastDir;
};

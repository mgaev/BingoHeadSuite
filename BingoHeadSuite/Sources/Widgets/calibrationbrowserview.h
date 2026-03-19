#pragma once
#include <QWidget>
#include "Helpers/appsettings.h"
#include "Helpers/CalibrationTypes.h"
#include "Helpers/CalibrationIndex.h"

#include "calibrationchartwidget.h"
#include "calibrationdetailspanel.h"

class QListWidgetItem; 

namespace Ui { class CalibrationBrowserView; }

class CalibrationBrowserView : public QWidget {
    Q_OBJECT
public:
    explicit CalibrationBrowserView(QWidget* parent=nullptr);
private slots:
    void onGraphTypeChanged(int idx);
    void onCalibrationItemChanged(QListWidgetItem* item);
    void onCalibrationCurrentChanged(int row);
    void onMinimize();
    void onClose();
private:
    void refreshCalibrationList();
    void updateDetailsFromRow(int row);
    void updateChartSeries();

private:
  void BuildAmplitudeSpectrumCurves(
      QMap<QString, QVector<QVector<QPointF>>> &series,
      CalibrationProfile &profile);

  void BuildUnwrappedPhases(QVector<QPointF> &phase_spectrum);

  void BuildPhaseSpectrumCurves(
    QMap<QString, QVector<QVector<QPointF>>> &series,
    bool isWrapped,
    CalibrationProfile &profile);

  QVector<QPointF> BuildDelayResponse(
    QVector<QPointF> phase_spectrum,
    float sample_rate,
    int fft_size);

  void BuildDelaySpectrumCurves(
    QMap<QString, QVector<QVector<QPointF>>> &series,
    CalibrationProfile &profile);

  void BuildImpulseResponseCurves(
    QMap<QString, QVector<QVector<QPointF>>> &series,
    CalibrationProfile &profile);

  void BuildTargetSpectrumCurves(
    QMap<QString, QVector<QVector<QPointF>>> &series,
    CalibrationProfile &profile);

  void BuildRawSpectrumCurves(
    QMap<QString, QVector<QVector<QPointF>>> &series,
    CalibrationProfile &profile);

  void BuildCalibratedSpectrumCurves(
    QMap<QString, QVector<QVector<QPointF>>> &series,
    CalibrationProfile &profile);


protected:
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;

private:
  Ui::CalibrationBrowserView *ui;
  QPoint m_dragPos;

  CalibrationIndex m_calibrationIndex;
};

#include <QListWidget>
#include <QListWidgetItem>
#include <QComboBox>
#include <QVariantMap>
#include <QLabel>
#include <QToolButton>
#include "ui_CalibrationBrowserView.h"
#include <QtMath>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>

#include "CalibrationBrowserView.h"

#include "../Tools/kiss_fft/fftCommon.h"
#include "../Tools/kiss_fft/kiss_fft_std_cpx.h"
#include "../Tools/kiss_fft/kiss_fftr_std_cpx.h"

#define PLOT_LOG_EPSILON 0.00000000000001f

CalibrationBrowserView::CalibrationBrowserView(QWidget* parent) : 
  QWidget(parent), 
  ui(new Ui::CalibrationBrowserView)
{
  AppSettings s;

  ui->setupUi(this);
  setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
  setAttribute(Qt::WA_DeleteOnClose);

  //auto *shadow = new QGraphicsDropShadowEffect(this);
  //shadow->setBlurRadius(24);
  //shadow->setOffset(0, 4);
  //shadow->setColor(QColor(20, 255, 20, 80));// QColor(0, 0, 0, 160));
  //ui->frameRoot->setGraphicsEffect(shadow);

  ui->graphTypeCombo->addItem("Time", Time_GraphType);
  ui->graphTypeCombo->addItem("Amplitude (dB)", AmplitudeSpectrum_GraphType);
  ui->graphTypeCombo->addItem("Phase (wrapped)", WrappedPhase_GraphType);
  ui->graphTypeCombo->addItem("Phase (unwrapped)", UnwrappedPhase_GraphType);
  ui->graphTypeCombo->addItem("Delay (group)", GroupDelay_GraphType_);
  ui->graphTypeCombo->addItem("Target Spectrum (dB)", TargetSpectrum_GraphType);
  ui->graphTypeCombo->addItem("Raw Spectrum (dB)", RawSpectrum_GraphType);
  ui->graphTypeCombo->addItem("Calibrated Spectrum (dB)", CalibratedSpectrum_GraphType);

  ui->graphTypeCombo->setCurrentIndex(s.calibrationPlotGraphType());



    connect(ui->graphTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CalibrationBrowserView::onGraphTypeChanged);
    connect(ui->listCalibrations, &QListWidget::itemChanged, this, &CalibrationBrowserView::onCalibrationItemChanged);
    connect(ui->listCalibrations, &QListWidget::currentRowChanged, this, &CalibrationBrowserView::onCalibrationCurrentChanged);

    connect(ui->btnMin,  &QToolButton::clicked, this, &CalibrationBrowserView::onMinimize);
    connect(ui->btnClose,&QToolButton::clicked, this, &CalibrationBrowserView::onClose);

    m_calibrationIndex.setFolder(s.calibrationFolder());

    refreshCalibrationList();
    if (ui->listCalibrations->count()>0) ui->listCalibrations->setCurrentRow(0);
    onGraphTypeChanged(ui->graphTypeCombo->currentIndex());
    updateChartSeries();
}

void CalibrationBrowserView::onMinimize(){ window()->showMinimized(); }
void CalibrationBrowserView::onClose()
{ 
  ui->chartWidget->saveCurrentPlotState();
  close(); 
}

void CalibrationBrowserView::refreshCalibrationList() {
  for (const auto &s : m_calibrationIndex.items()) {
    const QString txt = QString("[%1] %2  (%3, %4 Hz)")
      .arg(s.timestamp, s.name, s.dutMode, QString::number(s.sampleRate));

    auto *it = new QListWidgetItem(txt);
    it->setFlags(it->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable | Qt::ItemIsEnabled);
    it->setCheckState(s.isChecked ? Qt::Checked : Qt::Unchecked);
    ui->listCalibrations->addItem(it);
  }
}

void CalibrationBrowserView::onGraphTypeChanged(int) {
    ui->chartWidget->setGraphType((CalibrationChartWidget::GraphType)ui->graphTypeCombo->currentData().toInt());
    updateChartSeries();
}

void CalibrationBrowserView::onCalibrationItemChanged(QListWidgetItem* modLi) 
{ 
  for (int i = 0; i < ui->listCalibrations->count(); ++i) {
    auto *it = ui->listCalibrations->item(i);
    if (it == modLi) {
      m_calibrationIndex.item(i).isChecked = it->checkState() == Qt::Checked;
    }
  }
  updateChartSeries();
}

void CalibrationBrowserView::onCalibrationCurrentChanged(int row) 
{ 
  updateDetailsFromRow(row); 
}

void CalibrationBrowserView::updateDetailsFromRow(int row) {
    if (row<0 || row>= m_calibrationIndex.items().size()) return;
    ui->detailsPanel->setCalibrationData(m_calibrationIndex.item(row).path);
}

QVector<QPointF> BuildLogSpectrum(std::vector<float> & re, std::vector<float> &im, int spectrumSize, float sampleRate)
{
  QVector<QPointF> pts;

  for (int k = 0; k < spectrumSize; k++)
  {
    double x = 0.5f * sampleRate * float(k) / float(spectrumSize - 1);
    double y = re[k] * re[k] + im[k] * im[k];
    //
    y = 20.0f * log10(y + PLOT_LOG_EPSILON);
    //
    pts.append(QPointF(x, y));
  }

  return pts;
}

void CalibrationBrowserView::BuildAmplitudeSpectrumCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  CalibrationProfile &profile)
{
  QVector<QVector<QPointF>> points;
  if (profile.dutMode == DutMode::Same)
  {
    QVector<QPointF> pts = BuildLogSpectrum(profile.dut1.H_re, profile.dut1.H_im, profile.spectrumSize, profile.sampleRate);
    points.append(pts);
  }
  else
  {
    QVector<QPointF> pts_l = BuildLogSpectrum(profile.dut1.H_re, profile.dut1.H_im, profile.spectrumSize, profile.sampleRate);
    QVector<QPointF> pts_r = BuildLogSpectrum(profile.dut2.H_re, profile.dut2.H_im, profile.spectrumSize, profile.sampleRate);
    points.append(pts_l);
    points.append(pts_r);
  }
  series[profile.name] = points;
}

void CalibrationBrowserView::BuildUnwrappedPhases(QVector<QPointF> &phase_spectrum)
{
  QVector<QPointF> out_phase_spectrum = phase_spectrum;
  for (int si = 1; si < phase_spectrum.size(); si++)
  {
    float delta = phase_spectrum[si].y() - phase_spectrum[si - 1].y();
    delta = delta > M_PI ? delta - 2.0f * M_PI : (delta < -M_PI ? delta + 2.0f * M_PI : delta);
    out_phase_spectrum[si].setY(out_phase_spectrum[si - 1].y() + delta);
  }

  phase_spectrum = out_phase_spectrum;
}

void CalibrationBrowserView::BuildPhaseSpectrumCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  bool isWrapped,
  CalibrationProfile &profile)
{
  QVector<QVector<QPointF>> points;
  if (profile.dutMode == DutMode::Same)
  {
    QVector<QPointF> pts;
    for (int k = 0; k < profile.spectrumSize; k++)
    {
      double x = 0.5f * profile.sampleRate * float(k) / float(profile.spectrumSize - 1);
      double y = atan2(profile.dut1.H_im[k], profile.dut1.H_re[k]);
      //
      pts.append(QPointF(x, y));
    }

    if (!isWrapped)
    {
      BuildUnwrappedPhases(pts);
    }
    points.append(pts);
  }
  else
  {
    QVector<QPointF> pts_l;
    QVector<QPointF> pts_r;

    for (int k = 0; k < profile.spectrumSize; k++)
    {
      double x = 0.5f * profile.sampleRate * float(k) / float(profile.spectrumSize - 1);
      //
      double y_l = atan2(profile.dut1.H_im[k], profile.dut1.H_re[k]);
      double y_r = atan2(profile.dut2.H_im[k], profile.dut2.H_re[k]);
      //
      pts_l.append(QPointF(x, y_l));
      pts_r.append(QPointF(x, y_r));
    }

    if (!isWrapped)
    {
      BuildUnwrappedPhases(pts_l);
      BuildUnwrappedPhases(pts_r);
    }

    points.append(pts_l);
    points.append(pts_r);
  }
  series[profile.name] = points;
}

QVector<QPointF> CalibrationBrowserView::BuildDelayResponse(
  QVector<QPointF> phase_spectrum,
  float sample_rate,
  int fft_size)
{
  QVector<QPointF> y_smpl_path;

    float frequency = sample_rate / fft_size;
    float weight = 1.0f / (2.0f * M_PI * frequency);

    for (int i = 0; i < phase_spectrum.size() - 1; i++)
    {
      QPointF tmp = phase_spectrum[i + 1];
      tmp.setY(-(phase_spectrum[i + 1].y() - phase_spectrum[i].y()) * weight);
      y_smpl_path.append(tmp);
    }

  return(y_smpl_path);
}

void CalibrationBrowserView::BuildDelaySpectrumCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  CalibrationProfile &profile)
{
  QVector<QVector<QPointF>> points;
  if (profile.dutMode == DutMode::Same)
  {
    QVector<QPointF> pts;
    for (int k = 0; k < profile.spectrumSize; k++)
    {
      double x = 0.5f * profile.sampleRate * float(k) / float(profile.spectrumSize - 1);
      double y = atan2(profile.dut1.H_im[k], profile.dut1.H_re[k]);
      //
      pts.append(QPointF(x, y));
    }

    BuildUnwrappedPhases(pts);
    pts = BuildDelayResponse(pts, profile.sampleRate, profile.fftSize);

    points.append(pts);
  }
  else
  {
    QVector<QPointF> pts_l;
    QVector<QPointF> pts_r;

    for (int k = 0; k < profile.spectrumSize; k++)
    {
      double x = 0.5f * profile.sampleRate * float(k) / float(profile.spectrumSize - 1);
      //
      double y_l = atan2(profile.dut1.H_im[k], profile.dut1.H_re[k]);
      double y_r = atan2(profile.dut2.H_im[k], profile.dut2.H_re[k]);
      //
      pts_l.append(QPointF(x, y_l));
      pts_r.append(QPointF(x, y_r));
    }

    BuildUnwrappedPhases(pts_l);
    pts_l = BuildDelayResponse(pts_l, profile.sampleRate, profile.fftSize);

    BuildUnwrappedPhases(pts_r);
    pts_r = BuildDelayResponse(pts_r, profile.sampleRate, profile.fftSize);

    points.append(pts_l);
    points.append(pts_r);
  }
  series[profile.name] = points;
}

QVector<QPointF> DoSimpleWeighted050Smoothing(QVector<QPointF> function)
{
  QVector<QPointF> resultData = function;

  int size = function.size();
  for (int step = 0; step < 3; step++)
  {
    resultData[0].setY(function[0].y());
    resultData[size - 1].setY(function[size - 1].y());

    for (int i = 1; i < size - 1; i++)
    {
      float y = 0.5f * function[i].y() + 0.25f * (function[i - 1].y() + function[i + 1].y());
      resultData[i].setY(y);
    }

    function = resultData;
  }

  return(function);
}

void CalibrationBrowserView::BuildTargetSpectrumCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  CalibrationProfile &profile)
{
  if (profile.dutMode == DutMode::Same)
  {
    {
      QVector<QVector<QPointF>> points;
      QVector<QPointF> pts = BuildLogSpectrum(profile.dut1.targetMeanSpectrum_re, profile.dut1.targetMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
      points.append(DoSimpleWeighted050Smoothing(pts));
      series[profile.name + "_tgt"] = points;
    }
    {
      QVector<QVector<QPointF>> points;
      QVector<QPointF> pts = BuildLogSpectrum(profile.dut1.rawMeanSpectrum_re, profile.dut1.rawMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
      points.append(DoSimpleWeighted050Smoothing(pts));
      series[profile.name + "_raw"] = points;
    }
    {
      QVector<QVector<QPointF>> points;
      QVector<QPointF> pts = BuildLogSpectrum(profile.dut1.calibratedMeanSpectrum_re, profile.dut1.calibratedMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
      points.append(DoSimpleWeighted050Smoothing(pts));
      series[profile.name + "_cor"] = points;
    }
  }
  else
  {
    QVector<QVector<QPointF>> points;
    QVector<QPointF> pts_l = BuildLogSpectrum(profile.dut1.targetMeanSpectrum_re, profile.dut1.targetMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    QVector<QPointF> pts_r = BuildLogSpectrum(profile.dut2.targetMeanSpectrum_re, profile.dut2.targetMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    points.append(DoSimpleWeighted050Smoothing(pts_l));
    points.append(DoSimpleWeighted050Smoothing(pts_r));
  }
}

void CalibrationBrowserView::BuildRawSpectrumCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  CalibrationProfile &profile)
{
  QVector<QVector<QPointF>> points;
  if (profile.dutMode == DutMode::Same)
  {
    QVector<QPointF> pts = BuildLogSpectrum(profile.dut1.rawMeanSpectrum_re, profile.dut1.rawMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    points.append(DoSimpleWeighted050Smoothing(pts));
  }
  else
  {
    QVector<QPointF> pts_l = BuildLogSpectrum(profile.dut1.rawMeanSpectrum_re, profile.dut1.rawMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    QVector<QPointF> pts_r = BuildLogSpectrum(profile.dut2.rawMeanSpectrum_re, profile.dut2.rawMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    points.append(DoSimpleWeighted050Smoothing(pts_l));
    points.append(DoSimpleWeighted050Smoothing(pts_r));
  }
  series[profile.name] = points;
}

void CalibrationBrowserView::BuildCalibratedSpectrumCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  CalibrationProfile &profile)
{
  QVector<QVector<QPointF>> points;
  if (profile.dutMode == DutMode::Same)
  {
    QVector<QPointF> pts = BuildLogSpectrum(profile.dut1.calibratedMeanSpectrum_re, profile.dut1.calibratedMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    points.append(DoSimpleWeighted050Smoothing(pts));
  }
  else
  {
    QVector<QPointF> pts_l = BuildLogSpectrum(profile.dut1.calibratedMeanSpectrum_re, profile.dut1.calibratedMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    QVector<QPointF> pts_r = BuildLogSpectrum(profile.dut2.calibratedMeanSpectrum_re, profile.dut2.calibratedMeanSpectrum_im, profile.spectrumSize, profile.sampleRate);
    points.append(DoSimpleWeighted050Smoothing(pts_l));
    points.append(DoSimpleWeighted050Smoothing(pts_r));
  }
  series[profile.name] = points;
}

QVector<QPointF> BuildImpulseResponse(std::vector<float> &re, std::vector<float> &im, float sampleRate, int spectrumSize, int fftSize)
{
  QVector<QPointF> pts;

  Kiss_fft::kiss_fftr_cfg   m_inverseFftr = Kiss_fft::kiss_fftr_alloc(fftSize, true, NULL, 0);
  complex_type *spectrum = new complex_type[spectrumSize];
  float *tmp_func = new float[fftSize];
  float time_step = 1.0f / float(sampleRate);


  for (int k = 0; k < spectrumSize; k++)
  {
    double x = 0.5f * sampleRate * float(k) / float(spectrumSize - 1);
    double y = re[k] * re[k] + im[k] * im[k];
    //
    y = 20.0f * log10(y + PLOT_LOG_EPSILON);
    //
    pts.append(QPointF(x, y));
  }

  for (int k = 0; k < spectrumSize; k++)
  {
    spectrum[k].re = re[k];
    spectrum[k].im = im[k];
  }
  Kiss_fft::kiss_fftri(m_inverseFftr, spectrum, tmp_func);
  //
  for (int k = 0; k < fftSize / 2; k++)
  {
    double x = float(k) * time_step;
    double y = tmp_func[k + fftSize / 2] / double(fftSize);
    pts.append(QPointF(x, y));
  }

  for (int k = 0; k < fftSize / 2; k++)
  {
    double x = float(k + fftSize / 2) * time_step;
    double y = tmp_func[k] / double(fftSize);
    pts.append(QPointF(x, y));
  }

  free(m_inverseFftr);
  delete[] spectrum;
  delete[] tmp_func;

  return pts;
}


void CalibrationBrowserView::BuildImpulseResponseCurves(
  QMap<QString, QVector<QVector<QPointF>>> &series,
  CalibrationProfile &profile)
{
  QVector<QVector<QPointF>> points;
  if (profile.dutMode == DutMode::Same)
  {
    QVector<QPointF> pts = BuildImpulseResponse(profile.dut1.H_re, profile.dut1.H_im, profile.sampleRate, profile.spectrumSize, profile.fftSize);

    points.append(pts);
  }
  else
  {
    QVector<QPointF> pts_l = BuildImpulseResponse(profile.dut1.H_re, profile.dut1.H_im, profile.sampleRate, profile.spectrumSize, profile.fftSize);
    QVector<QPointF> pts_r = BuildImpulseResponse(profile.dut2.H_re, profile.dut2.H_im, profile.sampleRate, profile.spectrumSize, profile.fftSize);

    points.append(pts_l);
    points.append(pts_r);
  }
  series[profile.name] = points;
}

void CalibrationBrowserView::updateChartSeries() {
    ui->chartWidget->clearAllSeries();

    QMap<QString, QVector<QVector<QPointF>>> series;

    int graphType = ui->graphTypeCombo->currentIndex();

    for (int i=0; i< m_calibrationIndex.items().size(); i++) {
      if (m_calibrationIndex.item(i).isChecked)
      {
        QString err;
        CalibrationProfile profile;
        if (CalibrationStorage::loadFromJson(m_calibrationIndex.item(i).path, profile, &err)) 
        {
          switch (graphType)
          {
            case Time_GraphType:
              BuildImpulseResponseCurves(series, profile);
            break;

            case AmplitudeSpectrum_GraphType:
              BuildAmplitudeSpectrumCurves(series, profile);
            break;

            case WrappedPhase_GraphType:
              BuildPhaseSpectrumCurves(series, true, profile);
            break;

            case UnwrappedPhase_GraphType:
              BuildPhaseSpectrumCurves(series, false, profile);
            break;

            case GroupDelay_GraphType_:
              BuildDelaySpectrumCurves(series, profile);
            break;

            case TargetSpectrum_GraphType:
              BuildTargetSpectrumCurves(series, profile);
            break;

            case RawSpectrum_GraphType:
              BuildRawSpectrumCurves(series, profile);
            break;

            case CalibratedSpectrum_GraphType:
              BuildCalibratedSpectrumCurves(series, profile);
            break;

            default:
              break;
          }
        }
      }
    }

    ui->chartWidget->setSeries(series);

    ui->chartWidget->resetViewIfEmptyRange();
}

void CalibrationBrowserView::mousePressEvent(QMouseEvent *event) {
  if (ui->titleBar->geometry().contains(event->pos()))
    m_dragPos = event->globalPos() - frameGeometry().topLeft();
}

void CalibrationBrowserView::mouseMoveEvent(QMouseEvent *event) {
  if (!m_dragPos.isNull() && (event->buttons() & Qt::LeftButton))
    move(event->globalPos() - m_dragPos);
}

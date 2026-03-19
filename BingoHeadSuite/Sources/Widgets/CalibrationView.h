#pragma once
#include <QWidget>
#include "Helpers/CalibrationTypes.h"
#include "Helpers/CalibrationIndex.h"
#include "CalibrationBrowserView.h"

namespace Ui { class CalibrationView; }
class CalibrationSession;

class CalibrationView : public QWidget
{
    Q_OBJECT
public:
    explicit CalibrationView(QWidget* parent=nullptr);
    ~CalibrationView();

signals:
  void showSettings();

private slots:
    void onStart();
    void onCompute();
    void onSave();
    void onAnalyze();
    void onBrowse();
    void onOpenSettings();

    void onLevels(float l, float r);
    void onTime(qint64 ms);
    void onError(const QString& msg);
    void onPortAudioStreamError(const QString& msg);
    void onStateChanged(bool recording);

    void onRefChanged();
    void onDutModeChanged();
    void onSourceChanged();

    void onCalibrationSineF0Changed(double v);
    void onCalibrationSineSweepChanged(int v);
    void onCalibrationAmpDbChanged(double v);
    void onCalibrationDurationSecChanged(double v);

private:
    void applyInitialUi();
    void updateUiState();
    QString formatTime(qint64 ms) const;

private:
    Ui::CalibrationView* ui = nullptr;
    CalibrationSession* session = nullptr;

    RefChannel ref = RefChannel::Left;
    DutMode dutMode = DutMode::Same;
    int activeDut = 1; // 1 or 2
    CalibrationSource source = CalibrationSource::External;
    CalibrationIndex m_calibrationIndex;
    //
    CalibrationBrowserView * m_calibBrowser = nullptr;
};

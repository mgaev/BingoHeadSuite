#pragma once
#include <thread>
#include <atomic>
#include <QObject>
#include <QElapsedTimer>

#include "CalibrationTypes.h"
#include "Engines/PortAudioWatchdog.h"
#include "Engines/duplexengine.h"
#include "Tools/Calibration/Calibration.h"
#include "Tools/Calibration/SpectralCalibrationEvaluator.h"

class CalibrationTools
{
public:
  CalibrationTools();
  ~CalibrationTools();

public:
  Calibration *pCalibration = nullptr;
  SpectralCalibrationEvaluator *pEvaluation = nullptr;
};

class CalibrationSession : public QObject
{
  Q_OBJECT
public:
  explicit CalibrationSession(QObject *parent = nullptr);
  ~CalibrationSession();

  bool start_(RefChannel ref, DutMode mode);
  bool re_start_();

  PortAudioWatchdog* getPortAudioWatchdogPtr() 
  { 
    if (m_dx)
      return m_dx->getPortAudioWatchdogPtr();
    return nullptr; 
  }

  void stop();

  bool compute();

  bool saveProfile(const QString &name,
    const QString &location,
    const QString &conditions,
    const QString &description);

  void setRefChannel(RefChannel r) { m_ref = r; }
  void setDutMode(DutMode m) { m_mode = m; }

  bool canCompute() const;
  bool canSave() const { return m_hasResult; }
  bool isRecording() const { return m_recording; }

signals:
  void updateLevels(float l, float r);
  void updateTime(qint64 ms);
  void errorOccurred(const QString &msg);
  void stateChanged(bool recording);

private slots:
  void onDuplexEngineFinished();
  void onEOFRecording();

private:
  void resetForNewRun();
  QString ensureSessionFolder();
  void clearPartialRecording(int dutIndex);

  bool DoOneCalibration(CalibrationTools * &dut, QString &waveName);

private:
  void calibrationCalculationThreadFunc();

private:
  RefChannel m_ref = RefChannel::Left;
  DutMode    m_mode = DutMode::Same;
  int        m_activeDut = 1;

  DuplexEngine *m_dx = nullptr;

  bool m_recording = false;
  bool m_isDut1Recorded = false;
  bool m_isDut2Recorded = false;

  std::thread m_computerThread;
  std::atomic<bool> m_computerRun{ false };

  CalibrationTools *m_dut1 = nullptr;
  CalibrationTools *m_dut2 = nullptr;

  bool m_hasResult = false;
  QString m_sessionRoot;
};

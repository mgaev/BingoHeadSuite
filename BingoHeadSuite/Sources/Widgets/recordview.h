#pragma once
#include <QWidget>
#include "Helpers/appsettings.h"
#include "Helpers/CalibrationIndex.h"

namespace Ui { class RecordView; }
class AudioRecorder;

class RecordView : public QWidget
{
  Q_OBJECT
public:
  explicit RecordView(QWidget *parent = nullptr);
  ~RecordView();

signals:
  void showSettings();

private slots:
  void handleRecordButton();
  void handleSettingsButton();

  // сигналы от рекордера
  void onLevelsUpdate(float left, float right);
  void onDurationUpdate(qint64 ms);
  void onRecordingFinished();
  void onPortAudioStreamError(const QString& msg);

  // UI/настройки
  void onAutoManualChanged();

  void onCalibrationChanged(int);

private:
  void loadNamingModeFromSettings();
  void saveNamingModeToSettings(NamingMode mode);
  static QString formatDuration(qint64 ms);
  void refreshCalibrationCombo();

private:
  Ui::RecordView *ui = nullptr;
  AudioRecorder *recorder = nullptr;
  CalibrationIndex m_calibrationIndex;
};

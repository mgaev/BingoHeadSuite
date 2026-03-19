#pragma once
#include <QWidget>
#include <QElapsedTimer>
#include <QTimer>
#include "Helpers/appsettings.h"
#include "Helpers/CalibrationIndex.h"
#include "PlaybackPlotWidget.h"

namespace Ui { class PlaybackView; }

class PlayerEngine;

class PlaybackView : public QWidget
{
    Q_OBJECT
public:
    explicit PlaybackView(QWidget* parent = nullptr);
    ~PlaybackView() override;

signals:
  void showSettings();

private slots:
    void onPlayStop();
    void onPauseResume();
    void onPrev();
    void onNext();
    void onBrowse();
    void onOpenSettings();
    void onPositionSliderPressed();
    void onPositionSliderReleased();
    void onPositionSliderMoved(int value);
    void onTimeLabelClicked();
    void onPlaybackSourceChanged();
    void onCalibrationChanged(int);
    void onCalibrationUseItChanged();
    void onDisplayModeChanged(int index);

    // From engine
    void onTick(qint64 posMs, qint64 totalMs);
    void onStateChanged(bool playing, bool paused, bool isEOF, QString currentFile);
    void onError(const QString& msg);
    void onLevelsUpdate(float left, float right);

    void onPortAudioStreamError(const QString& msg);

protected:
  bool eventFilter(QObject *obj, QEvent *ev) override;

private:
  bool playFile(const QString &fileName);
  void rebuildPlaylistIfFolderMode();
  void setTransportState(bool playing, bool paused, bool folderMode);
  void updateTimeLabel(qint64 posMs, qint64 totalMs);
  void loadPlaybackSourceFromSettings();
  void savePlaybackSourceToSettings(PlaybackSource source);
  void refreshCalibrationCombo();

private:
    Ui::PlaybackView* ui = nullptr;
    PlayerEngine* engine = nullptr;

    bool m_showRemaining = false;
    bool m_sliderDragging = false;
    QStringList m_playlist;
    int m_currentIndex = -1;
    CalibrationIndex m_calibrationIndex;

    DisplayMode      m_currentDisplayMode = Display_Time;
};

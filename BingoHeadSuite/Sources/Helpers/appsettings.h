#pragma once
#include <QObject>
#include <QSettings>
#include <QString>

#include "CalibrationTypes.h" // RefChannel, DutMode, CalibrationSource

enum class AppMode { 
  Record = 0, 
  Calibrate = 1, 
  Playback = 2 
};

enum class NamingMode {
    Auto = 0,
    Manual = 1
};

enum class PlaybackSource { 
  SingleFile = 0, 
  Folder = 1 
};

#define Time_GraphType                0
#define AmplitudeSpectrum_GraphType   1
#define WrappedPhase_GraphType        2
#define UnwrappedPhase_GraphType      3
#define GroupDelay_GraphType_         4
#define TargetSpectrum_GraphType      5
#define RawSpectrum_GraphType         6
#define CalibratedSpectrum_GraphType  7
#define MaximalGraphType              8

class AppSettings : public QObject {
    Q_OBJECT
public:
    explicit AppSettings(QObject* parent = nullptr);

    void load();
    void save() const;

    // audio
    int hostApiId() const { return m_hostApiId; }
    void setHostApiId(int id) { m_hostApiId = id; }

    int inputDeviceId() const { return m_inputDeviceId; }
    void setInputDeviceId(int id) { m_inputDeviceId = id; }

    int outputDeviceId() const { return m_outputDeviceId; }
    void setOutputDeviceId(int id) { m_outputDeviceId = id; }

    // recording
    const QString& recordFolder() const { return m_recordFolder; }
    void setRecordFolder(const QString& p) { m_recordFolder = p; }

    const QString& filenameMask() const { return m_filenameMask; }
    void setFilenameMask(const QString& m) { m_filenameMask = m; }

    int maxFileMinutes() const { return m_maxFileMinutes; }
    void setMaxFileMinutes(int m) { m_maxFileMinutes = m; }

    // calibration
    const QString& calibrationFolder() const { return m_calibrationFolder; }
    void setCalibrationFolder(const QString& p) { m_calibrationFolder = p; }

    // hidden per-mode
    NamingMode recordNamingMode() const { return m_recordNamingMode; }
    void setRecordNamingMode(NamingMode nm) { m_recordNamingMode = nm; }

    AppMode lastMode() const { return m_lastAppMode;  }
    void setLastMode(AppMode m) { m_lastAppMode = m; }

    PlaybackSource playbackSource() const { return m_playbackSource; }
    void setPlaybackSource(PlaybackSource s) { m_playbackSource = s; }

    // calibration
    DutMode calibrationDutMode() const { return m_calibrationDutMode; }
    void setCalibrationDutMode(DutMode m) { m_calibrationDutMode = m; }

    RefChannel calibrationRefChannel() const { return m_calibrationRefChannel; }
    void setCalibrationRefChannel(RefChannel c) { m_calibrationRefChannel  = c; }

    CalibrationSource calibrationSource() const { return m_calibrationSource; }
    void setCalibrationSource(CalibrationSource s) { m_calibrationSource = s; }

    QString calibrationStimulusFile() const { return m_calibrationStimulusFile; }
    void setCalibrationStimulusFile(const QString &path) { m_calibrationStimulusFile = path; }

    double calibrationSineF0() const { return m_calibrationSineF0; }
    void setCalibrationSineF0(double f0) { m_calibrationSineF0 = f0; }

    SweepMode calibrationSineSweep() const { return m_calibrationSineSweep; }
    void setCalibrationSineSweep(SweepMode mode) { m_calibrationSineSweep = mode; }

    double calibrationAmpDb() const { return m_calibrationAmpDb; }
    void setCalibrationAmpDb(double db) { m_calibrationAmpDb = db; }

    double calibrationDurationSec() const { return m_calibrationDurationSec; }
    void setCalibrationDurationSec(double sec) { m_calibrationDurationSec = sec; }

    QString recorderCalibrationProfile() const { return m_recorderCalibrationProfile; }
    void    setRecorderCalibrationProfile(const QString &path) { m_recorderCalibrationProfile = path; }

    QString playbackCalibrationProfile() const { return m_playbackCalibrationProfile; }
    void    setPlaybackCalibrationProfile(const QString &path) { m_playbackCalibrationProfile = path; }

    int calibrationFFTSize() const { return m_calibrationFFTSize; }
    void setCalibrationFFTSize(int m) { m_calibrationFFTSize = m; }

    int calibrationSmoothingDepth() const { return m_calibrationSmoothingDepth; }
    void setCalibrationSmoothingDepth(int v) { m_calibrationSmoothingDepth = v; }
    int calibrationLowerProcessingFrequency() const { return m_calibrationLowerProcessingFrequency; }
    void setCalibrationLowerProcessingFrequency(int v) { m_calibrationLowerProcessingFrequency = v; }
    double calibrationSilenceLevel() const { return m_calibrationSilenceLevel; }
    void setCalibrationSilenceLevel(double v) { m_calibrationSilenceLevel = v; }

    int calibrationPlotGraphType() const { return m_calibrationPlotGraphType; }
    void setCalibrationPlotGraphType(int v) { m_calibrationPlotGraphType = v; }

    double calibrationPlotMinX(int type) const { return m_calibrationPlotMinX[type]; }
    void setCalibrationPlotMinX(int type, double v) { m_calibrationPlotMinX[type] = v; }
    double calibrationPlotMaxX(int type) const { return m_calibrationPlotMaxX[type]; }
    void setCalibrationPlotMaxX(int type, double v) { m_calibrationPlotMaxX[type] = v; }
    double calibrationPlotMinY(int type) const { return m_calibrationPlotMinY[type]; }
    void setCalibrationPlotMinY(int type, double v) { m_calibrationPlotMinY[type] = v; }
    double calibrationPlotMaxY(int type) const { return m_calibrationPlotMaxY[type]; }
    void setCalibrationPlotMaxY(int type, double v) { m_calibrationPlotMaxY[type] = v; }

    bool calibrationPlotShowVerticalTick(int type) const { return m_calibrationPlotShowVerticalTick[type]; }
    void setCalibrationPlotShowVerticalTick(int type, bool v) { m_calibrationPlotShowVerticalTick[type] = v; }
    bool calibrationPlotShowHorizontalTick(int type) const { return m_calibrationPlotShowHorizontalTick[type]; }
    void setCalibrationPlotShowHorizontalTick(int type, bool v) { m_calibrationPlotShowHorizontalTick[type] = v; }

    bool calibrationPlotShowVerticalGrid(int type) const { return m_calibrationPlotShowVerticalGrid[type]; }
    void setCalibrationPlotShowVerticalGrid(int type, bool v) { m_calibrationPlotShowVerticalGrid[type] = v; }
    bool calibrationPlotShowHorizontalGrid(int type) const { return m_calibrationPlotShowHorizontalGrid[type]; }
    void setCalibrationPlotShowHorizontalGrid(int type, bool v) { m_calibrationPlotShowHorizontalGrid[type] = v; }

    bool calibrationPlotShowLegend(int type) const { return m_calibrationPlotShowLegend[type]; }
    void setCalibrationPlotShowLegend(int type, bool v) { m_calibrationPlotShowLegend[type] = v; }
    bool calibrationPlotAntialias(int type) const { return m_calibrationPlotAntialias[type]; }
    void setCalibrationPlotAntialias(int type, bool v) { m_calibrationPlotAntialias[type] = v; }


    double stereoLimiterCeilingDb() const { return m_stereoLimiterCeilingDb; }
    void setStereoLimiterCeilingDb(double v) { m_stereoLimiterCeilingDb = v; }
    double stereoLimiterKneeDb() const {return m_stereoLimiterKneeDb; }
    void setStereoLimiterKneeDb(double v) {m_stereoLimiterKneeDb = v; }
    double stereoLimiterLookaheadMs() const {return m_stereoLimiterLookaheadMs; }
    void setStereoLimiterLookaheadMs(double v) {m_stereoLimiterLookaheadMs = v; }
    double stereoLimiterAttackMs() const {return m_stereoLimiterAttackMs; }
    void setStereoLimiterAttackMs(double v) {m_stereoLimiterAttackMs = v; }
    double stereoLimiterReleaseMs() const {return m_stereoLimiterReleaseMs; }
    void setStereoLimiterReleaseMs(double v) {m_stereoLimiterReleaseMs = v; }

private:
    // Use explicit INI file under user scope for stable persistence
    mutable QSettings m_qs;

    int m_hostApiId = -1;
    int m_inputDeviceId = -1;
    int m_outputDeviceId = -1;
    QString m_recordFolder;
    QString m_filenameMask = "rec_{yyyyMMdd}_{HHmmss}_{nnn}.wav";
    int m_maxFileMinutes = 15;
    QString m_calibrationFolder;
    NamingMode m_recordNamingMode = NamingMode::Auto;
    AppMode m_lastAppMode = AppMode::Record;
    PlaybackSource m_playbackSource = PlaybackSource::Folder;

    DutMode m_calibrationDutMode;
    RefChannel m_calibrationRefChannel;
    CalibrationSource m_calibrationSource;
    QString m_calibrationStimulusFile;
    double m_calibrationSineF0;
    SweepMode m_calibrationSineSweep = SweepMode::Linear;
    double m_calibrationAmpDb;
    double m_calibrationDurationSec;

    int m_calibrationFFTSize = 1024;
    int m_calibrationSmoothingDepth = 2;
    int m_calibrationLowerProcessingFrequency = 0;
    double m_calibrationSilenceLevel = 0;

    int m_calibrationPlotGraphType;
    double m_calibrationPlotMinX[MaximalGraphType];
    double m_calibrationPlotMaxX[MaximalGraphType];
    double m_calibrationPlotMinY[MaximalGraphType];
    double m_calibrationPlotMaxY[MaximalGraphType];
    bool m_calibrationPlotShowVerticalGrid[MaximalGraphType];
    bool m_calibrationPlotShowHorizontalGrid[MaximalGraphType];
    bool m_calibrationPlotShowVerticalTick[MaximalGraphType];
    bool m_calibrationPlotShowHorizontalTick[MaximalGraphType];
    bool m_calibrationPlotShowLegend[MaximalGraphType];
    bool m_calibrationPlotAntialias[MaximalGraphType];

    double m_stereoLimiterCeilingDb = -0.3;
    double m_stereoLimiterKneeDb = 3.0;
    double m_stereoLimiterLookaheadMs = 0.1;
    double m_stereoLimiterAttackMs = 60.0;
    double m_stereoLimiterReleaseMs = 3.0;

    QString m_recorderCalibrationProfile;
    QString m_playbackCalibrationProfile;
};

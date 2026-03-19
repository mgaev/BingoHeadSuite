#include "appsettings.h"
#include <QStandardPaths>
#include <QDir>
#include <QDebug>

static QString settingsOrg() { return QStringLiteral("MG"); }
static QString settingsApp() { return QStringLiteral("BingoHeadSuite"); }

AppSettings::AppSettings(QObject* parent)
    : QObject(parent)
    , m_qs(QSettings::IniFormat, QSettings::UserScope, settingsOrg(), settingsApp())
{
    qDebug() << "[AppSettings] Using settings file:" << m_qs.fileName();
    load();
}

void AppSettings::load() {
    m_hostApiId     = m_qs.value("audio/hostApiId", -1).toInt();
    m_inputDeviceId = m_qs.value("audio/inputDeviceId", -1).toInt();
    m_outputDeviceId= m_qs.value("audio/outputDeviceId", -1).toInt();

    m_recordFolder  = m_qs.value("record/folder", QStandardPaths::writableLocation(QStandardPaths::MusicLocation)).toString();
    if (m_recordFolder.isEmpty()) m_recordFolder = QDir::homePath();

    m_filenameMask  = m_qs.value("record/mask", "rec_{yyyyMMdd}_{HHmmss}_{nnn}.wav").toString();
    m_maxFileMinutes= m_qs.value("record/maxMinutes", 15).toInt();

    m_calibrationFolder   = m_qs.value("calibration/folder", QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();
    if (m_calibrationFolder.isEmpty()) m_calibrationFolder = QDir::homePath();

    m_recordNamingMode = static_cast<NamingMode>(m_qs.value("record/namingMode", 0).toInt());

    m_lastAppMode = static_cast<AppMode>(m_qs.value("app/AppMode", 0).toInt());
    m_playbackSource = static_cast<PlaybackSource>(m_qs.value("playback/PlaybackSource", 0).toInt());

    m_calibrationDutMode = static_cast<DutMode>(m_qs.value("calibration/calibrationDutMode", 0).toInt());
    m_calibrationRefChannel = static_cast<RefChannel>(m_qs.value("calibration/calibrationRefChannel", 0).toInt());
    m_calibrationSource = static_cast<CalibrationSource>(m_qs.value("calibration/calibrationSource", 0).toInt());
    m_calibrationStimulusFile = m_qs.value("calibration/calibrationStimulusFile", QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).toString();

    m_calibrationSineF0 = m_qs.value("calibration/calibrationSineF0", 15).toDouble();
    m_calibrationSineSweep = static_cast<SweepMode>(m_qs.value("calibration/calibrationSineSweep", 1).toInt());
    m_calibrationAmpDb = m_qs.value("calibration/calibrationAmpDb", 15).toDouble();
    m_calibrationDurationSec = m_qs.value("calibration/calibrationDurationSec", 15).toDouble();

    m_calibrationFFTSize = m_qs.value("calibration/FFTSize", 1024).toInt();
    m_calibrationSmoothingDepth = m_qs.value("calibration/SmoothingDepth", 2).toInt();
    m_calibrationLowerProcessingFrequency = m_qs.value("calibration/LowerProcessingFrequency", 0).toInt();
    m_calibrationSilenceLevel = m_qs.value("calibration/SilenceLevel", 0).toDouble();

    m_recorderCalibrationProfile = m_qs.value("recorder/calibrationProfile").toString();
    m_playbackCalibrationProfile = m_qs.value("playback/calibrationProfile").toString();

    m_calibrationPlotGraphType = m_qs.value("calibrationPlot/GraphType", 1).toDouble();
    for (int type = 0; type < MaximalGraphType; type++)
    {
      m_calibrationPlotMinX[type] = m_qs.value(QString("calibrationPlot/MinX-%1").arg(type), 0).toDouble();
      m_calibrationPlotMaxX[type] = m_qs.value(QString("calibrationPlot/MaxX-%1").arg(type), 1).toDouble();
      m_calibrationPlotMinY[type] = m_qs.value(QString("calibrationPlot/MinY-%1").arg(type), 0).toDouble();
      m_calibrationPlotMaxY[type] = m_qs.value(QString("calibrationPlot/MaxY-%1").arg(type), 1).toDouble();
      m_calibrationPlotShowVerticalGrid[type] = m_qs.value(QString("calibrationPlot/ShowVerticalGrid-%1").arg(type), true).toBool();
      m_calibrationPlotShowHorizontalGrid[type] = m_qs.value(QString("calibrationPlot/ShowHorizontalGrid-%1").arg(type), true).toBool();
      m_calibrationPlotShowVerticalTick[type] = m_qs.value(QString("calibrationPlot/ShowVerticalTick-%1").arg(type), true).toBool();
      m_calibrationPlotShowHorizontalTick[type] = m_qs.value(QString("calibrationPlot/ShowHorizontalTick-%1").arg(type), true).toBool();
      m_calibrationPlotShowLegend[type] = m_qs.value(QString("calibrationPlot/ShowLegend-%1").arg(type), true).toBool();
      m_calibrationPlotAntialias[type] = m_qs.value(QString("calibrationPlot/Antialias-%1").arg(type), true).toBool();
    }

    m_stereoLimiterCeilingDb = m_qs.value("stereoLimiter/CeilingDb", -0.3).toDouble();
    m_stereoLimiterKneeDb = m_qs.value("stereoLimiter/KneeDb", 3.0).toDouble();
    m_stereoLimiterLookaheadMs = m_qs.value("stereoLimiter/LookaheadMs", 0.1).toDouble();
    m_stereoLimiterAttackMs = m_qs.value("stereoLimiter/AttackMs", 60.0).toDouble();
    m_stereoLimiterReleaseMs = m_qs.value("stereoLimiter/ReleaseMs", 3.0).toDouble();
}

void AppSettings::save() const {
    m_qs.setValue("audio/hostApiId", m_hostApiId);
    m_qs.setValue("audio/inputDeviceId", m_inputDeviceId);
    m_qs.setValue("audio/outputDeviceId", m_outputDeviceId);

    m_qs.setValue("record/folder", m_recordFolder);
    m_qs.setValue("record/mask", m_filenameMask);
    m_qs.setValue("record/maxMinutes", m_maxFileMinutes);

    m_qs.setValue("calibration/folder", m_calibrationFolder);

    m_qs.setValue("record/namingMode", static_cast<int>(m_recordNamingMode));

    m_qs.setValue("app/AppMode", static_cast<int>(m_lastAppMode));
    m_qs.setValue("playback/PlaybackSource", static_cast<int>(m_playbackSource));

    m_qs.setValue("calibration/calibrationDutMode", static_cast<int>(m_calibrationDutMode));
    m_qs.setValue("calibration/calibrationRefChannel", static_cast<int>(m_calibrationRefChannel));
    m_qs.setValue("calibration/calibrationSource", static_cast<int>(m_calibrationSource));
    m_qs.setValue("calibration/calibrationStimulusFile", m_calibrationStimulusFile);
    m_qs.setValue("calibration/calibrationSineF0", m_calibrationSineF0);
    m_qs.setValue("calibration/calibrationSineSweep", static_cast<int>(m_calibrationSineSweep));
    m_qs.setValue("calibration/calibrationAmpDb", m_calibrationAmpDb);
    m_qs.setValue("calibration/calibrationDurationSec", m_calibrationDurationSec);

    m_qs.setValue("calibration/FFTSize", m_calibrationFFTSize);
    m_qs.setValue("calibration/SmoothingDepth", m_calibrationSmoothingDepth);
    m_qs.setValue("calibration/LowerProcessingFrequency", m_calibrationLowerProcessingFrequency);
    m_qs.setValue("calibration/SilenceLevel", m_calibrationSilenceLevel);

    m_qs.setValue("recorder/calibrationProfile", m_recorderCalibrationProfile);
    m_qs.setValue("playback/calibrationProfile", m_playbackCalibrationProfile);

    m_qs.setValue("calibrationPlot/GraphType", m_calibrationPlotGraphType);
    for (int type = 0; type < MaximalGraphType; type++)
    {
      m_qs.setValue(QString("calibrationPlot/MinX-%1").arg(type), m_calibrationPlotMinX[type]);
      m_qs.setValue(QString("calibrationPlot/MaxX-%1").arg(type), m_calibrationPlotMaxX[type]);
      m_qs.setValue(QString("calibrationPlot/MinY-%1").arg(type), m_calibrationPlotMinY[type]);
      m_qs.setValue(QString("calibrationPlot/MaxY-%1").arg(type), m_calibrationPlotMaxY[type]);
      m_qs.setValue(QString("calibrationPlot/ShowVerticalGrid-%1").arg(type), m_calibrationPlotShowVerticalGrid[type]);
      m_qs.setValue(QString("calibrationPlot/ShowHorizontalGrid-%1").arg(type), m_calibrationPlotShowHorizontalGrid[type]);
      m_qs.setValue(QString("calibrationPlot/ShowVerticalTick-%1").arg(type), m_calibrationPlotShowVerticalTick[type]);
      m_qs.setValue(QString("calibrationPlot/ShowHorizontalTick-%1").arg(type), m_calibrationPlotShowHorizontalTick[type]);
      m_qs.setValue(QString("calibrationPlot/ShowLegend-%1").arg(type), m_calibrationPlotShowLegend[type]);
      m_qs.setValue(QString("calibrationPlot/Antialias-%1").arg(type), m_calibrationPlotAntialias[type]);
    }

    m_qs.setValue("stereoLimiter/CeilingDb", m_stereoLimiterCeilingDb);
    m_qs.setValue("stereoLimiter/KneeDb", m_stereoLimiterKneeDb);
    m_qs.setValue("stereoLimiter/LookaheadMs", m_stereoLimiterLookaheadMs);
    m_qs.setValue("stereoLimiter/AttackMs", m_stereoLimiterAttackMs);
    m_qs.setValue("stereoLimiter/ReleaseMs", m_stereoLimiterReleaseMs);

    m_qs.sync();
    qDebug() << "[AppSettings] Saved to:" << m_qs.fileName();
}

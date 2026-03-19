#pragma once
#include <QObject>
#include <QFile>
#include <QMutex>
#include <atomic>
#include <thread>
#include <portaudio.h>

#include "Tools\Limiter\StereoLookaheadLimiter.h"
#include "PortAudioWatchdog.h"


class IRFilter;

class PlayerEngine : public QObject {
    Q_OBJECT
public:
    explicit PlayerEngine(QObject* parent=nullptr);
    ~PlayerEngine();

    bool playFile_(const QString& path);
    PortAudioWatchdog* getPortAudioWatchdogPtr() { return m_pPortAudioWatchdog; }

    void stop();
    void pause();
    void resume();
    void seekNorm(double norm01); // 0..1

    void EnableProcessing(bool flag) { m_isProcessingEnabled = flag; }

    bool isPlaying() const { return m_playing.load(); }
    bool isPaused()  const { return m_paused.load(); }

    float *getLSamplesPtr() { return m_l_samples; }
    float *getRSamplesPtr() { return m_r_samples; }
    int getSamplesPosition() { return m_samples_pos; }

signals:
    void tick(qint64 posMs, qint64 totalMs);
    void stateChanged(bool playing, bool paused, bool isEOF, QString currentFile);
    void errorOccurred(const QString& msg);
    void updateLevels(float left, float right); // NEW

private:
    static int paCallback(const void* input, void* output,
                          unsigned long frames,
                          const PaStreamCallbackTimeInfo*,
                          PaStreamCallbackFlags,
                          void* userData);
    int process(float* out, unsigned long frames);

    bool openWav(const QString& path);
    void closeWav();
    void ioLoop();

private:
    PaStream* m_stream = nullptr;
    QString m_path;
    QFile   m_f;
    bool    m_processedWaveFlag = false;
    bool    m_isProcessingEnabled = false;
    quint32 m_sampleRate = 44100;
    quint16 m_channels = 2;
    quint16 m_bitsPerSample = 16;
    quint32 m_dataStart = 0;
    quint32 m_dataBytes = 0;

    std::atomic<bool> m_playing{false};
    std::atomic<bool> m_paused{false};
    std::atomic<bool> m_run{false};

    std::thread m_ioThread_;
    PortAudioWatchdog* m_pPortAudioWatchdog = nullptr;

    // playback position in bytes relative to dataStart
    std::atomic<quint64> m_posBytes{0};

    IRFilter *m_LFilter_ = nullptr;
    IRFilter *m_RFilter_ = nullptr;
    StereoLookaheadLimiter * m_StereoLookaheadLimiter = nullptr;

private:
  float m_levelL = 0.f;
  float m_levelR = 0.f;
  float m_l_samples[2048];
  float m_r_samples[2048];
  int   m_samples_pos;
};

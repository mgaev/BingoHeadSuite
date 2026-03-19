#pragma once
#include <QObject>
#include <QString>
#include <QAtomicInteger>
#include <QMutex>
#include <QWaitCondition>
#include <thread>
#include <atomic>
#include <vector>
#include <memory>
#include <cstdint>
#include <portaudio.h>

#include "Helpers/StimulusGenerator.h"
#include "PortAudioWatchdog.h"

class DuplexEngine : public QObject {
    Q_OBJECT
public:
    explicit DuplexEngine(QObject* parent = nullptr);
    ~DuplexEngine();

    void setDutFile(const QString& name);

    bool start_();
    bool re_start_();
    void stop();
    PortAudioWatchdog* getPortAudioWatchdogPtr() { return m_pPortAudioWatchdog; }

    bool isRunning() const { return m_running.load(); }
    int sampleRate() { return m_sampleRate; }

signals:
    void updateInputLevels(float left, float right);
    void updateTimeMs(qint64 ms);
    void errorOccurred(const QString& msg);
    void finished();
    void eofRecording();

private:
    struct WavWriter {
        FILE* f = nullptr;
        quint32 dataBytes = 0;
        bool open(const QString& path, int sr, int channels);
        void writeInterleaved(const float* interleaved, size_t frames);
        void close();
    };

    class RingBuffer {
    public:
        void init(size_t framesCapacity) {
            QMutexLocker lk(&m);
            buf.resize(framesCapacity * 2);
            readPos = writePos = 0;
            size = buf.size();
        }

        size_t push(const float* interleaved, size_t frames);
        size_t pop(float* interleaved, size_t frames);
        void clear();

    private:
        QMutex m;
        std::vector<float> buf;
        size_t readPos = 0, writePos = 0, size = 0;
    };

    static int paCallback(const void* input, void* output,
                          unsigned long frameCount,
                          const PaStreamCallbackTimeInfo* timeInfo,
                          PaStreamCallbackFlags statusFlags,
                          void* userData);
    int processAudio(const float* in, float* out, unsigned long frames);

    bool openStream();
    void closeStream();
    QString getFilePath();
    void writerThreadFunc();

private:
    QString m_dutName = QStringLiteral("dut1.wav");
    StimulusGenerator m_stim;

    std::atomic<bool> m_running{false};
    std::atomic<bool> m_is_ready{false};
    std::atomic<bool> m_stopRequested{false};
    std::atomic<qint64> m_timeMs{0};

    float m_lastL = 0.f, m_lastR = 0.f;

    // PortAudio
    PaStream* m_stream = nullptr;

    RingBuffer m_ring;

    std::thread m_writerThread_;
    PortAudioWatchdog* m_pPortAudioWatchdog = nullptr;

    std::atomic<bool> m_writerRun{false};
    std::unique_ptr<WavWriter> m_writer;
    qint64 m_writtenFramesInFile = 0;
    double m_calibrationDurationSec = 0;

    std::vector<float> m_tmpWriter;

    int m_sampleRate = 44100;
    qint64 m_lastMs = 0;
};

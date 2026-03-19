#pragma once
#include <QObject>
#include <QElapsedTimer>
#include <QTimer>
#include <QFile>
#include <QVector>
#include <QString>
#include <QDir>
#include <atomic>
#include <thread>
#include "audioengine.h"
#include "Helpers/appsettings.h"
#include <portaudio.h>
#include "WaveTools/wav_writer_procflag.h"
#include "PortAudioWatchdog.h"

class IRFilter;

class SpscRing {
public:
    explicit SpscRing(size_t capacitySamplesPow2 = 1<<18)
        : m_capacity(capacitySamplesPow2), m_mask(capacitySamplesPow2 - 1), m_buf(capacitySamplesPow2) {}
    size_t capacity() const { return m_capacity; }
    size_t write(const qint16* data, size_t n) {
        size_t head = m_head.load(std::memory_order_relaxed);
        size_t tail = m_tail.load(std::memory_order_acquire);
        size_t free = m_capacity - (head - tail);
        if (n > free) n = free;
        for (size_t i = 0; i < n; ++i) m_buf[(head + i) & m_mask] = data[i];
        m_head.store(head + n, std::memory_order_release);
        return n;
    }
    size_t read(qint16* out, size_t n) {
        size_t tail = m_tail.load(std::memory_order_relaxed);
        size_t head = m_head.load(std::memory_order_acquire);
        size_t avail = head - tail;
        if (n > avail) n = avail;
        for (size_t i = 0; i < n; ++i) out[i] = m_buf[(tail + i) & m_mask];
        m_tail.store(tail + n, std::memory_order_release);
        return n;
    }
    size_t available() const {
        size_t tail = m_tail.load(std::memory_order_relaxed);
        size_t head = m_head.load(std::memory_order_acquire);
        return head - tail;
    }
    void reset() {
        m_head.store(0, std::memory_order_relaxed);
        m_tail.store(0, std::memory_order_relaxed);
    }
private:
    size_t m_capacity;
    size_t m_mask;
    std::vector<qint16> m_buf;
    std::atomic<size_t> m_head{0};
    std::atomic<size_t> m_tail{0};
};

class AudioRecorder : public QObject
{
    Q_OBJECT
public:
    explicit AudioRecorder(QObject* parent = nullptr);
    ~AudioRecorder();

    bool startRecording_(const QString& outputPath);
    PortAudioWatchdog* getPortAudioWatchdogPtr() { return m_pPortAudioWatchdog; }
    void stopRecording();
    bool isRecording() const { return m_recording; }

signals:
    void updateLevels(float left, float right);
    void updateDuration(qint64 ms);
    void recordingFinished();
    void errorOccurred(const QString& msg);

private:
    static int paCallback(const void* inputBuffer, void* outputBuffer,
                          unsigned long framesPerBuffer,
                          const PaStreamCallbackTimeInfo*,
                          PaStreamCallbackFlags,
                          void* userData);
    int processCallback(const void* inputBuffer, unsigned long framesPerBuffer);

    void writerLoop();
    bool openNewFile(const QString& path);
    void finalizeWavFile();
    QString nextSequentialFileName(const QString& firstPath, int index) const;

    PaStream* m_stream = nullptr;
    std::atomic<bool> m_recording{false};

    static constexpr int CHANNELS = 2;
    static constexpr PaSampleFormat PA_FORMAT = paInt16;
    static constexpr int BYTES_PER_SAMPLE = 2;
    int m_sampleRate = 44100;

    SpscRing m_ring;
    std::thread m_writerThread_;
    PortAudioWatchdog* m_pPortAudioWatchdog = nullptr;
    std::atomic<bool> m_writerRun{false};

    WavWritePcm16Stereo m_wavWriter;
    QString m_firstFilePath;
    qint64 m_bytesWrittenInCurrent = 0;
    qint64 m_maxBytesPerFile = 0;

    QElapsedTimer m_timer;
    QTimer* m_uiTimer = nullptr;

    IRFilter *m_LFilter = nullptr;
    IRFilter *m_RFilter = nullptr;

    float m_levelL = 0.0f;
    float m_levelR = 0.0f;

    int m_fileIndex = 1;
};

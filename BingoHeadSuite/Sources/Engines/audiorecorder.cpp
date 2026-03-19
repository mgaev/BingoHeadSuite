#include "audiorecorder.h"
#include "Helpers/CalibrationStorage.h"

#include <QDataStream>
#include <QFileInfo>
#include <QRegularExpression>
#include <QDebug>
#include <chrono>


#include "../Tools/IRFilter/IRFilter.h"

AudioRecorder::AudioRecorder(QObject* parent)
    : QObject(parent),
      m_ring(1<<19)
{
    m_uiTimer = new QTimer(this);
    connect(m_uiTimer, &QTimer::timeout, this, [this]() {
        emit updateDuration(m_timer.elapsed());
        emit updateLevels(m_levelL, m_levelR);
    });
}

AudioRecorder::~AudioRecorder() {
    stopRecording();
    //
    if (m_LFilter)
    {
      delete(m_LFilter);
      m_LFilter = NULL;
    }
    if (m_RFilter)
    {
      delete(m_RFilter);
      m_RFilter = NULL;
    }
}

bool AudioRecorder::startRecording_(const QString& outputPath) {
    if (m_recording.load()) return false;

    QFileInfo fi(outputPath);
    QDir dir = fi.dir();
    if (!dir.exists()) {
        emit errorOccurred(QStringLiteral("Destination folder does not exist:\n%1").arg(dir.absolutePath()));
        return false;
    }

    if (!AudioEngine::instance()->initialize()) {
        emit errorOccurred("PortAudio init failed");
        return false;
    }

    PaStreamParameters inputParams{};
    int selIn = AudioEngine::instance()->selectedInput();
    inputParams.device = (selIn >= 0) ? selIn : Pa_GetDefaultInputDevice();
    if (inputParams.device == paNoDevice) {
        emit errorOccurred("No input device selected.");
        return false;
    }
    const PaDeviceInfo* di = Pa_GetDeviceInfo(inputParams.device);
    if (!di) { emit errorOccurred("Failed to get selected device info."); return false; }
    if (di->maxInputChannels < 2) {
        emit errorOccurred(QStringLiteral("Device \"%1\" does not provide 2 input channels.").arg(di->name));
        return false;
    }

    inputParams.channelCount = CHANNELS;
    inputParams.sampleFormat = PA_FORMAT;
    inputParams.suggestedLatency = di->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = nullptr;

    const int candidates[] = { int(di->defaultSampleRate + 0.5), 48000, 44100, 96000 };
    PaError err = paNoError;
    double chosenRate = 0;
    for (int sr : candidates) {
        if (sr <= 0) continue;
        err = Pa_IsFormatSupported(&inputParams, nullptr, sr);
        if (err == paFormatIsSupported) { chosenRate = sr; break; }
    }
    if (chosenRate <= 0) {
        emit errorOccurred(QStringLiteral("The selected device does not support the required input format."));
        return false;
    }
    m_sampleRate = int(chosenRate);

    //////////////////////////////////////////////////
    AppSettings app;

    if (m_LFilter)
    {
      delete(m_LFilter);
      m_LFilter = NULL;
    }
    if (m_RFilter)
    {
      delete(m_RFilter);
      m_RFilter = NULL;
    }
    const QString selectedPath = app.playbackCalibrationProfile();
    if (selectedPath != "(none)")
    {
      CalibrationProfile prof;
      QString err;
      if (CalibrationStorage::loadFromJson(selectedPath, prof, &err)) {
        if (prof.sampleRate == m_sampleRate) {
          m_LFilter = new IRFilter();
          m_RFilter = new IRFilter();

          std::vector<complex_type> Hl, Hr;
          Hl.resize(prof.spectrumSize);
          Hr.resize(prof.spectrumSize);

          for (int si = 0; si < prof.spectrumSize; si++) {
            Hl[si].re = prof.dut1.H_re[si];
            Hl[si].im = prof.dut1.H_im[si];
            Hr[si].re = prof.dut2.H_re[si];
            Hr[si].im = prof.dut2.H_im[si];
          }

          m_LFilter->Init(Hl.data(), prof.spectrumSize);
          m_RFilter->Init(Hr.data(), prof.spectrumSize);
        }
      }
    }
/////////////////////////////////////////////////////


    int maxMin = app.maxFileMinutes();
    if (maxMin <= 0) maxMin = 15;
    m_maxBytesPerFile = qint64(maxMin) * 60 * m_sampleRate * CHANNELS * BYTES_PER_SAMPLE;

    m_firstFilePath = outputPath;
    m_fileIndex = 1;
    if (!openNewFile(m_firstFilePath)) {
        emit errorOccurred(QStringLiteral("Cannot open file for writing:\n%1").arg(m_firstFilePath));
        return false;
    }

    err = Pa_OpenStream(&m_stream, &inputParams, nullptr, m_sampleRate, 512, paClipOff, &AudioRecorder::paCallback, this);
    if (err != paNoError) {
        emit errorOccurred(QStringLiteral("Pa_OpenStream failed: %1").arg(Pa_GetErrorText(err)));
        if (m_wavWriter.isOpen()) { finalizeWavFile();}
        return false;
    }

    m_ring.reset();
    m_writerRun.store(true);
    m_writerThread_ = std::thread(&AudioRecorder::writerLoop, this);

    err = Pa_StartStream(m_stream);
    if (err != paNoError) {
        emit errorOccurred(QStringLiteral("Pa_StartStream failed: %1").arg(Pa_GetErrorText(err)));
        m_writerRun.store(false);
        if (m_writerThread_.joinable()) m_writerThread_.join();
        Pa_CloseStream(m_stream); m_stream = nullptr;
        if (m_wavWriter.isOpen()) { finalizeWavFile(); }
        return false;
    }

    m_timer.restart();
    m_uiTimer->start(100);
    m_recording.store(true);

    m_pPortAudioWatchdog = new PortAudioWatchdog();
    m_pPortAudioWatchdog->startMonitoring(m_stream, 1000);

    return true;
}

void AudioRecorder::stopRecording() {
    if (!m_recording.load()) return;

    if (m_pPortAudioWatchdog)
    {
      m_pPortAudioWatchdog->stopMonitoring();
      m_pPortAudioWatchdog->disconnect();
      m_pPortAudioWatchdog->deleteLater();
      m_pPortAudioWatchdog = nullptr;
    }

    m_uiTimer->stop();

    if (m_stream) {
        Pa_StopStream(m_stream);
        Pa_CloseStream(m_stream);
        m_stream = nullptr;
    }

    m_recording.store(false);
    m_writerRun.store(false);
    if (m_writerThread_.joinable()) m_writerThread_.join();

    if (m_wavWriter.isOpen()) {
        finalizeWavFile();
    }

    emit recordingFinished();
}

int AudioRecorder::paCallback(
  const void* inputBuffer, 
  void* /*outputBuffer*/,
  unsigned long framesPerBuffer,
  const PaStreamCallbackTimeInfo*,
  PaStreamCallbackFlags statusFlags,
  void* userData) 
{
  if (statusFlags)
  {
    PortAudioWatchdog* pPortAudioWatchdog = static_cast<AudioRecorder*>(userData)->getPortAudioWatchdogPtr();
   
    if (statusFlags & paInputUnderflow)
    {
      qDebug() << "[PortAudio] Input underflow\n";
      if (pPortAudioWatchdog)
        pPortAudioWatchdog->setInputUnderflow();
    }

    if (statusFlags & paInputOverflow)
    {
      qDebug() << "[PortAudio] Input overflow\n";
      if (pPortAudioWatchdog)
        pPortAudioWatchdog->setInputOverflow();
    }
  }
    return static_cast<AudioRecorder*>(userData)->processCallback(inputBuffer, framesPerBuffer);
}

int AudioRecorder::processCallback(const void* inputBuffer, unsigned long framesPerBuffer) {
    if (!inputBuffer) return paContinue;

    const qint16* in = static_cast<const qint16*>(inputBuffer);
    size_t samples = size_t(framesPerBuffer) * CHANNELS;

    float l = 0, r = 0;
    for (unsigned long i = 0; i < framesPerBuffer; ++i) {
        float lf = float(in[i * 2]) / 32768.0f;
        float rf = float(in[i * 2 + 1]) / 32768.0f;
        //
        l += std::abs(lf);
        r += std::abs(rf);
    }
    l /= framesPerBuffer;
    r /= framesPerBuffer;
    m_levelL = 0.7f * m_levelL + 0.3f * l;
    m_levelR = 0.7f * m_levelR + 0.3f * r;

    size_t written = m_ring.write(in, samples);
    (void)written;
    return paContinue;
}

void AudioRecorder::writerLoop() {
    QVector<int16_t> chunk;
    chunk.resize(4096 * CHANNELS);

    while (m_writerRun.load()) {
        size_t avail = m_ring.available();
        if (avail == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }
        size_t toRead = std::min(avail, size_t(chunk.size()));
        size_t got = m_ring.read(chunk.data(), toRead);
        if (got == 0) continue;

        int frameSize = int(got) / 2;
        for (int i = 0; i < frameSize; i++)
        {
          float lf = float(chunk[i * 2]) / 32768.0f;
          float rf = float(chunk[i * 2 + 1]) / 32768.0f;
          //
          if (m_LFilter) {
            lf = m_LFilter->PerformSampleFloat(lf);
          }
          if (m_RFilter) {
            rf = m_RFilter->PerformSampleFloat(rf);
          }
          //
          if (lf < -1) lf = -1;
          else if (lf > 1) lf = 1;
          if (rf < -1) rf = -1;
          else if (rf > 1) rf = 1;
          //
          chunk[i * 2] = qint16(lf * 32767.0f);
          chunk[i * 2 + 1] = qint16(rf * 32767.0f);
        }

        if (m_wavWriter.isOpen()) {
            qint64 bytes = qint64(got) * BYTES_PER_SAMPLE;
            if (!m_wavWriter.writeInterleavedS16(chunk.data(), frameSize)) {
                emit errorOccurred(QStringLiteral("Disk write error. Stopping."));
                m_writerRun.store(false);
                break;
            }
            m_bytesWrittenInCurrent += bytes;

            if (m_bytesWrittenInCurrent >= m_maxBytesPerFile) {
                finalizeWavFile();
                ++m_fileIndex;
                QString next = nextSequentialFileName(m_firstFilePath, m_fileIndex);
                if (!openNewFile(next)) {
                    emit errorOccurred(QStringLiteral("Cannot open next file:\n%1").arg(next));
                    m_writerRun.store(false);
                    break;
                }
            }
        }
    }

    size_t rem = m_ring.available();
    while (rem > 0 && m_wavWriter.isOpen()) {
        size_t toRead = std::min(rem, size_t(chunk.size()));
        size_t got = m_ring.read(chunk.data(), toRead);
        if (got == 0) break;

        int frameSize = int(got) / 2;
        for (int i = 0; i < frameSize; i++)
        {
          float lf = float(chunk[i * 2]) / 32768.0f;
          float rf = float(chunk[i * 2 + 1]) / 32768.0f;
          //
          if (m_LFilter) {
            lf = m_LFilter->PerformSampleFloat(lf);
          }
          if (m_RFilter) {
            rf = m_RFilter->PerformSampleFloat(rf);
          }
          //
          if (lf < -1) lf = -1;
          else if (lf > 1) lf = 1;
          if (rf < -1) rf = -1;
          else if (rf > 1) rf = 1;
          //
          chunk[i * 2] = qint16(lf * 32767.0f);
          chunk[i * 2 + 1] = qint16(rf * 32767.0f);
        }

        m_wavWriter.writeInterleavedS16(chunk.data(), frameSize);

        qint64 bytes = qint64(got) * BYTES_PER_SAMPLE;
        m_bytesWrittenInCurrent += bytes;

        rem = m_ring.available();
    }
}

bool AudioRecorder::openNewFile(const QString& path) {
    QFileInfo fi(path);
    QDir dir = fi.dir();
    if (!dir.exists()) return false;
    if (!m_wavWriter.open(path, m_sampleRate)) return false;
    m_bytesWrittenInCurrent = 0;
    return true;
}

void AudioRecorder::finalizeWavFile() {
  m_wavWriter.setProcessedApplied(m_LFilter || m_RFilter);
  m_wavWriter.close();
}

QString AudioRecorder::nextSequentialFileName(const QString& firstPath, int index) const {
    if (index <= 1) return firstPath;
    QFileInfo fi(firstPath);
    QString base = fi.completeBaseName();
    QString ext = fi.suffix();
    if (!ext.isEmpty()) ext = "." + ext;

    QRegularExpression rx("_(\\d+)$");
    auto m = rx.match(base);
    if (m.hasMatch()) {
        int start = m.capturedStart(1);
        int len   = m.capturedLength(1);
        base.replace(start, len, QString::number(index));
    } else {
        base += QString("_%1").arg(index);
    }
    return fi.dir().filePath(base + ext);
}

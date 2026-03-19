#include "duplexengine.h"
#include "AudioEngine.h"
#include "Helpers/AppSettings.h"

#include <QFileInfo>
#include <QDir>
#include <QtMath>
#include <QDebug>

// ===== WavWriter =====
static void write_le16(FILE* f, quint16 v){ fwrite(&v,1,2,f); }
static void write_le32(FILE* f, quint32 v){ fwrite(&v,1,4,f); }

bool DuplexEngine::WavWriter::open(const QString& path, int sr, int channels) {
    close();
    f = nullptr;
    errno_t err = _wfopen_s(&f, (wchar_t*)path.utf16(), L"wb");
    if ((!f) || (err != 0)) return false;

    // WAV RIFF header (PCM 16-bit)
    fwrite("RIFF",1,4,f); write_le32(f, 0); // placeholder size
    fwrite("WAVE",1,4,f);
    fwrite("fmt ",1,4,f); write_le32(f,16);
    write_le16(f,1); // PCM
    write_le16(f,(quint16)channels);
    write_le32(f,(quint32)sr);
    write_le32(f,(quint32)(sr*channels*2));
    write_le16(f,(quint16)(channels*2));
    write_le16(f,16);
    fwrite("data",1,4,f); write_le32(f,0);
    dataBytes = 0;
    return true;
}

void DuplexEngine::WavWriter::writeInterleaved(const float* interleaved, size_t frames) {
    if (!f || frames==0) return;
    // convert float [-1;1] => int16
    std::vector<qint16> tmp(frames*2);
    for (size_t i=0;i<frames*2;i++){
        float x = interleaved[i];
        if (x > 1.f) x = 1.f; else if (x < -1.f) x = -1.f;
        int s = (int)lrintf(x * 32767.f);
        if (s>32767) s=32767; if (s<-32768) s=-32768;
        tmp[i] = (qint16)s;
    }
    fwrite(tmp.data(), sizeof(qint16), tmp.size(), f);
    dataBytes += (quint32)(tmp.size()*sizeof(qint16));
}

void DuplexEngine::WavWriter::close() {
    if (!f) return;
    long cur = ftell(f);
    // patch sizes
    fseek(f, 4, SEEK_SET);
    quint32 riffSize = 36 + dataBytes;
    write_le32(f, riffSize);
    fseek(f, 40, SEEK_SET);
    write_le32(f, dataBytes);
    fseek(f, cur, SEEK_SET);
    fclose(f); f=nullptr; dataBytes=0;
}

// ===== RingBuffer =====
size_t DuplexEngine::RingBuffer::push(const float* interleaved, size_t frames) {
    if (frames==0 || size==0) return 0;
    QMutexLocker lk(&m);
    size_t samples = frames*2;
    size_t written = 0;
    while (written < samples) {
        size_t freeSamp = (readPos <= writePos) ? (size - (writePos - readPos) - 1)
                                                : (readPos - writePos - 1);
        if (freeSamp == 0) break;
        size_t chunk = std::min(freeSamp, samples - written);
        size_t tail = std::min(chunk, size - writePos);
        memcpy(&buf[writePos], &interleaved[written], tail*sizeof(float));
        writePos = (writePos + tail) % size;
        written += tail;
        size_t remain = chunk - tail;
        if (remain) {
            memcpy(&buf[writePos], &interleaved[written], remain*sizeof(float));
            writePos = (writePos + remain) % size;
            written += remain;
        }
    }
    return written/2;
}
size_t DuplexEngine::RingBuffer::pop(float* interleaved, size_t frames) {
    if (frames==0 || size==0) return 0;
    QMutexLocker lk(&m);
    size_t samples = frames*2;
    size_t readn = 0;
    while (readn < samples) {
        size_t avail = (writePos >= readPos) ? (writePos - readPos)
                                             : (size - (readPos - writePos));
        if (avail == 0) break;
        size_t chunk = std::min(avail, samples - readn);
        size_t tail = std::min(chunk, size - readPos);
        memcpy(&interleaved[readn], &buf[readPos], tail*sizeof(float));
        readPos = (readPos + tail) % size;
        readn += tail;
        size_t remain = chunk - tail;
        if (remain) {
            memcpy(&interleaved[readn], &buf[readPos], remain*sizeof(float));
            readPos = (readPos + remain) % size;
            readn += remain;
        }
    }
    return readn/2;
}
void DuplexEngine::RingBuffer::clear() {
    QMutexLocker lk(&m);
    readPos = writePos = 0;
}

// ===== DuplexEngine =====
DuplexEngine::DuplexEngine(QObject* parent) : QObject(parent) {
  m_calibrationDurationSec = 0;
}

DuplexEngine::~DuplexEngine() {
    stop();
    closeStream();
}

void DuplexEngine::setDutFile(const QString& name)
{ 
  m_dutName = name;
}

bool DuplexEngine::openStream() {
    if (m_stream) return true;

    PaError err = paNoError;
    AppSettings s;

    PaStreamParameters inputParams{};
    int selIn = AudioEngine::instance()->selectedInput();
    inputParams.device = (selIn >= 0) ? selIn : Pa_GetDefaultInputDevice();
    if (inputParams.device == paNoDevice) {
      emit errorOccurred("No input device selected.");
      return false;
    }
    const PaDeviceInfo *diInp = Pa_GetDeviceInfo(inputParams.device);
    if (!diInp) { emit errorOccurred("Failed to get selected device info."); return false; }
    if (diInp->maxInputChannels < 2) {
      emit errorOccurred(QStringLiteral("Device \"%1\" does not provide 2 input channels.").arg(diInp->name));
      return false;
    }

    inputParams.channelCount = 2;
    inputParams.sampleFormat = paFloat32;
    inputParams.suggestedLatency = diInp->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = nullptr;

    const int candidates[] = { int(diInp->defaultSampleRate + 0.5), 48000, 44100, 96000 };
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

    if (!m_stim.generate(m_sampleRate)) {
      emit errorOccurred(m_stim.lastError());
      return false;
    }

    PaStreamParameters outParams{};
    int selOut = AudioEngine::instance()->selectedOutput();
    outParams.device = (selOut >= 0) ? selOut : Pa_GetDefaultOutputDevice();
    if (outParams.device == paNoDevice) {
      emit errorOccurred("No output device.");
      return false;
    }
    outParams.channelCount = 2;
    outParams.sampleFormat = paFloat32;
    const PaDeviceInfo *diOut = Pa_GetDeviceInfo(outParams.device);
    outParams.suggestedLatency = diOut ? diOut->defaultLowOutputLatency : 0.0;

    double sr = m_sampleRate; // use file's sample rate
    err = Pa_OpenStream(&m_stream,
                        (selIn !=paNoDevice ? &inputParams : nullptr),
                        (m_stim.ok() && selOut != paNoDevice ? &outParams : nullptr),
                        m_sampleRate,
                        512,
                        paNoFlag,
                        &DuplexEngine::paCallback,
                        this);
    if (err != paNoError) {
        emit errorOccurred(QStringLiteral("Pa_OpenStream failed: %1").arg(Pa_GetErrorText(err)));
        m_stream = nullptr;
        return false;
    }

    m_ring.init(size_t(m_sampleRate) * 2);
    m_tmpWriter.resize(512 * 2);

    m_stim.resetRead();
    return true;
}

void DuplexEngine::closeStream() {
    if (m_stream) {
        Pa_CloseStream(m_stream);
        m_stream = nullptr;
    }
    m_stim.clear();
}

QString DuplexEngine::getFilePath() 
{
    AppSettings s;
    return s.calibrationFolder() + "/" + m_dutName;
}

bool DuplexEngine::start_() {
  AppSettings s;
  m_calibrationDurationSec = s.calibrationDurationSec();
  
  if (m_running.load()) return true;
    if (s.calibrationFolder().isEmpty() || !QDir(s.calibrationFolder()).exists()) {
        emit errorOccurred("Recording folder doesn't exist.");
        return false;
    }
    if (!openStream()) return false;

    m_writer.reset(new WavWriter);
    QString path = getFilePath();
    if (path.isEmpty()) {
        emit errorOccurred("Can't build record file name.");
        return false;
    }
    if (!m_writer->open(path, m_sampleRate, 2)) {
        emit errorOccurred("Can't open WAV for writing.");
        m_writer.reset();
        return false;
    }
    m_writtenFramesInFile = 0;

    m_writerRun.store(true);
    m_writerThread_ = std::thread([this]{ writerThreadFunc(); });

    PaError err = Pa_StartStream(m_stream);
    if (err != paNoError) {
        emit errorOccurred(QStringLiteral("Pa_StartStream failed: %1").arg(Pa_GetErrorText(err)));
        m_writerRun.store(false);
        if (m_writerThread_.joinable()) m_writerThread_.join();
        m_writer.reset();
        return false;
    }

    m_stopRequested.store(false);
    m_timeMs.store(0);
    m_running.store(true);
    m_is_ready.store(true);

    m_pPortAudioWatchdog = new PortAudioWatchdog();
    m_pPortAudioWatchdog->startMonitoring(m_stream, 1000);

    return true;
}

bool DuplexEngine::re_start_() {
  m_writer.reset(new WavWriter);
  QString path = getFilePath();
  if (path.isEmpty()) {
      emit errorOccurred("Can't build record file name.");
      return false;
  }

  if (!m_writer->open(path, m_sampleRate, 2)) {
      emit errorOccurred("Can't open WAV for writing.");
      m_writer.reset();
      return false;
  }
  m_writtenFramesInFile = 0;

  m_writerRun.store(true);
  m_ring.clear();
  m_stim.resetRead();

  m_stopRequested.store(false);
  m_timeMs.store(0);
  m_running.store(true);
  m_lastMs = 0;
  m_is_ready.store(true);


  if (m_pPortAudioWatchdog)
    m_pPortAudioWatchdog->continueMonitoring();


  return true;
}

void DuplexEngine::stop() {
    if (!m_running.load()) return;

    if (m_pPortAudioWatchdog)
    {
      m_pPortAudioWatchdog->stopMonitoring();
      m_pPortAudioWatchdog->disconnect();
      m_pPortAudioWatchdog->deleteLater();
      m_pPortAudioWatchdog = nullptr;
    }

    m_stopRequested.store(true);

    if (m_stream) Pa_StopStream(m_stream);
    closeStream();

    m_writerRun.store(false);
    if (m_writerThread_.joinable()) m_writerThread_.join();
    if (m_writer) { m_writer->close(); m_writer.reset(); }

    m_calibrationDurationSec = 0;

    m_running.store(false);
    m_is_ready.store(false);
    emit finished();
}

// ====== PortAudio callback ======
int DuplexEngine::paCallback(
  const void* input, 
  void* output,
  unsigned long frameCount,
  const PaStreamCallbackTimeInfo*,
  PaStreamCallbackFlags statusFlags,
  void* userData)
{
  if (statusFlags)
  {
    PortAudioWatchdog* pPortAudioWatchdog = static_cast<DuplexEngine*>(userData)->getPortAudioWatchdogPtr();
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

    if (statusFlags & paOutputUnderflow)
    {
      qDebug() << "[PortAudio] Output underflow\n";
      if (pPortAudioWatchdog)
        pPortAudioWatchdog->setOutputUnderflow();
    }

    if (statusFlags & paOutputOverflow)
    {
      qDebug() << "[PortAudio] Output overflow\n";
      if (pPortAudioWatchdog)
        pPortAudioWatchdog->setOutputOverflow();
    }
  }

  return static_cast<DuplexEngine*>(userData)->processAudio(
        static_cast<const float*>(input),
        static_cast<float*>(output),
        frameCount
    );
}

int DuplexEngine::processAudio(const float* in, float* out, unsigned long frames) {
    if (in) {
        double accL=0.0, accR=0.0;
        for (unsigned long i=0;i<frames;i++){
            float L = in[2*i+0];
            float R = in[2*i+1];
            accL += double(L)*L;
            accR += double(R)*R;
        }
        float rmsL = float(qSqrt(accL / double(frames)));
        float rmsR = float(qSqrt(accR / double(frames)));
        m_lastL = 0.9f*m_lastL + 0.1f*rmsL;
        m_lastR = 0.9f*m_lastR + 0.1f*rmsR;
        if (m_is_ready)
        {
          m_ring.push(in, frames);
        }
    }

    if (out) {
        if (m_stim.ok() && m_is_ready) {
          
            size_t got = m_stim.pull(out, frames);
            if (got < frames) {
                memset(out + got*2, 0, (frames-got)*2*sizeof(float));
            }
        } else {
            memset(out, 0, frames*2*sizeof(float));
        }
    }

    qint64 t = m_timeMs.load() + (1000LL * frames / m_sampleRate);
    m_timeMs.store(t);

    return paContinue;
}

void DuplexEngine::writerThreadFunc() {
    const int notifyEveryMs = 100;
    m_lastMs = 0;

    std::vector<float> chunk(512*2);
    while (m_writerRun.load()) {
        size_t got = m_ring.pop(chunk.data(), 512);
        if (got == 0 || !m_is_ready) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            continue;
        }

        if (m_writer) {
            m_writer->writeInterleaved(chunk.data(), got);
            m_writtenFramesInFile += (qint64)got;

            if (m_stim.ok())
            {
              if (m_writtenFramesInFile >= (qint64)m_stim.totalFrames())
              {
                m_writer->close();
                m_is_ready.store(false);

                if (m_pPortAudioWatchdog)
                  m_pPortAudioWatchdog->pauseMonitoring();

                emit eofRecording();
                m_lastMs = 0;
              }
            }
            else
            {
              qint64 framesLimit = qint64(m_calibrationDurationSec * double(m_sampleRate));
              if (m_writtenFramesInFile >= framesLimit) 
              {
                m_writer->close();
                m_is_ready.store(false);
                m_lastMs = 0;

                if (m_pPortAudioWatchdog)
                  m_pPortAudioWatchdog->pauseMonitoring();

                emit eofRecording();
              }
            }
        }

        qint64 now = m_timeMs.load();
        if (now - m_lastMs >= notifyEveryMs) {
            m_lastMs = now;
            float L = m_lastL, R = m_lastR;
            QMetaObject::invokeMethod(this, [this,L,R,now](){
                emit updateInputLevels(L,R);
                emit updateTimeMs(now);
            }, Qt::QueuedConnection);
        }
    }
}

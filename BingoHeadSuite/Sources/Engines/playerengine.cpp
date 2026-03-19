#include "playerengine.h"
#include "audioengine.h"
#include "Helpers/appsettings.h"
#include "Helpers/CalibrationStorage.h"

#include <QDataStream>
#include <QFileInfo>
#include <QDebug>
#include <cstring>


#include "../Tools/IRFilter/IRFilter.h"

PlayerEngine::PlayerEngine(QObject* parent): QObject(parent) {}
PlayerEngine::~PlayerEngine() { stop(); }

static bool readChunk(QFile& f, char id[4], quint32& size) {
    if (f.read(id,4) != 4) return false;
    QDataStream ds(&f); ds.setByteOrder(QDataStream::LittleEndian);
    if (f.atEnd()) return false;
    ds >> size;
    return !ds.atEnd();
}

bool PlayerEngine::openWav(const QString& path) {
  memset(m_l_samples, 0, sizeof(m_l_samples));
  memset(m_r_samples, 0, sizeof(m_r_samples));
  m_samples_pos = 0;

    closeWav();
    m_f.setFileName(path);
    if (!m_f.open(QIODevice::ReadOnly)) return false;

    char id[4]; quint32 size = 0;
    if (m_f.read(id,4)!=4 || std::strncmp(id,"RIFF",4)!=0) return false;
    QDataStream ds(&m_f); ds.setByteOrder(QDataStream::LittleEndian);
    ds >> size;
    if (m_f.read(id,4)!=4 || std::strncmp(id,"WAVE",4)!=0) return false;

    m_processedWaveFlag = false;
    bool fmtOK=false, dataOK=false;
    while (!m_f.atEnd()) {
        if (!readChunk(m_f, id, size)) break;
        if (std::strncmp(id,"fmt ",4)==0) {
            quint16 audioFmt=0; ds >> audioFmt; ds >> m_channels; ds >> m_sampleRate;
            quint32 byteRate=0; quint16 blockAlign=0; ds >> byteRate; ds >> blockAlign; ds >> m_bitsPerSample;
            m_f.seek(m_f.pos() + (size - 16)); // skip rest
            fmtOK = (audioFmt==1 && m_channels==2 && m_bitsPerSample==16);
        } else if (std::strncmp(id,"data",4)==0) {
            m_dataStart = quint32(m_f.pos());
            m_dataBytes = size;
            dataOK = true;
            break;
        }
        else if (std::strncmp(id, "ATAG", 4) == 0) {
          quint32 ver = 0, flags = 0;
          ds >> ver; ds >> flags;
          m_processedWaveFlag = (flags & 1u) != 0;
          if (size > 8) m_f.seek(m_f.pos() + (size - 8));
        }
        else {
            m_f.seek(m_f.pos()+size);
        }
    }
    if (!(fmtOK && dataOK && (m_dataBytes > m_sampleRate) && (m_sampleRate > 0))) return false;
    m_posBytes.store(0);
    return true;
}

void PlayerEngine::closeWav() {
    if (m_f.isOpen()) m_f.close();
    m_posBytes.store(0);
}

bool PlayerEngine::playFile_(const QString& path) {
    stop();

    AppSettings s;
    if (!openWav(path)) {
        emit errorOccurred(QStringLiteral("Unsupported WAV or cannot open:\n%1").arg(path));
        return false;
    }
    m_path = path;

    // Setup PortAudio output
    if (!AudioEngine::instance()->initialize()) {
        emit errorOccurred("PortAudio init failed");
        closeWav();
        return false;
    }

    if (m_LFilter_)
    {
      delete(m_LFilter_);
      m_LFilter_ = NULL;
    }
    if (m_RFilter_)
    {
      delete(m_RFilter_);
      m_RFilter_ = NULL;
    }

    if (m_StereoLookaheadLimiter)
    {
      delete m_StereoLookaheadLimiter;
      m_StereoLookaheadLimiter = NULL;
    }

    const QString selectedPath = s.playbackCalibrationProfile();
    if (selectedPath != "(none)")
    {
      CalibrationProfile prof;
      QString err;
      if (CalibrationStorage::loadFromJson(selectedPath, prof, &err)) {
        if (prof.sampleRate == m_sampleRate) {
          m_LFilter_ = new IRFilter();
          m_RFilter_ = new IRFilter();

          std::vector<complex_type> Hl, Hr;
          Hl.resize(prof.spectrumSize);
          Hr.resize(prof.spectrumSize);

          for (int si = 0; si < prof.spectrumSize; si++) {
            Hl[si].re = prof.dut1.H_re[si];
            Hl[si].im = prof.dut1.H_im[si];
            Hr[si].re = prof.dut2.H_re[si];
            Hr[si].im = prof.dut2.H_im[si];
          }

          m_LFilter_->Init(Hl.data(), prof.spectrumSize);
          m_RFilter_->Init(Hr.data(), prof.spectrumSize);

          // Limiter
          m_StereoLookaheadLimiter = new StereoLookaheadLimiter(
            m_sampleRate,
            s.stereoLimiterCeilingDb(),
            s.stereoLimiterKneeDb(),
            s.stereoLimiterLookaheadMs(),
            s.stereoLimiterAttackMs(),
            s.stereoLimiterReleaseMs());
        }
      }

    }

    PaStreamParameters out{};
    int selOut = AudioEngine::instance()->selectedOutput();
    out.device = (selOut>=0)? selOut : Pa_GetDefaultOutputDevice();
    if (out.device == paNoDevice) {
        emit errorOccurred("No output device.");
        closeWav();
        return false;
    }
    out.channelCount = 2;
    out.sampleFormat = paFloat32;
    const PaDeviceInfo* di = Pa_GetDeviceInfo(out.device);
    out.suggestedLatency = di ? di->defaultLowOutputLatency : 0.0;

    double sr = m_sampleRate; // use file's sample rate
    PaError err = Pa_OpenStream(&m_stream, nullptr, &out, sr, 512, paClipOff, &PlayerEngine::paCallback, this);
    if (err != paNoError) {
        emit errorOccurred(QStringLiteral("Pa_OpenStream failed: %1").arg(Pa_GetErrorText(err)));
        closeWav();
        return false;
    }

    m_run.store(true);
    m_playing.store(true);
    m_paused.store(false);
    m_ioThread_ = std::thread(&PlayerEngine::ioLoop, this);

    err = Pa_StartStream(m_stream);
    if (err != paNoError) {
        emit errorOccurred(QStringLiteral("Pa_StartStream failed: %1").arg(Pa_GetErrorText(err)));
        m_run.store(false);
        if (m_ioThread_.joinable()) m_ioThread_.join();
        Pa_CloseStream(m_stream); m_stream=nullptr;
        closeWav();
        m_playing.store(false);
        return false;
    }

    m_pPortAudioWatchdog = new PortAudioWatchdog();
    m_pPortAudioWatchdog->startMonitoring(m_stream, 1000);

    emit stateChanged(true, false, false, path);
    return true;
}

void PlayerEngine::stop() {
  if (m_pPortAudioWatchdog)
  {
    m_pPortAudioWatchdog->stopMonitoring();
    m_pPortAudioWatchdog->disconnect();
    m_pPortAudioWatchdog->deleteLater();
    m_pPortAudioWatchdog = nullptr;
  }

  m_run.store(false);
  m_playing.store(false);
  m_paused.store(false);

  if (m_stream) {
    Pa_StopStream(m_stream);
  }

  if (m_ioThread_.joinable()) m_ioThread_.join();

  if (m_stream) {
    Pa_CloseStream(m_stream);
    m_stream = nullptr;
  }

  closeWav();
  emit stateChanged(false, false, false, QString());
}

void PlayerEngine::pause() {
    m_paused.store(true);
    emit stateChanged(true, true, false, m_path);
}

void PlayerEngine::resume() {
    m_paused.store(false);
    emit stateChanged(true, false, false, m_path);
}

void PlayerEngine::seekNorm(double norm01) {
    if (norm01 < 0) norm01 = 0; if (norm01 > 1) norm01 = 1;
    quint64 target = quint64(norm01 * m_dataBytes) & ~quint64(3); // align to sample pair
    m_posBytes.store(target);
}

int PlayerEngine::paCallback(
  const void*, 
  void* output, 
  unsigned long frames,
  const PaStreamCallbackTimeInfo*, 
  PaStreamCallbackFlags statusFlags,
  void* userData) 
{
  if (statusFlags)
  {
    PortAudioWatchdog* pPortAudioWatchdog = static_cast<PlayerEngine*>(userData)->getPortAudioWatchdogPtr();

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
  return static_cast<PlayerEngine*>(userData)->process(static_cast<float*>(output), frames);
}

int PlayerEngine::process(float* out, unsigned long frames) {
    if (!m_playing.load() || m_paused.load()) {
        std::memset(out, 0, sizeof(float)*frames*2);
        return paContinue;
    }

    // Pull PCM16 from file buffer at position m_posBytes, convert to float32
    const quint32 bytesPerFrame = 4; // 2ch * 16bit
    quint64 pos = m_posBytes.load();
    quint64 remain = m_dataBytes - qMin<quint64>(m_dataBytes, pos);
    quint64 needBytes = quint64(frames) * bytesPerFrame;
    char tmp[4096*4];
    unsigned long written = 0;

    while (written < frames) {
        if (remain == 0) {
            // End of file: fill rest with zeros and signal stop in io thread
            std::memset(out + written*2, 0, sizeof(float)*(frames-written)*2);
            break;
        }
        quint64 chunkBytes = qMin<quint64>(needBytes - (written*bytesPerFrame), sizeof(tmp));
        quint64 toRead = qMin<quint64>(chunkBytes, remain);
        m_f.seek(m_dataStart + pos);
        qint64 got = m_f.read(tmp, toRead);
        if (got <= 0) {
            std::memset(out + written*2, 0, sizeof(float)*(frames-written)*2);
            break;
        }
        // convert
        const qint16* s = reinterpret_cast<const qint16*>(tmp);
        int nsamples = int(got/2);
        float lSum = 0.f, rSum = 0.f;
        for (int i=0; i<nsamples/2 && written<frames; ++i) {
            float l = s[i*2]   / 32768.0f;
            float r = s[i*2+1] / 32768.0f;

            ///////////////////////////////////////////////////
            if (!m_processedWaveFlag && m_isProcessingEnabled) {
              if (m_LFilter_) {
                l = m_LFilter_->PerformSampleFloat(l);
              }
              if (m_RFilter_) {
                r = m_RFilter_->PerformSampleFloat(r);
              }
              if (m_StereoLookaheadLimiter) {
                m_StereoLookaheadLimiter->process(&l, &r, 1);
              }

            }
            ///////////////////////////////////////////////////
            if (l < -1) l = -1;
            else if (l > 1) l = 1;
            if (r < -1) r = -1;
            else if (r > 1) r = 1;
            ///////////////////////////////////////////////////

            out[written*2] = l;
            out[written*2+1] = r;
            ++written;
            //
            m_l_samples[m_samples_pos] = l;
            m_r_samples[m_samples_pos] = r;
            m_samples_pos++;
            if (m_samples_pos >= 2048)
              m_samples_pos = 0;
        }

        pos += got;
        remain = m_dataBytes - qMin<quint64>(m_dataBytes, pos);
    }

    float lSum = 0.f, rSum = 0.f;
    for (unsigned long i = 0; i < frames; ++i) {
      lSum += fabsf(out[i * 2]);
      rSum += fabsf(out[i * 2 + 1]);
    }
    float lAvg = (frames ? lSum / frames : 0.f);
    float rAvg = (frames ? rSum / frames : 0.f);
    m_levelL = 0.7f * m_levelL + 0.3f * lAvg;
    m_levelR = 0.7f * m_levelR + 0.3f * rAvg;
    emit updateLevels(m_levelL, m_levelR);

    m_posBytes.store(pos);

    double posMsD = double(pos / bytesPerFrame) / double(m_sampleRate);
    double totMsD = double(m_dataBytes / bytesPerFrame) / double(m_sampleRate);

    qint64 posMs = qint64(1000.0 * posMsD);
    qint64 totMs = qint64(1000.0 * totMsD);
    emit tick(posMs, totMs);

    return paContinue;
}

void PlayerEngine::ioLoop() {
  while (m_run.load()) {
    if (!m_stream) break;
    if (m_posBytes.load() >= m_dataBytes) break; // EOF
    Pa_Sleep(20);
  }

  const bool naturalEnd = m_run.load() && m_stream && (m_posBytes.load() >= m_dataBytes);
  if (naturalEnd) {
    if (m_pPortAudioWatchdog)
      m_pPortAudioWatchdog->stopMonitoring();
    //
    Pa_StopStream(m_stream);
    Pa_CloseStream(m_stream);
    m_stream = nullptr;
    
    closeWav();
    m_playing.store(false);
    m_paused.store(false);
    emit stateChanged(false, false, true, QString());
  }
}
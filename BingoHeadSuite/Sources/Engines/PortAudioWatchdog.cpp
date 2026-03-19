#include "PortAudioWatchdog.h"

PortAudioWatchdog :: PortAudioWatchdog(QObject* parent) : QObject(parent), m_stream(nullptr)
{
  connect(&m_timer, &QTimer::timeout, this, &PortAudioWatchdog::checkStream);
}

void PortAudioWatchdog :: startMonitoring(PaStream* stream, int intervalMs)
{
  m_stream = stream;
  m_intervalMs = intervalMs;
  m_timer.start(intervalMs);
}

void PortAudioWatchdog :: stopMonitoring()
{
  m_timer.stop();
  m_stream = nullptr;
}

void PortAudioWatchdog::pauseMonitoring()
{
  m_timer.stop();
}

void PortAudioWatchdog::continueMonitoring()
{
  m_timer.start(m_intervalMs);
}

void PortAudioWatchdog::setInputUnderflow()
{
  m_isInputUnderflow = true;
}

void PortAudioWatchdog::setInputOverflow()
{
  m_isInputOverflow = true;
}

void PortAudioWatchdog::setOutputUnderflow()
{
  m_isOutputUnderflow = true;
}

void PortAudioWatchdog::setOutputOverflow() 
{
  m_isOutputOverflow = true;
}

void PortAudioWatchdog :: checkStream()
{
  if (!m_stream) return;

  if (!Pa_IsStreamActive(m_stream)) {
     emit streamError("Stream is not active");
  }

  if (Pa_IsStreamStopped(m_stream)) {
     emit streamError("Stream is stopped");
  }

  /*
  const PaHostErrorInfo* hostErr = Pa_GetLastHostErrorInfo();
  if (hostErr && hostErr->errorCode != 0) 
  {
    QString msg = QString("Host error [%1]: %2").arg(hostErr->errorCode).arg(hostErr->errorText);
    emit streamError(msg);
  }
  */

  if (m_isInputUnderflow)
  {
    emit streamError("[PortAudio] Input underflow\n");
    m_isInputUnderflow = false;
  }

  if (m_isInputOverflow)
  {
    emit streamError("[PortAudio] Input overflow\n");
    m_isInputOverflow = false;
  }

  if (m_isOutputUnderflow)
  {
    emit streamError("[PortAudio] Output underflow\n");
    m_isOutputUnderflow = false;
  }

  if (m_isOutputOverflow)
  {
    emit streamError("[PortAudio] Output overflow\n");
    m_isOutputOverflow = false;
  }
}

#pragma once

#include <QObject>
#include <QTimer>
#include <QString>
#include <portaudio.h>

class PortAudioWatchdog : public QObject
{
    Q_OBJECT

public:
    explicit PortAudioWatchdog(QObject* parent = nullptr);

    void startMonitoring(PaStream* stream, int intervalMs = 1000);

    void stopMonitoring();

    void pauseMonitoring();
    void continueMonitoring();

    void setInputUnderflow();
    void setInputOverflow();
    void setOutputUnderflow();
    void setOutputOverflow();

signals:
    void streamError(const QString& message);

private slots:
    void checkStream();

private:
    QTimer m_timer;
    PaStream* m_stream = nullptr;
    int m_intervalMs = 0;

    bool m_isInputUnderflow = false;
    bool m_isInputOverflow = false;
    bool m_isOutputUnderflow = false;
    bool m_isOutputOverflow = false;
};

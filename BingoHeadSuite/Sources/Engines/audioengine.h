#pragma once
#include <QObject>
#include <QVector>
#include <QString>
#include <portaudio.h>

struct HostApiInfo {
    int index = -1;
    QString name;
};

struct DeviceInfo {
    int index = -1;
    int hostApi = -1;
    QString name;
    bool isInput = false;
    bool isOutput = false;
    int maxInputChannels = 0;
    int maxOutputChannels = 0;
    double defaultSampleRate = 0.0;
    double defaultLowInputLatency = 0.0;
    double defaultLowOutputLatency = 0.0;
};

class AudioEngine : public QObject {
    Q_OBJECT
public:
    static AudioEngine* instance();

    bool initialize();
    void terminate();
    bool isInitialized() const { return m_initialized; }

    QVector<HostApiInfo> enumerateHostApis() const;
    QVector<DeviceInfo> enumerateDevices(int hostApiFilter = -1) const;

    int defaultInputDevice() const;
    int defaultOutputDevice() const;
    int defaultInputDeviceForApi(int hostApi) const;
    int defaultOutputDeviceForApi(int hostApi) const;

    void setSelectedInput(int id) { m_selectedInput = id; }
    void setSelectedOutput(int id) { m_selectedOutput = id; }
    int selectedInput() const { return m_selectedInput; }
    int selectedOutput() const { return m_selectedOutput; }

private:
    explicit AudioEngine(QObject* parent = nullptr);
    ~AudioEngine();

    bool m_initialized = false;
    int m_selectedInput = -1;
    int m_selectedOutput = -1;
};

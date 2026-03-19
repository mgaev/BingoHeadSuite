#include "audioengine.h"
#include <QDebug>

static AudioEngine* g_instance = nullptr;

AudioEngine* AudioEngine::instance() {
    if (!g_instance) g_instance = new AudioEngine();
    return g_instance;
}

AudioEngine::AudioEngine(QObject* parent) : QObject(parent) {}
AudioEngine::~AudioEngine() { terminate(); }

bool AudioEngine::initialize() {
    if (m_initialized) return true;
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        qWarning() << "PortAudio init failed:" << Pa_GetErrorText(err);
        return false;
    }
    m_initialized = true;
    return true;
}

void AudioEngine::terminate() {
    if (!m_initialized) return;
    Pa_Terminate();
    m_initialized = false;
}

QVector<HostApiInfo> AudioEngine::enumerateHostApis() const {
    QVector<HostApiInfo> result;
    if (!m_initialized) return result;

    int count = Pa_GetHostApiCount();
    if (count < 0) {
        qWarning() << "Pa_GetHostApiCount error:" << Pa_GetErrorText(count);
        return result;
    }
    for (int i = 0; i < count; ++i) {
        const PaHostApiInfo* api = Pa_GetHostApiInfo(i);
        if (!api) continue;
        HostApiInfo h;
        h.index = i;
        h.name = QString::fromUtf8(api->name);
        result.push_back(h);
    }
    return result;
}

QVector<DeviceInfo> AudioEngine::enumerateDevices(int hostApiFilter) const {
    QVector<DeviceInfo> list;
    if (!m_initialized) return list;

    int count = Pa_GetDeviceCount();
    if (count < 0) {
        qWarning() << "Pa_GetDeviceCount error:" << Pa_GetErrorText(count);
        return list;
    }

    for (int i = 0; i < count; ++i) {
        const PaDeviceInfo* di = Pa_GetDeviceInfo(i);
        if (!di) continue;
        if (hostApiFilter >= 0 && di->hostApi != hostApiFilter) continue;

        DeviceInfo d;
        d.index = i;
        d.hostApi = di->hostApi;
        d.name = QString::fromUtf8(di->name);
        d.isInput = di->maxInputChannels > 0;
        d.isOutput = di->maxOutputChannels > 0;
        d.maxInputChannels = di->maxInputChannels;
        d.maxOutputChannels = di->maxOutputChannels;
        d.defaultSampleRate = di->defaultSampleRate;
        d.defaultLowInputLatency = di->defaultLowInputLatency;
        d.defaultLowOutputLatency = di->defaultLowOutputLatency;
        list.push_back(d);
    }
    return list;
}

int AudioEngine::defaultInputDevice() const {
    return m_initialized ? Pa_GetDefaultInputDevice() : -1;
}

int AudioEngine::defaultOutputDevice() const {
    return m_initialized ? Pa_GetDefaultOutputDevice() : -1;
}

int AudioEngine::defaultInputDeviceForApi(int hostApi) const {
    if (!m_initialized || hostApi < 0) return -1;
    const PaHostApiInfo* api = Pa_GetHostApiInfo(hostApi);
    return api ? api->defaultInputDevice : -1;
}

int AudioEngine::defaultOutputDeviceForApi(int hostApi) const {
    if (!m_initialized || hostApi < 0) return -1;
    const PaHostApiInfo* api = Pa_GetHostApiInfo(hostApi);
    return api ? api->defaultOutputDevice : -1;
}

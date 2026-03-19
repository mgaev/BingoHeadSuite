#pragma once
#include <cstdint>
#include <cstdio>
#include <QString>

class WavWritePcm16Stereo
{
public:
    WavWritePcm16Stereo() = default;
    ~WavWritePcm16Stereo() { if (m_f) close(); }

    bool open(const QString& path, int sampleRate);
    bool writeInterleavedFloat(const float* lr, size_t frames);
    bool writeInterleavedS16(const int16_t* lr, size_t frames);
    void setProcessedApplied(bool v) { m_processed = v; }
    bool close();
    bool isOpen() { return m_f != nullptr; }

private:
    bool writeHeaderPlaceholders();
    void putU16(uint16_t v);
    void putU32(uint32_t v);

private:
    FILE* m_f = nullptr;
    int   m_sr = 0;
    uint32_t m_dataBytes = 0;
    long m_riffSizePos = 0;
    long m_dataSizePos = 0;
    bool m_processed = false;
};

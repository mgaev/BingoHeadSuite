#include "wav_writer_procflag.h"

#if defined(_WIN32)
#include <windows.h>
#endif
#include <algorithm>
#include <cstring>
#include <vector>

void WavWritePcm16Stereo::putU16(uint16_t v){ std::fwrite(&v,1,2,m_f); }
void WavWritePcm16Stereo::putU32(uint32_t v){ std::fwrite(&v,1,4,m_f); }

bool WavWritePcm16Stereo::open(const QString& path, int sampleRate)
{
    if (m_f) return false;
    m_sr = sampleRate;
#if defined(_WIN32)
    m_f = nullptr;
    errno_t err = _wfopen_s(&m_f, (const wchar_t*)path.utf16(), L"wb+");
    if ((!m_f) || (err != 0)) return false;
#else
    m_f = std::fopen(path.toUtf8().constData(), "wb+");
    if (!m_f) return false;
#endif
    m_dataBytes = 0;
    return writeHeaderPlaceholders();
}

bool WavWritePcm16Stereo::writeHeaderPlaceholders()
{
    if (!m_f) return false;
    std::fwrite("RIFF",1,4,m_f);
    m_riffSizePos = std::ftell(m_f);
    putU32(0);
    std::fwrite("WAVE",1,4,m_f);

    std::fwrite("fmt ",1,4,m_f);
    putU32(16);
    putU16(1);
    putU16(2);
    putU32(uint32_t(m_sr));
    putU32(uint32_t(m_sr*2*2));
    putU16(4);
    putU16(16);

    std::fwrite("data",1,4,m_f);
    m_dataSizePos = std::ftell(m_f);
    putU32(0);
    return true;
}

bool WavWritePcm16Stereo::writeInterleavedFloat(const float* lr, size_t frames)
{
    if (!m_f || !lr || frames==0) return false;
    std::vector<int16_t> tmp; tmp.resize(frames*2);
    for (size_t i=0;i<frames*2;i++){
        float x = max(-1.f, min(1.f, lr[i]));
        tmp[i] = (int16_t)lrintf(x * 32767.f);
    }
    return writeInterleavedS16(tmp.data(), frames);
}

bool WavWritePcm16Stereo::writeInterleavedS16(const int16_t* lr, size_t frames)
{
    if (!m_f || !lr || frames==0) return false;
    size_t wrote = std::fwrite(lr, sizeof(int16_t)*2, frames, m_f);
    m_dataBytes += uint32_t(wrote * sizeof(int16_t) * 2);
    return wrote == frames;
}

bool WavWritePcm16Stereo::close()
{
    if (!m_f) return false;

    std::fseek(m_f, 0, SEEK_END);
    long fileEndBeforeTag = std::ftell(m_f);

    uint32_t ver=1, flags = m_processed ? 1u : 0u;
    std::fwrite("ATAG",1,4,m_f);
    uint32_t payload = 8;
    putU32(payload);
    putU32(ver);
    putU32(flags);
    if (payload & 1u) std::fputc(0, m_f);

    long fileEndAfterTag = std::ftell(m_f);
    uint32_t riffSize = uint32_t(fileEndAfterTag - 8);

    std::fseek(m_f, m_dataSizePos, SEEK_SET);
    putU32(m_dataBytes);

    std::fseek(m_f, m_riffSizePos, SEEK_SET);
    putU32(riffSize);

    std::fseek(m_f, 0, SEEK_END);
    std::fclose(m_f);
    m_f=nullptr;
    return true;
}

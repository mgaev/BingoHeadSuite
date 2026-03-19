#pragma once
#include <vector>
#include <cmath>

class StereoLookaheadLimiter
{
public:
    explicit StereoLookaheadLimiter(
      double sampleRate,
      double ceilingDb,
      double kneeDb,
      double lookaheadMs,
      double attackMs,
      double releaseMs)
        : m_sr(sampleRate)
    {
        setCeilingDb(ceilingDb);
        setKneeDb(kneeDb);
        setLookaheadMs(lookaheadMs);
        setAttackMs(attackMs);
        setReleaseMs(releaseMs);

        reset();
    }

    void setCeilingDb(double db)   { m_ceiling = db2lin(db); }
    void setKneeDb(double db)      { m_knee = std::max(0.0, db); }
    void setLookaheadMs(double ms) { m_lookahead = std::max(0.0, ms); allocDelay(); }
    void setAttackMs(double ms)    { m_attack = std::max(0.02, ms);   updateCoefs(); }
    void setReleaseMs(double ms)   { m_release = std::max(0.5, ms);   updateCoefs(); }

    void process(float* L, float* R, int n)
    {
        if (n <= 0) return;
        for (int i = 0; i < n; ++i)
        {
            const float inL = L[i];
            const float inR = R[i];

            const double peak = std::max(std::fabs(double(inL)), std::fabs(double(inR)));

            const double g_req = requiredGain(peak);

            if (g_req < m_gain) {
                m_gain = m_gain + m_attackA * (g_req - m_gain);
            } else {
                m_gain = m_gain + m_releaseA * (g_req - m_gain);
            }

            pushDelay(inL, inR);
            float dL, dR; popDelay(dL, dR);

            L[i] = float(dL * m_gain);
            R[i] = float(dR * m_gain);
        }
    }

    void reset()
    {
        m_gain = 1.0;
        allocDelay();
    }

private:
    static inline double db2lin(double db) { return std::pow(10.0, db / 20.0); }

    static inline double clamp01(double x)
    {
        return (x < 0.0) ? 0.0 : (x > 1.0) ? 1.0 : x;
    }

    void allocDelay()
    {
        const int samples = int(std::round(m_lookahead * 0.001 * m_sr));
        m_delayN = std::max(0, samples);
        m_dl.assign(m_delayN + 1, 0.0f);
        m_dr.assign(m_delayN + 1, 0.0f);
        m_wptr = m_rptr = 0;
    }

    void updateCoefs()
    {
        const double atkSamp = std::max(1.0, m_attack * 0.001 * m_sr);
        const double relSamp = std::max(1.0, m_release * 0.001 * m_sr);

        m_attackA  = std::exp(-1.0 / atkSamp);
        m_releaseA = std::exp(-1.0 / relSamp);

        m_attackA  = 1.0 - m_attackA;
        m_releaseA = 1.0 - m_releaseA;
    }

    double requiredGain(double peak) const
    {
        if (peak <= 0.0) return 1.0;

        const double th   = m_ceiling;
        const double knee = db2lin(m_knee) - 1.0;

        if (peak <= th) return 1.0;

        if (m_knee > 0.0 && peak < th * (1.0 + knee))
        {
            const double a = (peak - th) / (th * knee);
            const double hard = th / peak;
            return (1.0 - a) * 1.0 + a * hard;
        }

        return th / peak;
    }

    void pushDelay(float l, float r)
    {
        if (m_delayN == 0) { m_lastDL = l; m_lastDR = r; return; }
        m_dl[m_wptr] = l; m_dr[m_wptr] = r;
        m_wptr++; if (m_wptr > m_delayN) m_wptr = 0;
    }

    void popDelay(float& l, float& r)
    {
        if (m_delayN == 0) { l = m_lastDL; r = m_lastDR; return; }
        l = m_dl[m_rptr]; r = m_dr[m_rptr];
        m_rptr++; if (m_rptr > m_delayN) m_rptr = 0;
    }

private:
    double m_sr = 48000.0;
    double m_ceiling = db2lin(-0.1);
    double m_knee = 3.0;
    double m_lookahead = 2.0;
    double m_attack = 0.1;
    double m_release = 50.0;

    double m_gain = 1.0;
    double m_attackA = 0.2;
    double m_releaseA = 0.01;

    int m_delayN = 0;
    std::vector<float> m_dl, m_dr;
    int m_wptr = 0, m_rptr = 0;
    float m_lastDL = 0.0f, m_lastDR = 0.0f;
};

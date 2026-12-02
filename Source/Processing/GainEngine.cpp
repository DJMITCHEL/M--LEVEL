#include "GainEngine.h"
#include <algorithm>
#include <cmath>

namespace MLevel
{
void GainEngine::prepare (double sampleRate, int numChannels, float initialGainDb)
{
    sr = sampleRate > 0.0 ? sampleRate : 44100.0;
    numCh = juce::jlimit (1, kMaxChannels, numChannels);
    lookahead = std::max (1, (int) std::lround (sr * 0.0015));   // 1.5 ms
    avgLen = lookahead / 2 + 1;

    delay.assign ((size_t) numCh, std::vector<float> ((size_t) lookahead, 0.0f));
    gRing.assign ((size_t) lookahead + 1, 1.0f);
    mRing.assign ((size_t) avgLen, 1.0f);
    delayPos = gPos = mPos = 0;
    released = 1.0f;
    relCoef = std::exp (-1.0f / (0.05f * (float) sr));            // release 50 ms

    currentDb = targetDb = initialGainDb;
    stepsLeft = 0;
    step = 0.0f;
    gainLin = juce::Decibels::decibelsToGain (currentDb);
    setResponse (50.0f);
}

void GainEngine::setResponse (float percent) noexcept
{
    const float p = juce::jlimit (0.0f, 100.0f, percent);
    const double ms = 20.0 * std::pow (100.0, (double) p / 100.0);
    rampSamples = std::max (1, (int) (ms * 0.001 * sr));
}

void GainEngine::setTargetGainDb (float db) noexcept
{
    db = juce::jlimit (-24.0f, 24.0f, db);
    if (db == targetDb)
        return;
    targetDb = db;
    stepsLeft = rampSamples;
    step = (targetDb - currentDb) / (float) rampSamples;
}

void GainEngine::setCeiling (float ceilingDb, bool enabled) noexcept
{
    ceilingLin = juce::Decibels::decibelsToGain (juce::jlimit (-12.0f, 0.0f, ceilingDb));
    limiterOn = enabled;
}

void GainEngine::process (juce::AudioBuffer<float>& buffer) noexcept
{
    const int n = buffer.getNumSamples();
    const int chans = std::min (buffer.getNumChannels(), numCh);
    if (n <= 0 || chans <= 0)
        return;

    float* ptr[kMaxChannels] = {};
    for (int c = 0; c < chans; ++c)
        ptr[c] = buffer.getWritePointer (c);

    const int gSize = (int) gRing.size();
    const int mSize = (int) mRing.size();

    for (int i = 0; i < n; ++i)
    {
        if (stepsLeft > 0)
        {
            currentDb += step;
            if (--stepsLeft == 0)
                currentDb = targetDb;
            gainLin = juce::Decibels::decibelsToGain (currentDb);
        }

        float x[kMaxChannels] = {};
        float peak = 0.0f;
        for (int c = 0; c < chans; ++c)
        {
            x[c] = ptr[c][i] * gainLin;
            peak = std::max (peak, std::abs (x[c]));
        }

        // ganancia requerida por la muestra entrante
        const float gt = (limiterOn && peak > ceilingLin) ? ceilingLin / peak : 1.0f;
        gRing[(size_t) gPos] = gt;
        if (++gPos >= gSize) gPos = 0;

        float m = 1.0f;
        for (float v : gRing) m = std::min (m, v);               // mínimo en la ventana look-ahead
        mRing[(size_t) mPos] = m;
        if (++mPos >= mSize) mPos = 0;

        float avg = 0.0f;
        for (float v : mRing) avg += v;
        avg /= (float) mSize;                                    // suavizado del ataque

        released = (avg < released) ? avg : avg + (released - avg) * relCoef;   // release lento

        for (int c = 0; c < chans; ++c)
        {
            auto& d = delay[(size_t) c];
            const float delayed = d[(size_t) delayPos];
            d[(size_t) delayPos] = x[c];
            ptr[c][i] = delayed * released;
        }
        if (++delayPos >= lookahead) delayPos = 0;
    }
}
}

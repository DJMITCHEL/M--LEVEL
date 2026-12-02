#include "LevelDetector.h"
#include <algorithm>

namespace MLevel
{
void LevelDetector::prepare (double sr) noexcept
{
    sampleRate = sr > 0.0 ? sr : 44100.0;
    reset();
}

void LevelDetector::reset() noexcept
{
    msRms = msVu = 0.0f;
    peakLin.store (0.0f);
    rmsDb.store (floorDb);
    vuDb.store (floorDb);
}

LevelDetector::BlockStats LevelDetector::process (const juce::AudioBuffer<float>& buffer) noexcept
{
    BlockStats s;
    const int n = buffer.getNumSamples();
    const int chans = buffer.getNumChannels();
    if (n <= 0 || chans <= 0)
        return s;

    double sum = 0.0;
    float pk = 0.0f;
    for (int c = 0; c < chans; ++c)
    {
        const float* d = buffer.getReadPointer (c);
        for (int i = 0; i < n; ++i)
        {
            const float v = d[i];
            sum += (double) v * (double) v;
            pk = std::max (pk, std::abs (v));
        }
    }
    s.meanSquare = (float) (sum / ((double) n * (double) chans));
    s.peak = pk;

    float cur = peakLin.load (std::memory_order_relaxed);
    while (cur < pk && ! peakLin.compare_exchange_weak (cur, pk, std::memory_order_relaxed)) {}

    const float fs = (float) sampleRate;
    const float cR = std::exp (-(float) n / (0.1f * fs));
    const float cV = std::exp (-(float) n / (0.3f * fs));
    msRms = cR * msRms + (1.0f - cR) * s.meanSquare;
    msVu  = cV * msVu  + (1.0f - cV) * s.meanSquare;
    rmsDb.store (powerToDb (msRms), std::memory_order_relaxed);
    vuDb.store  (powerToDb (msVu),  std::memory_order_relaxed);
    return s;
}
}

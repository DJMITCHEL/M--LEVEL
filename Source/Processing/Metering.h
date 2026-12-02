#pragma once
#include "LevelDetector.h"

namespace MLevel
{
// mode: 0 = Peak, 1 = RMS, 2 = VU (en dBFS; el offset de calibración lo aplica la GUI)
class Metering
{
public:
    void prepare (double sampleRate) noexcept { in.prepare (sampleRate); out.prepare (sampleRate); }
    void reset() noexcept { in.reset(); out.reset(); }

    LevelDetector::BlockStats processInput (const juce::AudioBuffer<float>& b) noexcept { return in.process (b); }
    void processOutput (const juce::AudioBuffer<float>& b) noexcept { out.process (b); }

    float getInputDb (int mode) noexcept  { return read (in, mode); }
    float getOutputDb (int mode) noexcept { return read (out, mode); }

private:
    static float read (LevelDetector& d, int mode) noexcept;
    LevelDetector in, out;
};
}

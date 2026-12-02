#pragma once

#include <JuceHeader.h>

class GainEngine {
public:
    GainEngine();
    void process(juce::AudioBuffer<float>& buffer, float gainDb);
    void setGain(float gainDb);
    float getGainDb() const;
private:
    float currentGainDb;
    juce::AudioBuffer<float> tempBuffer;
};
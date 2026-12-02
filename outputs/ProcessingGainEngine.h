#pragma once

#include <JuceHeader.h>

class ProcessingGainEngine {
public:
    ProcessingGainEngine();
    void process(juce::AudioBuffer<float>& buffer, float gainDb);
    void setGain(float gainDb);
    float getGainDb() const;
    void setSmoothingTime(float timeInMs);  // Smooth time in milliseconds
private:
    float currentGainDb;
    float targetGainDb;
    float smoothingFactor;
    juce::AudioBuffer<float> tempBuffer;
};
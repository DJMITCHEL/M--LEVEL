#pragma once

#include <JuceHeader.h>

class ProcessingLevelDetector {
public:
    ProcessingLevelDetector();
    void process(juce::AudioBuffer<float>& buffer, float thresholdDb, bool ignoreSilence);
    float getRMS() const;
    float getPeak() const;
    void setThreshold(float thresholdDb);
    void setIgnoreSilence(bool ignore);
private:
    float thresholdDb;
    bool ignoreSilence;
    float rmsValue;
    float peakValue;
};
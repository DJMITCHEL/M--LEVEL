#pragma once

#include <JuceHeader.h>
#include "LevelDetector.h"
#include "GainEngine.h"

class AutoGain {
public:
    AutoGain();
    void process(juce::AudioBuffer<float>& buffer);
    void setTarget(float targetDb);
    void setThreshold(float thresholdDb);
    void setCeiling(float ceilingDb);
    void setRideMode(bool enabled);
    void setBypass(bool enabled);
    float getCurrentGainDb() const;
private:
    float targetDb;
    float thresholdDb;
    float ceilingDb;
    bool rideMode;
    bool bypass;
    float currentGainDb;
    LevelDetector levelDetector;
    GainEngine gainEngine;
};
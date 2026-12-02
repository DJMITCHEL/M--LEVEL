#include "AutoGainProcessor.h"
#include <cmath>

AutoGainProcessor::AutoGainProcessor()
    : targetDb(-18.0f)
    , thresholdDb(-40.0f)
    , ceilingDb(-3.0f)
    , rideMode(false)
    , bypass(false)
    , currentGainDb(0.0f)
{
}

void AutoGainProcessor::process(juce::AudioBuffer<float>& buffer, bool autoModeEnabled) {
    if (bypass) {
        return;
    }

    // Process audio with level detection
    levelDetector.process(buffer, thresholdDb, true);

    // Calculate gain if in AUTO mode or RIDE mode
    if (rideMode || autoModeEnabled) {
        float measuredRMS = levelDetector.getRMS();
        if (measuredRMS > -100.0f) {
            float gainNeeded = targetDb - measuredRMS;
            // Apply ceiling
            gainNeeded = juce::jlimit(-24.0f, 24.0f, gainNeeded);
            currentGainDb = gainNeeded;
        }
    }

    // Apply gain to audio
    gainEngine.process(buffer, currentGainDb);
}

void AutoGainProcessor::setTarget(float targetDbParam) {
    targetDb = targetDbParam;
}

void AutoGainProcessor::setThreshold(float thresholdDbParam) {
    thresholdDb = thresholdDbParam;
}

void AutoGainProcessor::setCeiling(float ceilingDbParam) {
    ceilingDb = ceilingDbParam;
}

void AutoGainProcessor::setRideMode(bool enabled) {
    rideMode = enabled;
}

void AutoGainProcessor::setBypass(bool enabled) {
    bypass = enabled;
}

float AutoGainProcessor::getCurrentGainDb() const {
    return currentGainDb;
}
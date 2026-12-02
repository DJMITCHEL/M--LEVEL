#include "AutoGain.h"
#include <cmath>

AutoGain::AutoGain()
    : targetDb(-18.0f)
    , thresholdDb(-40.0f)
    , ceilingDb(-3.0f)
    , rideMode(false)
    , bypass(false)
    , currentGainDb(0.0f)
{
}

void AutoGain::process(juce::AudioBuffer<float>& buffer) {
    if (bypass) {
        return;
    }

    // Detect audio level
    levelDetector.process(buffer, thresholdDb, true);

    // Calculate required gain to reach target
    float measuredRMS = levelDetector.getRMS();
    if (measuredRMS > -100.0f) {
        float gainNeeded = targetDb - measuredRMS;
        // Apply limits
        gainNeeded = juce::jlimit(-24.0f, 24.0f, gainNeeded);
        currentGainDb = gainNeeded;
    }

    // Apply gain
    gainEngine.process(buffer, currentGainDb);
}

void AutoGain::setTarget(float targetDbParam) {
    targetDb = targetDbParam;
}

void AutoGain::setThreshold(float thresholdDbParam) {
    thresholdDb = thresholdDbParam;
}

void AutoGain::setCeiling(float ceilingDbParam) {
    ceilingDb = ceilingDbParam;
}

void AutoGain::setRideMode(bool enabled) {
    rideMode = enabled;
}

void AutoGain::setBypass(bool enabled) {
    bypass = enabled;
}

float AutoGain::getCurrentGainDb() const {
    return currentGainDb;
}
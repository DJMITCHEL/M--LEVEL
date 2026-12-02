#include "GainEngine.h"
#include <cmath>

GainEngine::GainEngine()
    : currentGainDb(0.0f)
{
}

void GainEngine::process(juce::AudioBuffer<float>& buffer, float gainDb) {
    if (!std::isfinite(gainDb)) {
        gainDb = 0.0f;
    }

    float gainLinear = juce::Decibels::decibelsToGain(gainDb);
    buffer.applyGain(gainLinear);
    currentGainDb = gainDb;
}

void GainEngine::setGain(float gainDb) {
    currentGainDb = gainDb;
}

float GainEngine::getGainDb() const {
    return currentGainDb;
}
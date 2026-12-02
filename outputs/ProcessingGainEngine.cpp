#include "ProcessingGainEngine.h"
#include <cmath>

ProcessingGainEngine::ProcessingGainEngine()
    : currentGainDb(0.0f)
    , targetGainDb(0.0f)
    , smoothingFactor(0.0f)
{
}

void ProcessingGainEngine::process(juce::AudioBuffer<float>& buffer, float gainDb) {
    if (!std::isfinite(gainDb)) {
        gainDb = 0.0f;
    }

    // Smooth the gain change to prevent clicks
    const float smoothTime = smoothingFactor;  // ms
    const float sampleRate = 44100.0f;  // Default sample rate (will be updated in real implementation)
    const float dt = 1.0f / sampleRate;

    // Exponential smoothing
    const float alpha = 1.0f / (smoothTime * 1000.0f * sampleRate);  // Convert ms to seconds
    targetGainDb = gainDb;
    currentGainDb = currentGainDb + (targetGainDb - currentGainDb) * alpha;

    float gainLinear = juce::Decibels::decibelsToGain(currentGainDb);
    buffer.applyGain(gainLinear);
    currentGainDb = currentGainDb;  // Update actual value
}

void ProcessingGainEngine::setGain(float gainDb) {
    targetGainDb = gainDb;
}

float ProcessingGainEngine::getGainDb() const {
    return currentGainDb;
}

void ProcessingGainEngine::setSmoothingTime(float timeInMs) {
    smoothingFactor = timeInMs;
}
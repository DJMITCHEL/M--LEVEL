#include "LevelDetector.h"
#include <cmath>

LevelDetector::LevelDetector()
    : thresholdDb(-40.0f)
    , ignoreSilence(true)
    , rmsValue(-100.0f)
    , peakValue(-100.0f)
{
}

void LevelDetector::process(juce::AudioBuffer<float>& buffer, float thresholdDbParam, bool ignoreSilenceParam) {
    thresholdDb = thresholdDbParam;
    ignoreSilence = ignoreSilenceParam;

    float rmsSum = 0.0f;
    float peak = 0.0f;
    int totalSamples = 0;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    for (int channel = 0; channel < numChannels; ++channel) {
        const float* channelData = buffer.getReadPointer(channel);

        for (int i = 0; i < numSamples; ++i) {
            float sample = channelData[i];

            // Guard against NaN and Inf
            if (!std::isfinite(sample)) {
                sample = 0.0f;
            }

            if (ignoreSilence && std::fabs(sample) < juce::Decibels::decibelsToGain(thresholdDb)) {
                continue;
            }

            rmsSum += sample * sample;
            peak = juce::jmax(peak, std::fabs(sample));
            totalSamples++;
        }
    }

    if (totalSamples > 0) {
        float rmsLinear = juce::sqrt(rmsSum / static_cast<float>(totalSamples));
        rmsValue = juce::Decibels::gainToDecibels(rmsLinear);
    } else {
        rmsValue = -100.0f;
    }

    peakValue = juce::Decibels::gainToDecibels(peak);
}

float LevelDetector::getRMS() const {
    return rmsValue;
}

float LevelDetector::getPeak() const {
    return peakValue;
}

void LevelDetector::setThreshold(float thresholdDbParam) {
    thresholdDb = thresholdDbParam;
}

void LevelDetector::setIgnoreSilence(bool ignore) {
    ignoreSilence = ignore;
}
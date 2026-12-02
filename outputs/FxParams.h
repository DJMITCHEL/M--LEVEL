#pragma once

#include <JuceHeader.h>

class FxParams {
public:
    static constexpr const char* parameterID_Target = "target";
    static constexpr const char* parameterID_Gain = "gain";
    static constexpr const char* parameterID_Threshold = "threshold";
    static constexpr const char* parameterID_Ceiling = "ceiling";
    static constexpr const char* parameterID_MeterMode = "metermode";
    static constexpr const char* parameterID_AutoMode = "automode";
    static constexpr const char* parameterID_RideMode = "ridemode";
    static constexpr const char* parameterID_Bypass = "bypass";

    static constexpr float TargetRangeMin = -30.0f;
    static constexpr float TargetRangeMax = -6.0f;
    static constexpr float GainRangeMin = -24.0f;
    static constexpr float GainRangeMax = 24.0f;
    static constexpr float ThresholdRangeMin = -60.0f;
    static constexpr float ThresholdRangeMax = -10.0f;
    static constexpr float CeilingRangeMin = -6.0f;
    static constexpr float CeilingRangeMax = -1.0f;

    juce::AudioParameterFloat* target;
    juce::AudioParameterFloat* gain;
    juce::AudioParameterFloat* threshold;
    juce::AudioParameterFloat* ceiling;
    juce::AudioParameterInt* meterMode;
    juce::AudioParameterInt* autoMode;
    juce::AudioParameterInt* rideMode;
    juce::AudioParameterInt* bypass;

    FxParams(juce::AudioProcessorValueTreeState& parameters);
};
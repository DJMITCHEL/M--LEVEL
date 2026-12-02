#include "FxParams.h"

FxParams::FxParams(juce::AudioProcessorValueTreeState& parameters) {
    target = parameters.getParameter(parameterID_Target)->cast<juce::AudioParameterFloat>();
    gain = parameters.getParameter(parameterID_Gain)->cast<juce::AudioParameterFloat>();
    threshold = parameters.getParameter(parameterID_Threshold)->cast<juce::AudioParameterFloat>();
    ceiling = parameters.getParameter(parameterID_Ceiling)->cast<juce::AudioParameterFloat>();
    meterMode = parameters.getParameter(parameterID_MeterMode)->cast<juce::AudioParameterInt>();
    autoMode = parameters.getParameter(parameterID_AutoMode)->cast<juce::AudioParameterInt>();
    rideMode = parameters.getParameter(parameterID_RideMode)->cast<juce::AudioParameterInt>();
    bypass = parameters.getParameter(parameterID_Bypass)->cast<juce::AudioParameterInt>();
}
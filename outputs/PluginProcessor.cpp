#include "PluginProcessor.h"
#include "FxParams.h"

MLevelPluginAudioProcessor::MLevelPluginAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
    parametersTree(*this, nullptr, juce::Identifier("MLevelPluginParameters"), {}),
    parameters(parametersTree),
    autoGainProcessor()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        FxParams::parameterID_Target,
        "Target",
        juce::NormalisableRange<float>(FxParams::TargetRangeMin, FxParams::TargetRangeMax),
        -18.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        FxParams::parameterID_Gain,
        "Gain",
        juce::NormalisableRange<float>(FxParams::GainRangeMin, FxParams::GainRangeMax),
        0.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        FxParams::parameterID_Threshold,
        "Threshold",
        juce::NormalisableRange<float>(FxParams::ThresholdRangeMin, FxParams::ThresholdRangeMax),
        -40.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        FxParams::parameterID_Ceiling,
        "Ceiling",
        juce::NormalisableRange<float>(FxParams::CeilingRangeMin, FxParams::CeilingRangeMax),
        -3.0f));

    layout.add(std::make_unique<juce::AudioParameterInt>(
        FxParams::parameterID_MeterMode,
        "Meter Mode",
        0,
        4,
        0));

    layout.add(std::make_unique<juce::AudioParameterInt>(
        FxParams::parameterID_AutoMode,
        "Auto Mode",
        0,
        1,
        0));

    layout.add(std::make_unique<juce::AudioParameterInt>(
        FxParams::parameterID_RideMode,
        "Ride Mode",
        0,
        1,
        0));

    layout.add(std::make_unique<juce::AudioParameterInt>(
        FxParams::parameterID_Bypass,
        "Bypass",
        0,
        1,
        0));

    parametersTree.state = juce::ValueTree(juce::Identifier("MLevelPluginParameters"));
    parametersTree.createAndAddParameter(std::move(layout));
}

const juce::String MLevelPluginAudioProcessor::getName() const {
    return "M-LEVEL";
}

bool MLevelPluginAudioProcessor::hasEditor() const {
    return true;
}

void MLevelPluginAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    juce::ignoreUnused(sampleRate);
    juce::ignoreUnused(samplesPerBlock);
}

void MLevelPluginAudioProcessor::releaseResources() {
}

void MLevelPluginAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ignoreUnused(midiMessages);
    autoGainProcessor.process(buffer, isAutoModeEnabled());
}

juce::AudioProcessorEditor* MLevelPluginAudioProcessor::createEditor() {
    return new MLevelPluginAudioProcessorEditor(*this);
}

void MLevelPluginAudioProcessor::setTargetGain(float targetDb) {
    *parameters.target = targetDb;
}

void MLevelPluginAudioProcessor::setThreshold(float thresholdDb) {
    *parameters.threshold = thresholdDb;
}

void MLevelPluginAudioProcessor::setCeiling(float ceilingDb) {
    *parameters.ceiling = ceilingDb;
}

void MLevelPluginAudioProcessor::setMeterMode(int mode) {
    *parameters.meterMode = mode;
}

void MLevelPluginAudioProcessor::setAutoMode(bool enabled) {
    *parameters.autoMode = enabled ? 1 : 0;
}

void MLevelPluginAudioProcessor::setRideMode(bool enabled) {
    *parameters.rideMode = enabled ? 1 : 0;
}

void MLevelPluginAudioProcessor::setBypass(bool enabled) {
    *parameters.bypass = enabled ? 1 : 0;
}

float MLevelPluginAudioProcessor::getTargetGain() const {
    return *parameters.target;
}

float MLevelPluginAudioProcessor::getThreshold() const {
    return *parameters.threshold;
}

float MLevelPluginAudioProcessor::getCeiling() const {
    return *parameters.ceiling;
}

int MLevelPluginAudioProcessor::getMeterMode() const {
    return *parameters.meterMode;
}

bool MLevelPluginAudioProcessor::isAutoModeEnabled() const {
    return *parameters.autoMode == 1;
}

bool MLevelPluginAudioProcessor::isRideModeEnabled() const {
    return *parameters.rideMode == 1;
}

bool MLevelPluginAudioProcessor::isBypassEnabled() const {
    return *parameters.bypass == 1;
}

void MLevelPluginAudioProcessor::processAudio(juce::AudioBuffer<float>& buffer) {
    autoGainProcessor.process(buffer, isAutoModeEnabled());
}
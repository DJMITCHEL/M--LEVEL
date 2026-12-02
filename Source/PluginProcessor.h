#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Parameters/FxParams.h"
#include "Processing/GainEngine.h"
#include "Processing/AutoGain.h"
#include "Processing/Metering.h"

class MLevelAudioProcessor : public juce::AudioProcessor,
                             private juce::AsyncUpdater
{
public:
    MLevelAudioProcessor();
    ~MLevelAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "M-LEVEL"; }
    bool acceptsMidi() const override  { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    MLevel::Metering& getMetering() noexcept { return metering; }
    MLevel::AutoGain& getAutoGain() noexcept { return autoGain; }
    float getEffectiveGainDb() const noexcept { return effectiveGainDb.load(); }

private:
    void handleAsyncUpdate() override;
    void postGainToParameter (float db) noexcept;

    MLevel::GainEngine engine;
    MLevel::AutoGain autoGain;
    MLevel::Metering metering;

    std::atomic<float>* pTarget = nullptr;
    std::atomic<float>* pGain = nullptr;
    std::atomic<float>* pResponse = nullptr;
    std::atomic<float>* pThreshold = nullptr;
    std::atomic<float>* pCeiling = nullptr;
    std::atomic<float>* pCeilingOn = nullptr;
    std::atomic<float>* pRide = nullptr;
    std::atomic<float>* pBypass = nullptr;
    std::atomic<float>* pIn = nullptr;

    std::atomic<float> effectiveGainDb { 0.0f };
    std::atomic<float> pendingGain { 0.0f };
    std::atomic<bool> pendingFlag { false };

    double currentSampleRate = 44100.0;
    bool wasRide = false;
    int handoverSamples = 0;
    float lastRideGain = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MLevelAudioProcessor)
};

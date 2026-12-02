#pragma once

#include <JuceHeader.h>
#include "FxParams.h"

class MLevelPluginAudioProcessor : public juce::AudioProcessor {
public:
    // Constructor
    MLevelPluginAudioProcessor();

    // Audio processor overrides
    const juce::String getName() const override;
    bool hasEditor() const override;
    bool isBusesDirty() const override { return true; }
    bool isStreamingAudio() const override { return false; }
    bool areInputsSilent() const override { return false; }
    bool areOutputsSilent() const override { return false; }
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool needsCallbackToBypass() const override { return true; }
    bool shouldUseZeroLatencyAudioProcessing() override { return false; }

    // State handling
    void setTargetGain(float targetDb);
    void setThreshold(float thresholdDb);
    void setCeiling(float ceilingDb);
    void setMeterMode(int mode);
    void setAutoMode(bool enabled);
    void setRideMode(bool enabled);
    void setBypass(bool enabled);

    // Getters
    float getTargetGain() const;
    float getThreshold() const;
    float getCeiling() const;
    int getMeterMode() const;
    bool isAutoModeEnabled() const;
    bool isRideModeEnabled() const;
    bool isBypassEnabled() const;

    // DSP processing
    void processAudio(juce::AudioBuffer<float>& buffer);

private:
    // DSP components
    class GainEngine {
    public:
        GainEngine();
        void process(juce::AudioBuffer<float>& buffer, float gainDb);
        void setGain(float gainDb);
        float getGainDb() const;
    private:
        float currentGainDb;
        juce::AudioBuffer<float> tempBuffer;
    };

    class LevelDetector {
    public:
        LevelDetector();
        void process(juce::AudioBuffer<float>& buffer, float thresholdDb, bool ignoreSilence);
        float getRMS() const;
        float getPeak() const;
        void setThreshold(float thresholdDb);
        void setIgnoreSilence(bool ignore);
    private:
        float thresholdDb;
        bool ignoreSilence;
        float rmsValue;
        float peakValue;
    };

    class AutoGainProcessor {
    public:
        AutoGainProcessor();
        void process(juce::AudioBuffer<float>& buffer, bool autoModeEnabled);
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
        // LevelDetector levelDetector;
        ProcessingLevelDetector levelDetector;
        ProcessingGainEngine gainEngine;
    };

    // Audio processor state
    FxParams parameters;
    AutoGainProcessor autoGainProcessor;
    juce::AudioProcessorValueTreeState& parametersTree;

    // JUCE declarations
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MLevelPluginAudioProcessor)
};
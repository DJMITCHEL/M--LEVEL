#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ProcessingLevelDetector.h"
#include "ProcessingGainEngine.h"
#include "GainKnob.h"
#include "TargetKnob.h"
#include "LevelMeter.h"

// Main editor class
class MLevelPluginAudioProcessorEditor : public juce::AudioProcessorEditor,
                                          public juce::Timer {
public:
    MLevelPluginAudioProcessorEditor(MLevelPluginAudioProcessor& processor);
    ~MLevelPluginAudioProcessorEditor() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    MLevelPluginAudioProcessor& audioProcessor;

    // Custom LookAndFeel
    class CustomLookAndFeel : public juce::LookAndFeel_V4 {
    public:
        CustomLookAndFeel();
        void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                              float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                              juce::Slider& slider) override;
        juce::Font getLabelFont(juce::Label& label) override;
        juce::Font getPopupMenuFont() override;
    };

    // UI Components
    juce::Label titleLabel;
    juce::Slider gainKnob;
    juce::Slider targetKnob;
    ProcessingLevelDetector levelMeter;
    juce::ToggleButton autoButton;
    juce::ToggleButton inButton;
    juce::TextButton resetButton;
    juce::ToggleButton bypassButton;

    CustomLookAndFeel customLookAndFeel;

    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> targetAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MLevelPluginAudioProcessorEditor)
};
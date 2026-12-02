#pragma once
#include "PluginProcessor.h"
#include "UI/CustomLookAndFeel.h"
#include "UI/GainKnob.h"
#include "UI/LevelMeter.h"

class MLevelAudioProcessorEditor : public juce::AudioProcessorEditor,
                                   private juce::Timer
{
public:
    explicit MLevelAudioProcessorEditor (MLevelAudioProcessor&);
    ~MLevelAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BA = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using CA = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    void timerCallback() override;
    static void setupText (juce::Slider&, const juce::String& suffix, int decimals, bool showPlus);

    MLevelAudioProcessor& proc;
    CustomLookAndFeel laf;

    GainKnob gainKnob;
    ParamKnob targetKnob, responseKnob, thresholdKnob, ceilingKnob, vuCalKnob;
    juce::TextButton autoBtn { "AUTO" }, inBtn { "IN" }, bypassBtn { "BYPASS" },
                     rideBtn { "RIDE" }, resetBtn { "RESET" }, limitBtn { "LIMIT" };
    juce::ComboBox meterModeBox;
    LevelMeter meter;

    juce::Rectangle<int> knobPanel, meterPanel, bottomPanel, headerArea;
    juce::Rectangle<int> labelRects[5];

    std::atomic<float>* modeP = nullptr;
    std::atomic<float>* vuCalP = nullptr;
    std::atomic<float>* targetP = nullptr;
    int lastAutoState = -1;

    // Los attachments van al final: se destruyen antes que los componentes.
    std::unique_ptr<SA> gainAtt, targetAtt, responseAtt, thresholdAtt, ceilingAtt, vuCalAtt;
    std::unique_ptr<BA> inAtt, bypassAtt, rideAtt, limitAtt;
    std::unique_ptr<CA> modeAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MLevelAudioProcessorEditor)
};

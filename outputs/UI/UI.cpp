#include "UI.h"
#include "GainKnob.h"
#include "TargetKnob.h"
#include "ProcessingLevelDetector.h"
#include "ProcessingGainEngine.h"
#include "FxParams.h"

// CustomLookAndFeel
MLevelPluginAudioProcessorEditor::CustomLookAndFeel::CustomLookAndFeel() {
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff00ff00));
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff444444));
    setColour(juce::Slider::thumbColourId, juce::Colour(0xffaaaaaa));
    setColour(juce::Label::textColourId, juce::Colours::white);
    setColour(juce::TextButton::buttonColourId, juce::Colour(0xff222222));
    setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff00ff00));
    setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    setColour(juce::TextButton::textColourOffId, juce::Colours::white);
}

void MLevelPluginAudioProcessorEditor::CustomLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
    juce::Slider& slider) {
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(4);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    auto center = bounds.getCentre();

    // Draw outer metallic ring
    juce::Path outerArc;
    outerArc.addCentredArc(center.x, center.y, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xff333333));
    g.drawPath(outerArc, juce::Path::stroke(4.0f));

    // Draw value arc (fill)
    juce::Path valueArc;
    valueArc.addCentredArc(center.x, center.y, radius, radius, 0.0f, rotaryStartAngle, toAngle, true);
    g.setColour(juce::Colour(0xff00ff00));
    g.drawPath(valueArc, juce::Path::stroke(4.0f));

    // Draw thumb (position indicator)
    auto thumbPoint = juce::Point<float>(std::cos(toAngle), std::sin(toAngle)) * (radius - 6.0f) + center;
    g.setColour(juce::Colour(0xffaaaaaa));
    g.fillEllipse(thumbPoint.getX() - 4.0f, thumbPoint.getY() - 4.0f, 8.0f, 8.0f);

    // Draw center circle
    g.setColour(juce::Colour(0xff444444));
    g.fillEllipse(center.x - 6.0f, center.y - 6.0f, 12.0f, 12.0f);
}

juce::Font MLevelPluginAudioProcessorEditor::CustomLookAndFeel::getLabelFont(juce::Label& label) {
    return juce::Font(12.0f, juce::Font::bold);
}

// LevelMeter
ProcessingLevelDetector::ProcessingLevelDetector()
    : thresholdDb(-40.0f)
    , ignoreSilence(true)
    , rmsValue(-100.0f)
    , peakValue(-100.0f)
{
}

void ProcessingLevelDetector::process(juce::AudioBuffer<float>& buffer, float thresholdDbParam, bool ignoreSilenceParam) {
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

void ProcessingLevelDetector::setThreshold(float thresholdDbParam) {
    thresholdDb = thresholdDbParam;
}

void ProcessingLevelDetector::setIgnoreSilence(bool ignore) {
    ignoreSilence = ignore;
}

void ProcessingLevelDetector::setMeterMode(int mode) {
    meterMode = mode;
}

void ProcessingLevelDetector::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat();
    auto width = bounds.getWidth();
    auto height = bounds.getHeight();

    // Draw background
    g.setColour(juce::Colour(0xff111111));
    g.fillRoundedRectangle(bounds, 4.0f);

    // Draw scale markings (0, -3, -6, -9, -12, -15, -18, -21, -24, -30, -36, -48, -INF)
    g.setColour(juce::Colour(0xff333333));
    g.setFont(juce::Font(9.0f));
    for (int i = 0; i <= 13; ++i) {
        float dbValue = 0.0f;
        switch (i) {
            case 0:  dbValue = 0.0f; break;
            case 1:  dbValue = -3.0f; break;
            case 2:  dbValue = -6.0f; break;
            case 3:  dbValue = -9.0f; break;
            case 4:  dbValue = -12.0f; break;
            case 5:  dbValue = -15.0f; break;
            case 6:  dbValue = -18.0f; break;
            case 7:  dbValue = -21.0f; break;
            case 8:  dbValue = -24.0f; break;
            case 9:  dbValue = -30.0f; break;
            case 9:  dbValue = -36.0f; break;
            case 11: dbValue = -48.0f; break;
            case 12: dbValue = -100.0f; break; // -INF
        }
        float y = height - (static_cast<float>(i) / 12.0f) * height;
        g.drawText(juce::String(dbValue == -100.0f ? "-INF" : juce::String(dbValue, 0)),
            juce::Rectangle<int>(static_cast<int>(bounds.getX() - 20), static_cast<int>(y - 8), 20, 16),
            juce::Justification::centredRight, true);
    }

    // Draw output level bar (left side)
    float outputHeight = juce::jmap(juce::jlimit(-60.0f, 0.0f, outputLevelDb), -60.0f, 0.0f, 0.0f, height);
    juce::Rectangle<float> outputBar(0.0f, height - outputHeight, width * 0.5f, outputHeight);

    // Determine color based on level
    if (levelMeterOutputDb > -6.0f) {
        g.setColour(juce::Colour(0xffff0000)); // red - excess
    } else if (levelMeterOutputDb > -12.0f) {
        g.setColour(juce::Colour(0xffffff00)); // yellow - caution
    } else {
        g.setColour(juce::Colour(0xff00ff00)); // green - target zone
    }
    g.fillRoundedRectangle(outputBar, 2.0f);

    // Draw input level bar (right side)
    float inputHeight = juce::jmap(juce::jlimit(-60.0f, 0.0f, levelMeterInputDb), -60.0f, 0.0f, 0.0f, height);
    juce::Rectangle<float> inputBar(width * 0.5f, height - inputHeight, width * 0.5f, inputHeight);
    g.setColour(juce::Colour(0xffaaaaaa));
    g.fillRoundedRectangle(inputBar, 2.0f);

    // Draw peak hold indicator
    float peakHeight = juce::jmap(juce::jlimit(-60.0f, 0.0f, peakHoldDb), -60.0f, 0.0f, 0.0f, height);
    g.setColour(juce::Colour(0xffffffff));
    g.drawLine(0.0f, height - peakHeight, width, height - peakHeight, 1.0f);

    // Draw target zone indicator (-18 dB)
    float targetHeight = juce::jmap(-18.0f, -60.0f, 0.0f, 0.0f, height);
    g.setColour(juce::Colour(0xff00ff00).withAlpha(0.3f));
    g.fillRoundedRectangle(juce::Rectangle<float>(0.0f, height - targetHeight, width, 4.0f), 1.0f);

    // Draw border
    g.setColour(juce::Colour(0xff333333));
    g.drawRoundedRectangle(bounds, 4.0f, 2.0f);
}

// Constructor
MLevelPluginAudioProcessorEditor::MLevelPluginAudioProcessorEditor(MLevelPluginAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor) {
    setLookAndFeel(&customLookAndFeel);
    setSize(900, 560);

    // Set up UI components
    addAndMakeVisible(titleLabel);
    addAndMakeVisible(gainKnob);
    addAndMakeVisible(targetKnob);
    addAndMakeVisible(levelMeter);
    addAndMakeVisible(autoButton);
    addAndMakeVisible(inButton);
    addAndMakeVisible(resetButton);
    addAndMakeVisible(bypassButton);

    // Configure title label
    titleLabel.setText("M-LEVEL\nAUTO GAIN STAGING\nDJ MICHEL AUDIO TOOLS", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    titleLabel.setColour(juce::Colours::white);
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setBounds(10, 10, 880, 80);

    // Configure gain knob (-24 to +24 dB)
    gainKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    gainKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    gainKnob.setRange(-24.0f, 24.0f, 0.1f);
    gainKnob.setValue(0.0f);
    gainKnob.setTextValueSuffix(" dB");
    gainKnob.setBounds(10, 100, 220, 300);
    gainKnob.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    gainKnob.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff333333));
    gainKnob.onValueChange = [this]() {
        audioProcessor.setGain(static_cast<float>(gainKnob.getValue()));
    };

    // Configure target knob (-30 to -6 dBFS)
    targetKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    targetKnob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    targetKnob.setRange(-30.0f, -6.0f, 0.1f);
    targetKnob.setValue(-18.0f);
    targetKnob.setTextValueSuffix(" dBFS");
    targetKnob.setBounds(240, 100, 220, 300);
    targetKnob.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    targetKnob.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff333333));
    targetKnob.onValueChange = [this]() {
        audioProcessor.setTargetGain(static_cast<float>(targetKnob.getValue()));
    };

    // Configure level meter
    levelMeter.setBounds(480, 100, 80, 300);

    // Configure AUTO button
    autoButton.setButtonText("AUTO");
    autoButton.setBounds(10, 420, 100, 40);
    autoButton.setClickingTogglesState(true);
    autoButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff444444));
    autoButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff00ff00));
    autoButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    autoButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    autoButton.onClick = [this]() {
        audioProcessor.setAutoMode(autoButton.getToggleState());
    };

    // Configure IN button
    inButton.setButtonText("IN");
    inButton.setBounds(120, 420, 80, 40);
    inButton.setClickingTogglesState(true);
    inButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff444444));
    inButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffff8800)); // orange
    inButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    inButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    inButton.onClick = [this]() {
        audioProcessor.setInputEnabled(inButton.getToggleState());
    };

    // Configure RESET button
    resetButton.setButtonText("RESET");
    resetButton.setBounds(210, 420, 80, 40);
    resetButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff444444));
    resetButton.setColour(juce::TextButton::textColourId, juce::Colours::white);
    resetButton.onClick = [this]() {
        gainKnob.setValue(0.0f);
        audioProcessor.resetGain();
    };

    // Configure BYPASS button
    bypassButton.setButtonText("BYPASS");
    bypassButton.setBounds(290, 420, 80, 40);
    bypassButton.setClickingTogglesState(true);
    bypassButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff444444));
    bypassButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffff8800)); // orange
    bypassButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    bypassButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    bypassButton.onClick = [this]() {
        audioProcessor.setBypass(bypassButton.getToggleState());
    };

    // Start timer for UI updates
    startTimerHz(30);
}

MLevelPluginAudioProcessorEditor::~MLevelPluginAudioProcessorEditor() {
    stopTimer();
}

void MLevelPluginAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colours::black);

    // Draw metallic top bar
    juce::Path topBar;
    topBar.addRoundedRectangle(0.0f, 0.0f, 900.0f, 50.0f, 8.0f);
    juce::ColourGradient gradient(juce::Colour(0xff222222), 0.0f, 0.0f,
        juce::Colour(0xff444444), 0.0f, 50.0f, false);
    g.setGradientFill(gradient);
    g.fillPath(topBar);

    // Draw dark panels
    g.setColour(juce::Colour(0xff1a1a1a));
    g.fillRoundedRectangle(juce::Rectangle<float>(0.0f, 50.0f, 900.0f, 360.0f), 8.0f);

    g.setColour(juce::Colour(0xff1a1a1a));
    g.fillRoundedRectangle(juce::Rectangle<float>(0.0f, 420.0f, 900.0f, 140.0f), 8.0f);

    // Draw title
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(20.0f, juce::Font::bold));
    g.drawText("M-LEVEL", juce::Rectangle<int>(10, 10, 400, 30), juce::Justification::left, true);

    g.setFont(juce::Font(14.0f));
    g.drawText("AUTO GAIN STAGING", juce::Rectangle<int>(10, 40, 400, 20), juce::Justification::left, true);

    g.setFont(juce::Font(12.0f));
    g.drawText("DJ MICHEL AUDIO TOOLS", juce::Rectangle<int>(10, 60, 400, 20), juce::Justification::left, true);
}

void MLevelPluginAudioProcessorEditor::resized() {
    auto bounds = getLocalBounds();

    titleLabel.setBounds(10, 10, 880, 80);
    gainKnob.setBounds(10, 100, 220, 300);
    targetKnob.setBounds(240, 100, 220, 300);
    levelMeter.setBounds(480, 100, 80, 300);

    autoButton.setBounds(10, 420, 100, 40);
    inButton.setBounds(120, 420, 80, 40);
    resetButton.setBounds(210, 420, 80, 40);
    bypassButton.setBounds(290, 420, 80, 40);
}

void MLevelPluginAudioProcessorEditor::timerCallback() {
    // Update level meter with current values from processor
    levelMeter.setMeterMode(audioProcessor.getMeterMode());
    repaint();
}
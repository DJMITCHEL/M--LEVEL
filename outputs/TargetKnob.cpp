#include "TargetKnob.h"

TargetKnob::TargetKnob() {
    setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    setRange(-30.0f, -6.0f, 0.1f);
    setValue(-18.0f);
    setTextValueSuffix(" dBFS");
}

void TargetKnob::setValue(float value) {
    juce::Slider::setValue(value);
}

float TargetKnob::getValue() const {
    return static_cast<float>(juce::Slider::getValue());
}
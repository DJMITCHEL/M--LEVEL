#include "GainKnob.h"

GainKnob::GainKnob() {
    setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    setRange(-24.0f, 24.0f, 0.1f);
    setValue(0.0f);
    setTextValueSuffix(" dB");
}

void GainKnob::setValue(float value) {
    juce::Slider::setValue(value);
}

float GainKnob::getValue() const {
    return static_cast<float>(juce::Slider::getValue());
}
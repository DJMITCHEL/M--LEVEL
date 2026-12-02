#include "GainKnob.h"

ParamKnob::ParamKnob()
{
    setSliderStyle (juce::Slider::RotaryVerticalDrag);
    setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    setMouseDragSensitivity (200);
    setScrollWheelEnabled (true);
    setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                         juce::MathConstants<float>::pi * 2.75f, true);
}

void ParamKnob::mouseDoubleClick (const juce::MouseEvent&)
{
    if (isEnabled())
        showTextBox();
}

GainKnob::GainKnob()
{
    getProperties().set ("big", true);
    setTextBoxStyle (juce::Slider::TextBoxBelow, false, 120, 28);
}

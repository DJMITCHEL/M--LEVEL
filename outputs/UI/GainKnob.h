#pragma once

#include <JuceHeader.h>

class GainKnob : public juce::Slider {
public:
    GainKnob();
    void setValue(float value);
    float getValue() const;
};
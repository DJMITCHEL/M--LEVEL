#pragma once

#include <JuceHeader.h>

class TargetKnob : public juce::Slider {
public:
    TargetKnob();
    void setValue(float value);
    float getValue() const;
};
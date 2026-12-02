#pragma once

#include <JuceHeader.h>

class LevelMeter : public juce::Component {
public:
    LevelMeter();
    void setInputLevel(float levelDb);
    void setOutputLevel(float levelDb);
    void setMeterMode(int mode);
    void paint(juce::Graphics& g) override;
private:
    float inputLevelDb;
    float outputLevelDb;
    int meterMode;
    float peakHoldDb;
    float peakHoldDecay;
};
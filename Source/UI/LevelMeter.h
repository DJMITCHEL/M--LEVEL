#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Medidor vertical de LEDs: entrada (azul) y salida (verde/amarillo/rojo), zona TARGET,
// peak hold y escala 0..-48/-INF. Solo dibuja: recibe niveles ya medidos por el motor.
class LevelMeter : public juce::Component
{
public:
    void setTargetDb (float db) noexcept { targetDb = db; }
    void setUnit (const juce::String& modeLabel, float offsetDb);
    void update (float inDb, float outDb, float dtSeconds);
    void paint (juce::Graphics&) override;

private:
    struct Ch { float level = -100.0f, peak = -100.0f, hold = 0.0f; };
    static void step (Ch&, float v, float dt) noexcept;
    static float dbToPos (float db) noexcept;
    void drawBar (juce::Graphics&, juce::Rectangle<float>, const Ch&, bool isInput) const;
    juce::String readout (float db) const;

    Ch in, out;
    float targetDb = -18.0f, offset = 0.0f;
    juce::String modeLabel { "RMS dBFS" };
};

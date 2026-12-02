#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Perilla rotatoria con arrastre vertical; doble clic abre la caja de texto para escribir un valor.
class ParamKnob : public juce::Slider
{
public:
    ParamKnob();
    void mouseDoubleClick (const juce::MouseEvent&) override;
};

// Perilla grande de aluminio (-24..+24 dB). El dibujo lo hace CustomLookAndFeel ("big").
class GainKnob : public ParamKnob
{
public:
    GainKnob();
};

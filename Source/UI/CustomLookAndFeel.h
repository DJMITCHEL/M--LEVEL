#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace Theme
{
    inline const juce::Colour bg     { 0xff050505 };
    inline const juce::Colour panel  { 0xff141414 };
    inline const juce::Colour edge   { 0xff2c2c2c };
    inline const juce::Colour text   { 0xffd8d8d8 };
    inline const juce::Colour dim    { 0xff7a7a7a };
    inline const juce::Colour orange { 0xffff8a1f };
    inline const juce::Colour green  { 0xff2fd35a };
    inline const juce::Colour yellow { 0xffe6c229 };
    inline const juce::Colour red    { 0xffe23b2e };
    inline const juce::Colour blue   { 0xff3b8bff };

    inline juce::Font font (float h, bool bold = false)
    {
        return juce::Font (juce::FontOptions (h, bold ? juce::Font::bold : juce::Font::plain));
    }
}

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float startAngle, float endAngle, juce::Slider&) override;

    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&,
                               bool highlighted, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool highlighted, bool down) override;
    juce::Font getTextButtonFont (juce::TextButton&, int buttonHeight) override;
    juce::Font getLabelFont (juce::Label&) override { return Theme::font (13.0f); }

private:
    void drawBigKnob (juce::Graphics&, juce::Rectangle<float>, float pos, float start, float end, bool enabled);
    void drawSmallKnob (juce::Graphics&, juce::Rectangle<float>, float pos, float start, float end);
};

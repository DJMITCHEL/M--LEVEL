#include "CustomLookAndFeel.h"
#include <cmath>

CustomLookAndFeel::CustomLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, Theme::text);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxHighlightColourId, Theme::orange.withAlpha (0.4f));
    setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff1a1a1a));
    setColour (juce::TextEditor::textColourId, Theme::text);
    setColour (juce::TextEditor::highlightColourId, Theme::orange.withAlpha (0.4f));
    setColour (juce::TextEditor::outlineColourId, Theme::edge);
    setColour (juce::TextEditor::focusedOutlineColourId, Theme::orange);
    setColour (juce::CaretComponent::caretColourId, Theme::orange);
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff222222));
    setColour (juce::ComboBox::textColourId, Theme::text);
    setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff444444));
    setColour (juce::ComboBox::arrowColourId, Theme::orange);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff1a1a1a));
    setColour (juce::PopupMenu::textColourId, Theme::text);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, Theme::orange.darker (0.4f));
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::black);
}

static juce::Point<float> polar (juce::Point<float> c, float angle, float r)
{
    return { c.x + r * std::sin (angle), c.y - r * std::cos (angle) };   // 0 = arriba, sentido horario
}

void CustomLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h,
                                          float pos, float start, float end, juce::Slider& s)
{
    const auto area = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h);
    const bool big = (bool) s.getProperties().getWithDefault ("big", false);
    if (big)
        drawBigKnob (g, area, pos, start, end, s.isEnabled());
    else
        drawSmallKnob (g, area, pos, start, end);
}

void CustomLookAndFeel::drawBigKnob (juce::Graphics& g, juce::Rectangle<float> area,
                                     float pos, float start, float end, bool enabled)
{
    const float size = juce::jmin (area.getWidth(), area.getHeight()) - 4.0f;
    const auto c = area.getCentre();
    const float outer = size * 0.5f;
    const float rKnob = outer * 0.58f;
    const float rArc  = outer * 0.68f;
    const float angle = start + pos * (end - start);
    const float zeroAngle = start + 0.5f * (end - start);

    if (! enabled) g.beginTransparencyLayer (0.55f);

    // escala -24..+24 dB
    for (int v = -24; v <= 24; v += 3)
    {
        const float a = start + (float) (v + 24) / 48.0f * (end - start);
        const bool major = (v % 12 == 0);
        const auto p1 = polar (c, a, outer * 0.74f);
        const auto p2 = polar (c, a, outer * (major ? 0.84f : 0.80f));
        g.setColour (major ? Theme::text : Theme::dim);
        g.drawLine (juce::Line<float> (p1, p2), major ? 2.0f : 1.0f);
        if (major)
        {
            const auto tp = polar (c, a, outer * 0.94f);
            g.setFont (Theme::font (juce::jmax (10.0f, outer * 0.085f), true));
            g.setColour (Theme::text);
            g.drawText ((v > 0 ? "+" : "") + juce::String (v),
                        juce::Rectangle<float> (tp.x - 20.0f, tp.y - 8.0f, 40.0f, 16.0f),
                        juce::Justification::centred);
        }
    }

    // arco de posición (desde 0 dB hasta el valor actual)
    {
        juce::Path bgArc, valArc;
        bgArc.addCentredArc (c.x, c.y, rArc, rArc, 0.0f, start, end, true);
        g.setColour (juce::Colour (0xff2a2a2a));
        g.strokePath (bgArc, juce::PathStrokeType (2.0f));

        valArc.addCentredArc (c.x, c.y, rArc, rArc, 0.0f, juce::jmin (zeroAngle, angle),
                              juce::jmax (zeroAngle, angle), true);
        g.setColour (Theme::orange);
        g.strokePath (valArc, juce::PathStrokeType (3.5f, juce::PathStrokeType::curved,
                                                    juce::PathStrokeType::rounded));
        const auto d = polar (c, angle, rArc);
        g.fillEllipse (d.x - 4.0f, d.y - 4.0f, 8.0f, 8.0f);
    }

    // aro oscuro con moleteado
    g.setColour (juce::Colour (0xff0b0b0b));
    g.fillEllipse (c.x - rKnob * 1.10f, c.y - rKnob * 1.10f, rKnob * 2.2f, rKnob * 2.2f);
    for (int i = 0; i < 90; ++i)
    {
        const float a = (float) i / 90.0f * juce::MathConstants<float>::twoPi;
        g.setColour (juce::Colour (0xff3a3a3a));
        g.drawLine (juce::Line<float> (polar (c, a, rKnob * 1.01f), polar (c, a, rKnob * 1.08f)), 1.0f);
    }

    // cuerpo de aluminio
    const juce::Rectangle<float> body (c.x - rKnob, c.y - rKnob, rKnob * 2.0f, rKnob * 2.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xfff2f2f2), c.x - rKnob * 0.6f, c.y - rKnob * 0.8f,
                                             juce::Colour (0xff4a4a4a), c.x + rKnob * 0.7f, c.y + rKnob * 0.9f, false));
    g.fillEllipse (body);

    // cepillado: circunferencias concéntricas con brillo pseudoaleatorio
    for (int i = 1; i <= 60; ++i)
    {
        const float r = rKnob * (float) i / 60.0f;
        const float n = std::sin ((float) i * 12.9898f) * 43758.5453f;
        const float f = n - std::floor (n);
        g.setColour ((i % 2 ? juce::Colours::white : juce::Colours::black).withAlpha (0.03f + 0.09f * f));
        g.drawEllipse (c.x - r, c.y - r, r * 2.0f, r * 2.0f, 0.7f);
    }
    // reflejos anisotrópicos
    for (float a0 : { 0.10f, 1.10f })
    {
        juce::Path wedge;
        wedge.addPieSegment (body, (a0) * juce::MathConstants<float>::pi,
                             (a0 + 0.35f) * juce::MathConstants<float>::pi, 0.0f);
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.fillPath (wedge);
    }

    // indicador
    g.setColour (juce::Colour (0xff0d0d0d));
    g.drawLine (juce::Line<float> (polar (c, angle, rKnob * 0.25f), polar (c, angle, rKnob * 0.90f)),
                rKnob * 0.11f);

    if (! enabled) g.endTransparencyLayer();
}

void CustomLookAndFeel::drawSmallKnob (juce::Graphics& g, juce::Rectangle<float> area,
                                       float pos, float start, float end)
{
    const float size = juce::jmin (area.getWidth(), area.getHeight()) - 4.0f;
    const auto c = area.getCentre();
    const float r = size * 0.5f;
    const float angle = start + pos * (end - start);

    juce::Path bg, val;
    bg.addCentredArc (c.x, c.y, r * 0.92f, r * 0.92f, 0.0f, start, end, true);
    g.setColour (juce::Colour (0xff2a2a2a));
    g.strokePath (bg, juce::PathStrokeType (3.0f));
    val.addCentredArc (c.x, c.y, r * 0.92f, r * 0.92f, 0.0f, start, angle, true);
    g.setColour (Theme::orange);
    g.strokePath (val, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float rb = r * 0.70f;
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff5a5a5a), c.x - rb * 0.5f, c.y - rb * 0.7f,
                                             juce::Colour (0xff1c1c1c), c.x + rb * 0.6f, c.y + rb * 0.8f, false));
    g.fillEllipse (c.x - rb, c.y - rb, rb * 2.0f, rb * 2.0f);
    g.setColour (juce::Colours::white);
    g.drawLine (juce::Line<float> (polar (c, angle, rb * 0.2f), polar (c, angle, rb * 0.92f)), 2.0f);
}

void CustomLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&,
                                              bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const int autoState = (int) b.getProperties().getWithDefault ("autoState", 0);
    const bool on = b.getToggleState();

    juce::Colour fill (0xff2b2b2b), border (0xff444444);
    bool lit = false;
    if (autoState == 1)
    {
        const bool blink = ((juce::Time::getMillisecondCounter() / 250) % 2) == 0;
        fill = blink ? Theme::orange : Theme::orange.darker (0.6f);
        border = Theme::orange.brighter (0.3f);
        lit = true;
    }
    else if (autoState == 2) { fill = Theme::green; border = Theme::green.brighter (0.4f); lit = true; }
    else if (autoState == 3) { fill = Theme::red;   border = Theme::red.brighter (0.4f);   lit = true; }
    else if (on)             { fill = Theme::orange; border = Theme::orange.brighter (0.3f); lit = true; }

    if (down)             fill = fill.darker (0.2f);
    else if (highlighted) fill = fill.brighter (0.1f);

    if (lit)
    {
        g.setColour (fill.withAlpha (0.25f));
        g.drawRoundedRectangle (r.expanded (1.5f), 5.0f, 3.0f);
    }
    g.setColour (fill);
    g.fillRoundedRectangle (r, 4.0f);
    g.setColour (border);
    g.drawRoundedRectangle (r, 4.0f, 1.0f);
}

void CustomLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    const int autoState = (int) b.getProperties().getWithDefault ("autoState", 0);
    const bool lit = b.getToggleState() || autoState > 0;
    g.setFont (getTextButtonFont (b, b.getHeight()));
    g.setColour (lit ? juce::Colour (0xff1a0d00) : Theme::text);
    g.drawFittedText (b.getButtonText(), b.getLocalBounds().reduced (4, 2), juce::Justification::centred, 1);
}

juce::Font CustomLookAndFeel::getTextButtonFont (juce::TextButton&, int buttonHeight)
{
    return Theme::font (juce::jmin (15.0f, 0.45f * (float) buttonHeight), true);
}

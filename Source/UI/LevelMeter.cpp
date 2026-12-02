#include "LevelMeter.h"
#include "CustomLookAndFeel.h"
#include <algorithm>

namespace
{
constexpr float kLabelDb[13] = { 0, -3, -6, -9, -12, -15, -18, -21, -24, -30, -36, -48, -60 };
}

void LevelMeter::setUnit (const juce::String& m, float o)
{
    modeLabel = m;
    offset = o;
}

float LevelMeter::dbToPos (float db) noexcept
{
    if (db >= 0.0f)   return 1.0f;
    if (db <= -60.0f) return 0.0f;
    for (int i = 0; i < 12; ++i)
        if (db <= kLabelDb[i] && db > kLabelDb[i + 1])
        {
            const float t = (kLabelDb[i] - db) / (kLabelDb[i] - kLabelDb[i + 1]);
            return 1.0f - ((float) i + t) / 12.0f;
        }
    return 0.0f;
}

void LevelMeter::step (Ch& c, float v, float dt) noexcept
{
    v = std::max (v, -100.0f);
    c.level = (v > c.level) ? v : std::max (v, c.level - 40.0f * dt);   // subida rápida, caída suave

    if (c.level >= c.peak) { c.peak = c.level; c.hold = 1.5f; }
    else if ((c.hold -= dt) < 0.0f)
        c.peak = std::max (c.level, c.peak - 20.0f * dt);
}

void LevelMeter::update (float inDb, float outDb, float dt)
{
    step (in, inDb, dt);
    step (out, outDb, dt);
    repaint();
}

juce::String LevelMeter::readout (float db) const
{
    return db <= -90.0f ? juce::String ("-inf") : juce::String (db - offset, 1);
}

void LevelMeter::drawBar (juce::Graphics& g, juce::Rectangle<float> bar, const Ch& ch, bool isInput) const
{
    const int n = juce::jmax (8, (int) (bar.getHeight() / 4.0f));
    const float segH = bar.getHeight() / (float) n;
    const float levelPos = dbToPos (ch.level);
    const float posRed = dbToPos (-3.0f), posHi = dbToPos (targetDb + 3.0f), posLo = dbToPos (targetDb - 3.0f);

    for (int i = 0; i < n; ++i)
    {
        const float pos = ((float) i + 0.5f) / (float) n;
        juce::Colour col;
        if (pos > posRed)                 col = Theme::red;
        else if (isInput)                 col = Theme::blue;
        else if (pos > posHi)             col = Theme::yellow;
        else if (pos >= posLo)            col = Theme::green;
        else                              col = Theme::green.darker (0.5f);

        const bool lit = pos <= levelPos + 0.5f / (float) n && ch.level > -90.0f;
        g.setColour (lit ? col : col.withAlpha (0.12f));
        g.fillRect (bar.getX(), bar.getBottom() - (float) (i + 1) * segH + 0.5f, bar.getWidth(), segH - 1.0f);
    }

    if (ch.peak > -90.0f)
    {
        const float y = bar.getBottom() - dbToPos (ch.peak) * bar.getHeight();
        g.setColour (juce::Colours::white);
        g.fillRect (bar.getX(), y - 1.0f, bar.getWidth(), 2.0f);
    }
}

void LevelMeter::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (8.0f);
    const float gap = 6.0f;
    auto topRow = r.removeFromTop (18.0f);
    auto botRow = r.removeFromBottom (40.0f);
    auto gutter = r.removeFromLeft (16.0f);
    auto scale  = r.removeFromRight (36.0f);

    const float barW = (r.getWidth() - gap) * 0.5f;
    const juce::Rectangle<float> inR (r.getX(), r.getY(), barW, r.getHeight());
    const juce::Rectangle<float> outR (r.getX() + barW + gap, r.getY(), barW, r.getHeight());
    auto posY = [&] (float db) { return r.getBottom() - dbToPos (db) * r.getHeight(); };

    // zona TARGET
    const float yTop = posY (targetDb + 3.0f), yBot = posY (targetDb - 3.0f);
    const juce::Rectangle<float> zone (r.getX() - 2.0f, yTop, r.getWidth() + 4.0f, yBot - yTop);
    g.setColour (Theme::green.withAlpha (0.14f));
    g.fillRect (zone);
    g.setColour (Theme::green.withAlpha (0.7f));
    g.drawRect (zone, 1.0f);

    {
        const float cx = gutter.getCentreX(), cy = zone.getCentreY();
        juce::Graphics::ScopedSaveState ss (g);
        g.addTransform (juce::AffineTransform::rotation (-juce::MathConstants<float>::halfPi, cx, cy));
        g.setColour (Theme::green);
        g.setFont (Theme::font (10.0f, true));
        g.drawText ("TARGET", juce::Rectangle<float> (cx - 30.0f, cy - 8.0f, 60.0f, 16.0f),
                    juce::Justification::centred);
    }

    drawBar (g, inR, in, true);
    drawBar (g, outR, out, false);

    // escala
    g.setFont (Theme::font (10.0f));
    for (int i = 0; i < 13; ++i)
    {
        const float y = posY (kLabelDb[i]);
        g.setColour (Theme::dim);
        g.drawLine (scale.getX(), y, scale.getX() + 3.0f, y, 1.0f);
        g.drawText (i == 12 ? juce::String ("-INF") : juce::String ((int) kLabelDb[i]),
                    juce::Rectangle<float> (scale.getX() + 5.0f, y - 7.0f, scale.getWidth() - 5.0f, 14.0f),
                    juce::Justification::centredLeft);
    }

    // rótulos y lecturas
    g.setFont (Theme::font (12.0f, true));
    g.setColour (Theme::blue);
    g.drawText ("IN", juce::Rectangle<float> (inR.getX(), topRow.getY(), barW, topRow.getHeight()), juce::Justification::centred);
    g.setColour (Theme::orange);
    g.drawText ("OUT", juce::Rectangle<float> (outR.getX(), topRow.getY(), barW, topRow.getHeight()), juce::Justification::centred);

    g.setFont (Theme::font (13.0f, true));
    g.setColour (Theme::text);
    g.drawText (readout (in.level),  juce::Rectangle<float> (inR.getX() - 4.0f, botRow.getY() + 4.0f, barW + 8.0f, 18.0f), juce::Justification::centred);
    g.drawText (readout (out.level), juce::Rectangle<float> (outR.getX() - 4.0f, botRow.getY() + 4.0f, barW + 8.0f, 18.0f), juce::Justification::centred);

    g.setFont (Theme::font (10.0f));
    g.setColour (Theme::dim);
    g.drawText (modeLabel, botRow.withTrimmedTop (22.0f), juce::Justification::centred);
}

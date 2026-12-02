#include "PluginEditor.h"

using namespace MLevel;

void MLevelAudioProcessorEditor::setupText (juce::Slider& s, const juce::String& suffix, int decimals, bool showPlus)
{
    s.textFromValueFunction = [=] (double v)
    {
        return juce::String (showPlus && v > 0.0 ? "+" : "") + juce::String (v, decimals) + suffix;
    };
    s.valueFromTextFunction = [] (const juce::String& t)
    {
        return t.retainCharacters ("-+.0123456789").getDoubleValue();
    };
    s.updateText();
}

MLevelAudioProcessorEditor::MLevelAudioProcessorEditor (MLevelAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&laf);
    modeP  = proc.apvts.getRawParameterValue (Params::meterMode);
    vuCalP = proc.apvts.getRawParameterValue (Params::vuCal);
    targetP = proc.apvts.getRawParameterValue (Params::target);

    for (auto* c : std::initializer_list<juce::Component*> { &gainKnob, &targetKnob, &responseKnob, &thresholdKnob,
                                                             &ceilingKnob, &vuCalKnob, &autoBtn, &inBtn, &bypassBtn,
                                                             &rideBtn, &resetBtn, &limitBtn, &meterModeBox, &meter })
        addAndMakeVisible (c);

    for (auto* b : { &inBtn, &bypassBtn, &rideBtn, &limitBtn })
        b->setClickingTogglesState (true);

    meterModeBox.addItemList ({ "PEAK", "RMS", "VU" }, 1);

    gainAtt      = std::make_unique<SA> (proc.apvts, Params::gain,      gainKnob);
    targetAtt    = std::make_unique<SA> (proc.apvts, Params::target,    targetKnob);
    responseAtt  = std::make_unique<SA> (proc.apvts, Params::response,  responseKnob);
    thresholdAtt = std::make_unique<SA> (proc.apvts, Params::threshold, thresholdKnob);
    ceilingAtt   = std::make_unique<SA> (proc.apvts, Params::ceiling,   ceilingKnob);
    vuCalAtt     = std::make_unique<SA> (proc.apvts, Params::vuCal,     vuCalKnob);
    inAtt     = std::make_unique<BA> (proc.apvts, Params::inActive,  inBtn);
    bypassAtt = std::make_unique<BA> (proc.apvts, Params::bypass,    bypassBtn);
    rideAtt   = std::make_unique<BA> (proc.apvts, Params::ride,      rideBtn);
    limitAtt  = std::make_unique<BA> (proc.apvts, Params::ceilingOn, limitBtn);
    modeAtt   = std::make_unique<CA> (proc.apvts, Params::meterMode, meterModeBox);

    setupText (gainKnob, " dB", 1, true);
    setupText (targetKnob, " dBFS", 1, false);
    setupText (responseKnob, " %", 0, false);
    setupText (thresholdKnob, " dBFS", 0, false);
    setupText (ceilingKnob, " dBFS", 1, false);
    setupText (vuCalKnob, " dBFS", 1, false);

    autoBtn.onClick = [this] { proc.getAutoGain().requestAnalysis(); };
    resetBtn.onClick = [this]
    {
        if (auto* prm = proc.apvts.getParameter (Params::gain))
        {
            prm->beginChangeGesture();
            prm->setValueNotifyingHost (prm->convertTo0to1 (0.0f));
            prm->endChangeGesture();
        }
        proc.getAutoGain().requestRideReset();
    };

    setResizable (true, true);
    setResizeLimits (630, 392, 1800, 1120);
    getConstrainer()->setFixedAspectRatio (900.0 / 560.0);
    setSize (900, 560);

    startTimerHz (30);
}

MLevelAudioProcessorEditor::~MLevelAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void MLevelAudioProcessorEditor::timerCallback()
{
    const int mode = (int) modeP->load();
    const float vuCal = vuCalP->load();

    meter.setTargetDb (targetP->load());
    if (mode == 2) meter.setUnit ("VU (0 VU = " + juce::String (vuCal, 0) + " dBFS)", vuCal);
    else           meter.setUnit (mode == 0 ? "PEAK dBFS" : "RMS dBFS", 0.0f);
    meter.update (proc.getMetering().getInputDb (mode), proc.getMetering().getOutputDb (mode), 1.0f / 30.0f);

    // estado del botón AUTO
    auto& ag = proc.getAutoGain();
    const int st = (int) ag.getState();
    if (st != lastAutoState)
    {
        lastAutoState = st;
        autoBtn.getProperties().set ("autoState", st);
        autoBtn.setButtonText (st == 2 ? "DONE" : st == 3 ? "NO SIGNAL" : "AUTO");
        autoBtn.repaint();
    }
    if (st == 1)
    {
        autoBtn.setButtonText ("ANALYZING " + juce::String ((int) (ag.getProgress() * 100.0f)) + "%");
        autoBtn.repaint();   // parpadeo
    }

    // en RIDE la perilla muestra la ganancia efectiva y no se edita a mano
    const bool ride = rideBtn.getToggleState();
    gainKnob.setEnabled (! ride);
    if (ride)
        gainKnob.setValue (proc.getEffectiveGainDb(), juce::dontSendNotification);
}

void MLevelAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float s = (float) getWidth() / 900.0f;
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff101010), 0.0f, 0.0f, Theme::bg, 0.0f, (float) getHeight(), false));
    g.fillAll();

    for (auto r : { knobPanel, meterPanel, bottomPanel })
    {
        g.setColour (Theme::panel);
        g.fillRoundedRectangle (r.toFloat(), 8.0f * s);
        g.setColour (Theme::edge);
        g.drawRoundedRectangle (r.toFloat().reduced (0.5f), 8.0f * s, 1.0f);
    }

    g.setColour (Theme::text);
    g.setFont (Theme::font (34.0f * s).withExtraKerningFactor (0.15f));
    g.drawText ("M-LEVEL", headerArea.getX(), headerArea.getY(), (int) (300 * s), (int) (40 * s), juce::Justification::centredLeft);
    g.setColour (Theme::dim);
    g.setFont (Theme::font (10.5f * s).withExtraKerningFactor (0.2f));
    g.drawText ("AUTO GAIN STAGING  |  DJ MICHEL AUDIO TOOLS", headerArea.getX(), headerArea.getY() + (int) (40 * s),
                (int) (420 * s), (int) (16 * s), juce::Justification::centredLeft);

    g.setColour (Theme::dim);
    g.setFont (Theme::font (13.0f * s, true).withExtraKerningFactor (0.15f));
    g.drawText ("GAIN", knobPanel.withTrimmedTop (knobPanel.getHeight() - (int) (26 * s)), juce::Justification::centred);

    const char* names[5] = { "TARGET", "RESPONSE", "THRESHOLD", "CEILING", "VU CAL" };
    g.setFont (Theme::font (11.0f * s, true).withExtraKerningFactor (0.12f));
    for (int i = 0; i < 5; ++i)
        g.drawText (names[i], labelRects[i], juce::Justification::centred);
}

void MLevelAudioProcessorEditor::resized()
{
    const float s = (float) getWidth() / 900.0f;
    auto sc = [s] (float v) { return juce::roundToInt (v * s); };

    auto area = getLocalBounds().reduced (sc (18));
    headerArea = area.removeFromTop (sc (64));
    area.removeFromTop (sc (8));
    bottomPanel = area.removeFromBottom (sc (124));
    area.removeFromBottom (sc (10));
    meterPanel = area.removeFromRight (sc (250));
    area.removeFromRight (sc (14));
    knobPanel = area;

    // cabecera: botones a la derecha
    auto hb = headerArea.removeFromRight (sc (120 + 56 + 80 + 64 + 64 + 4 * 8));
    hb = hb.withSizeKeepingCentre (hb.getWidth(), sc (30));
    autoBtn.setBounds (hb.removeFromLeft (sc (120))); hb.removeFromLeft (sc (8));
    inBtn.setBounds (hb.removeFromLeft (sc (56)));    hb.removeFromLeft (sc (8));
    bypassBtn.setBounds (hb.removeFromLeft (sc (80))); hb.removeFromLeft (sc (8));
    rideBtn.setBounds (hb.removeFromLeft (sc (64)));  hb.removeFromLeft (sc (8));
    resetBtn.setBounds (hb);
    headerArea = headerArea.withX (getLocalBounds().reduced (sc (18)).getX())
                           .withWidth (sc (500)).withHeight (sc (64));

    meter.setBounds (meterPanel);
    gainKnob.setBounds (knobPanel.withTrimmedBottom (sc (26)).reduced (sc (8)));

    // fila inferior: 5 perillas + columna LIMIT / medición
    auto bp = bottomPanel.reduced (sc (10), sc (6));
    auto right = bp.removeFromRight (sc (130));
    const int kw = bp.getWidth() / 5;
    ParamKnob* knobs[5] = { &targetKnob, &responseKnob, &thresholdKnob, &ceilingKnob, &vuCalKnob };
    for (int i = 0; i < 5; ++i)
    {
        auto cell = bp.removeFromLeft (kw);
        labelRects[i] = cell.removeFromTop (sc (16));
        knobs[i]->setBounds (cell);
        knobs[i]->setTextBoxStyle (juce::Slider::TextBoxBelow, false, juce::jmax (60, kw - 10), sc (20));
    }
    gainKnob.setTextBoxStyle (juce::Slider::TextBoxBelow, false, sc (130), sc (28));

    right = right.reduced (sc (6), sc (4));
    limitBtn.setBounds (right.removeFromTop (sc (30)));
    right.removeFromTop (sc (14));
    meterModeBox.setBounds (right.removeFromTop (sc (28)));
}

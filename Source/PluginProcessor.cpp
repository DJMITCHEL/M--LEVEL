#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <bit>
#include <cstdint>

using namespace MLevel;

namespace
{
// Sustituye NaN / infinitos por 0 (comprobación por bits, válida con fast-math).
void sanitise (juce::AudioBuffer<float>& buffer) noexcept
{
    const int n = buffer.getNumSamples();
    for (int c = 0; c < buffer.getNumChannels(); ++c)
    {
        float* d = buffer.getWritePointer (c);
        for (int i = 0; i < n; ++i)
        {
            const auto bits = std::bit_cast<std::uint32_t> (d[i]);
            if ((bits & 0x7F800000u) == 0x7F800000u)
                d[i] = 0.0f;
        }
    }
}
}

MLevelAudioProcessor::MLevelAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "MLEVEL", Params::createLayout())
{
    pTarget    = apvts.getRawParameterValue (Params::target);
    pGain      = apvts.getRawParameterValue (Params::gain);
    pResponse  = apvts.getRawParameterValue (Params::response);
    pThreshold = apvts.getRawParameterValue (Params::threshold);
    pCeiling   = apvts.getRawParameterValue (Params::ceiling);
    pCeilingOn = apvts.getRawParameterValue (Params::ceilingOn);
    pRide      = apvts.getRawParameterValue (Params::ride);
    pBypass    = apvts.getRawParameterValue (Params::bypass);
    pIn        = apvts.getRawParameterValue (Params::inActive);
}

MLevelAudioProcessor::~MLevelAudioProcessor()
{
    cancelPendingUpdate();
}

bool MLevelAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == out;
}

void MLevelAudioProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;
    const bool active = pBypass->load() < 0.5f && pIn->load() > 0.5f;

    engine.prepare (sampleRate, juce::jmax (1, getTotalNumOutputChannels()), active ? pGain->load() : 0.0f);
    metering.prepare (sampleRate);
    autoGain.prepare (sampleRate);
    setLatencySamples (engine.getLatencySamples());

    wasRide = false;
    handoverSamples = 0;
}

void MLevelAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numIn  = getTotalNumInputChannels();
    const int numOut = getTotalNumOutputChannels();
    for (int c = numIn; c < numOut; ++c)
        buffer.clear (c, 0, numSamples);
    if (numSamples <= 0 || numIn <= 0)
        return;

    sanitise (buffer);

    // La medición de entrada va siempre (también en bypass)
    const auto stats = metering.processInput (buffer);

    const float targetDb    = pTarget->load();
    const float manualGain  = pGain->load();
    const float response    = pResponse->load();
    const float thresholdDb = pThreshold->load();
    const bool  rideOn      = pRide->load() > 0.5f;
    const bool  bypass      = pBypass->load() > 0.5f;
    const bool  inOn        = pIn->load() > 0.5f;

    // ---- AUTO ----
    float result = 0.0f;
    if (autoGain.process (stats.meanSquare, numSamples, thresholdDb, targetDb, result))
    {
        if (rideOn)
            autoGain.setRideGain (result);
        postGainToParameter (result);
    }

    // ---- RIDE ----
    float effective = manualGain;
    if (rideOn)
    {
        if (! wasRide)
            autoGain.startRide (manualGain);
        const float rate = 6.0f - 5.4f * response * 0.01f;      // dB/s
        effective = autoGain.processRide (stats.meanSquare, numSamples, thresholdDb, targetDb, rate);
    }
    else
    {
        if (wasRide)
        {
            lastRideGain = autoGain.getRideGain();
            postGainToParameter (lastRideGain);                   // la perilla conserva el valor del ride
            handoverSamples = (int) (0.5 * currentSampleRate);
        }
        if (handoverSamples > 0)
        {
            effective = lastRideGain;
            handoverSamples -= numSamples;
            if (std::abs (manualGain - lastRideGain) < 0.11f)
                handoverSamples = 0;
        }
    }
    wasRide = rideOn;

    // ---- Ganancia + limitador ----
    engine.setResponse (response);
    engine.setCeiling (pCeiling->load(), pCeilingOn->load() > 0.5f && ! bypass);
    engine.setTargetGainDb ((! bypass && inOn) ? effective : 0.0f);
    engine.process (buffer);

    metering.processOutput (buffer);
    effectiveGainDb.store (effective);
}

void MLevelAudioProcessor::postGainToParameter (float db) noexcept
{
    pendingGain.store (db);
    pendingFlag.store (true);
    triggerAsyncUpdate();
}

void MLevelAudioProcessor::handleAsyncUpdate()
{
    if (pendingFlag.exchange (false))
    {
        if (auto* p = apvts.getParameter (Params::gain))
        {
            p->beginChangeGesture();
            p->setValueNotifyingHost (p->convertTo0to1 (pendingGain.load()));
            p->endChangeGesture();
        }
    }
}

juce::AudioProcessorEditor* MLevelAudioProcessor::createEditor()
{
    return new MLevelAudioProcessorEditor (*this);
}

void MLevelAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void MLevelAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MLevelAudioProcessor();
}

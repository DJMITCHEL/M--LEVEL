#include "AutoGain.h"
#include "LevelDetector.h"
#include <algorithm>
#include <cmath>

namespace MLevel
{
void AutoGain::prepare (double sr) noexcept
{
    sampleRate = sr > 0.0 ? sr : 44100.0;
    activeTarget = (std::int64_t) (3.0 * sampleRate);    // 3 s de señal activa
    minActive    = (std::int64_t) (0.5 * sampleRate);    // mínimo para dar un resultado
    maxTotal     = (std::int64_t) (15.0 * sampleRate);   // tiempo máximo de espera
    holdSamples  = (std::int64_t) (2.5 * sampleRate);    // tiempo que se muestra "completado"
    state.store (0);
    progress.store (0.0f);
    requested.store (false);
    rideInit = false;
    rideMs = 0.0f;
}

bool AutoGain::process (float meanSquare, int numSamples, float thresholdDb, float targetDb, float& resultGainDb) noexcept
{
    bool ready = false;

    if (requested.exchange (false))
    {
        sumSq = 0.0;
        activeSamples = elapsed = holdCounter = 0;
        progress.store (0.0f);
        state.store ((int) State::Analyzing);
    }

    const auto s = (State) state.load();
    if (s == State::Analyzing)
    {
        elapsed += numSamples;
        if (LevelDetector::powerToDb (meanSquare) >= thresholdDb)   // ignora silencios
        {
            sumSq += (double) meanSquare * (double) numSamples;
            activeSamples += numSamples;
        }
        progress.store (std::min (1.0f, (float) activeSamples / (float) activeTarget));

        if (activeSamples >= activeTarget || elapsed >= maxTotal)
        {
            if (activeSamples >= minActive)
            {
                const float rmsDb = LevelDetector::powerToDb ((float) (sumSq / (double) activeSamples));
                resultGainDb = std::clamp (targetDb - rmsDb, -24.0f, 24.0f);
                ready = true;
                state.store ((int) State::Done);
            }
            else
            {
                state.store ((int) State::NoSignal);
            }
            holdCounter = holdSamples;
        }
    }
    else if (s == State::Done || s == State::NoSignal)
    {
        holdCounter -= numSamples;
        if (holdCounter <= 0)
            state.store ((int) State::Idle);
    }
    return ready;
}

void AutoGain::startRide (float currentGainDb) noexcept
{
    rideGain = currentGainDb;
    rideMs = 0.0f;
    rideInit = false;
}

float AutoGain::processRide (float meanSquare, int numSamples, float thresholdDb, float targetDb, float rateDbPerSec) noexcept
{
    if (rideResetRequested.exchange (false))
        rideGain = 0.0f;

    if (LevelDetector::powerToDb (meanSquare) >= thresholdDb)
    {
        if (! rideInit)
        {
            rideMs = meanSquare;
            rideInit = true;
        }
        else
        {
            const float c = std::exp (-(float) numSamples / (3.0f * (float) sampleRate));   // 3 s
            rideMs = c * rideMs + (1.0f - c) * meanSquare;
        }
    }

    if (rideInit)
    {
        const float desired = std::clamp (targetDb - LevelDetector::powerToDb (rideMs), -24.0f, 24.0f);
        const float maxStep = rateDbPerSec * (float) numSamples / (float) sampleRate;
        rideGain += std::clamp (desired - rideGain, -maxStep, maxStep);
    }
    return rideGain;
}
}

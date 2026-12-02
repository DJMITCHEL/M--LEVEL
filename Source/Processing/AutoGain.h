#pragma once
#include <atomic>
#include <cstdint>

namespace MLevel
{
// AUTO: analiza una ventana de audio y calcula UNA ganancia fija (sin compresión).
// RIDE: corrección continua y lenta hacia TARGET, limitada en velocidad (dB/s).
class AutoGain
{
public:
    enum class State : int { Idle = 0, Analyzing = 1, Done = 2, NoSignal = 3 };

    void prepare (double sampleRate) noexcept;

    // ---- cualquier hilo ----
    void requestAnalysis() noexcept   { requested.store (true); }
    void requestRideReset() noexcept  { rideResetRequested.store (true); }
    State getState() const noexcept   { return (State) state.load(); }
    float getProgress() const noexcept { return progress.load(); }

    // ---- hilo de audio ----
    // Devuelve true cuando hay un resultado nuevo en resultGainDb.
    bool process (float meanSquare, int numSamples, float thresholdDb, float targetDb, float& resultGainDb) noexcept;

    void  startRide (float currentGainDb) noexcept;
    void  setRideGain (float db) noexcept { rideGain = db; }
    float getRideGain() const noexcept    { return rideGain; }
    float processRide (float meanSquare, int numSamples, float thresholdDb, float targetDb, float rateDbPerSec) noexcept;

private:
    double sampleRate = 44100.0;

    std::atomic<bool> requested { false }, rideResetRequested { false };
    std::atomic<int> state { 0 };
    std::atomic<float> progress { 0.0f };

    double sumSq = 0.0;
    std::int64_t activeSamples = 0, elapsed = 0, holdCounter = 0;
    std::int64_t activeTarget = 0, minActive = 0, maxTotal = 0, holdSamples = 0;

    float rideGain = 0.0f, rideMs = 0.0f;
    bool rideInit = false;
};
}

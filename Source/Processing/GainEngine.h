#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <vector>

namespace MLevel
{
// Aplica ganancia (solo ganancia, sin compresión) con rampa lineal en dB
// y, opcionalmente, un limitador "brickwall" con look-ahead.
// La línea de retardo es constante (latencia fija) para mantener la fase
// y no cambiar la latencia al activar/desactivar el limitador.
class GainEngine
{
public:
    static constexpr int kMaxChannels = 2;

    void prepare (double sampleRate, int numChannels, float initialGainDb);
    void setTargetGainDb (float db) noexcept;
    void setResponse (float percent) noexcept;            // 0..100 -> 20 ms .. 2 s
    void setCeiling (float ceilingDb, bool enabled) noexcept;
    int  getLatencySamples() const noexcept { return lookahead; }
    void process (juce::AudioBuffer<float>& buffer) noexcept;

private:
    double sr = 44100.0;
    int numCh = 2, lookahead = 64, avgLen = 33;

    // rampa de ganancia
    float currentDb = 0.0f, targetDb = 0.0f, step = 0.0f, gainLin = 1.0f;
    int stepsLeft = 0, rampSamples = 1000;

    // limitador
    bool limiterOn = false;
    float ceilingLin = 0.891f;
    float released = 1.0f, relCoef = 0.0f;
    std::vector<std::vector<float>> delay;
    std::vector<float> gRing, mRing;
    int delayPos = 0, gPos = 0, mPos = 0;
};
}

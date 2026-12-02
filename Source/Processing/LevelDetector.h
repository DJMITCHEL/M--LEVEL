#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <atomic>
#include <cmath>

namespace MLevel
{
// Medición independiente de la GUI. Se llama desde el hilo de audio;
// la GUI solo lee atómicos.
class LevelDetector
{
public:
    static constexpr float floorDb = -100.0f;

    struct BlockStats
    {
        float peak = 0.0f;        // pico lineal del bloque
        float meanSquare = 0.0f;  // potencia media (media de todos los canales)
    };

    void prepare (double sampleRate) noexcept;
    void reset() noexcept;
    BlockStats process (const juce::AudioBuffer<float>& buffer) noexcept;

    // Pico máximo desde la última lectura (la lee la GUI).
    float consumePeakDb() noexcept { return gainToDb (peakLin.exchange (0.0f)); }
    float getRmsDb() const noexcept { return rmsDb.load (std::memory_order_relaxed); }  // ventana ~100 ms
    float getVuDb()  const noexcept { return vuDb.load  (std::memory_order_relaxed); }  // integración ~300 ms

    static float powerToDb (float meanSquare) noexcept
    {
        return meanSquare > 1.0e-10f ? 10.0f * std::log10 (meanSquare) : floorDb;
    }
    static float gainToDb (float lin) noexcept
    {
        return lin > 1.0e-5f ? 20.0f * std::log10 (lin) : floorDb;
    }

private:
    double sampleRate = 44100.0;
    float msRms = 0.0f, msVu = 0.0f;
    std::atomic<float> peakLin { 0.0f };
    std::atomic<float> rmsDb { floorDb };
    std::atomic<float> vuDb { floorDb };
};
}

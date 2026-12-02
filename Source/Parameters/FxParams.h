#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

// M-LEVEL - DJ MICHEL AUDIO TOOLS
// Definición única de parámetros (IDs, rangos, valores por defecto).
namespace MLevel::Params
{
    // IDs (no cambiar tras publicar: rompen proyectos guardados)
    inline constexpr const char* target    = "target";     // dBFS RMS
    inline constexpr const char* gain      = "gain";       // dB
    inline constexpr const char* response  = "response";   // 0..100 %
    inline constexpr const char* threshold = "threshold";  // dBFS
    inline constexpr const char* ceiling   = "ceiling";    // dBFS
    inline constexpr const char* ceilingOn = "ceilingOn";  // limitador on/off
    inline constexpr const char* meterMode = "meterMode";  // Peak/RMS/VU
    inline constexpr const char* vuCal     = "vuCal";      // dBFS = 0 VU
    inline constexpr const char* ride      = "ride";
    inline constexpr const char* bypass    = "bypass";
    inline constexpr const char* inActive  = "in";         // botón IN

    inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        using namespace juce;
        using P  = AudioParameterFloat;
        using PB = AudioParameterBool;
        using PC = AudioParameterChoice;

        auto dB = [] (const char* suffix = " dB")
        {
            return AudioParameterFloatAttributes().withLabel (suffix);
        };

        AudioProcessorValueTreeState::ParameterLayout l;

        l.add (std::make_unique<P> (ParameterID { target, 1 },    "Target",
                                    NormalisableRange<float> (-30.f, -6.f, 0.1f), -18.f, dB (" dBFS")));
        l.add (std::make_unique<P> (ParameterID { gain, 1 },      "Gain",
                                    NormalisableRange<float> (-24.f, 24.f, 0.1f), 0.f, dB()));
        l.add (std::make_unique<P> (ParameterID { response, 1 },  "Response",
                                    NormalisableRange<float> (0.f, 100.f, 0.1f), 50.f, dB (" %")));
        l.add (std::make_unique<P> (ParameterID { threshold, 1 }, "Threshold",
                                    NormalisableRange<float> (-80.f, -20.f, 0.1f), -50.f, dB (" dBFS")));
        l.add (std::make_unique<P> (ParameterID { ceiling, 1 },   "Ceiling",
                                    NormalisableRange<float> (-12.f, 0.f, 0.1f), -1.f, dB (" dBFS")));
        l.add (std::make_unique<PB> (ParameterID { ceilingOn, 1 }, "Ceiling On", false));
        l.add (std::make_unique<PC> (ParameterID { meterMode, 1 }, "Meter Mode",
                                     StringArray { "Peak", "RMS", "VU" }, 1));
        l.add (std::make_unique<P> (ParameterID { vuCal, 1 },     "VU Calibration",
                                    NormalisableRange<float> (-24.f, -12.f, 0.5f), -18.f, dB (" dBFS")));
        l.add (std::make_unique<PB> (ParameterID { ride, 1 },     "Ride", false));
        l.add (std::make_unique<PB> (ParameterID { bypass, 1 },   "Bypass", false));
        l.add (std::make_unique<PB> (ParameterID { inActive, 1 }, "In", true));
        return l;
    }
}

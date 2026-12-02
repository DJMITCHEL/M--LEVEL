cmake_minimum_required(VERSION 3.22)
project(MLevel VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(MLevel
    COMPANY_NAME "DJ MICHEL"
    PLUGIN_MANUFACTURER_CODE DJMc
    PLUGIN_CODE MLvl
    FORMATS VST3
    PRODUCT_NAME "M-LEVEL"
    VST3_CATEGORIES Fx
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)   # TRUE copia a Common Files\VST3 (requiere admin)

target_sources(MLevel PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/Processing/GainEngine.cpp
    Source/Processing/LevelDetector.cpp
    Source/Processing/AutoGain.cpp
    Source/Processing/Metering.cpp
    Source/UI/GainKnob.cpp
    Source/UI/LevelMeter.cpp
    Source/UI/CustomLookAndFeel.cpp)

target_include_directories(MLevel PRIVATE Source)

target_compile_definitions(MLevel PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

if(MSVC)
    target_compile_options(MLevel PRIVATE /utf-8)
endif()

target_link_libraries(MLevel
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC  juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

cmake_minimum_required(VERSION 3.22)
project(WorshipStage VERSION 0.1.0)

# JUCE is fetched at configure time. Requires an internet connection on first build.
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(WorshipStage
    COMPANY_NAME "WorshipStageAudio"
    BUNDLE_ID "com.worshipstage.audio"
    PLUGIN_MANUFACTURER_CODE WSAU
    PLUGIN_CODE WSTG
    FORMATS VST3 Standalone
    PRODUCT_NAME "Worship Stage"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

juce_generate_juce_header(WorshipStage)

target_sources(WorshipStage PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h)

target_compile_features(WorshipStage PRIVATE cxx_std_17)
target_compile_definitions(WorshipStage PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(WorshipStage PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_formats
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags)

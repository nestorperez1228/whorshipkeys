#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class WorshipStageAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit WorshipStageAudioProcessorEditor (WorshipStageAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct LayerControls
    {
        juce::TextButton loadButton { "LOAD SAMPLE" };
        juce::Label title;
        juce::Slider gain, attack, release;
        juce::Label gainLabel, attackLabel, releaseLabel;
    };
    WorshipStageAudioProcessor& processor;
    std::array<LayerControls, 4> controls;
    std::unique_ptr<juce::FileChooser> chooser;
    void loadLayerSample (int index);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WorshipStageAudioProcessorEditor)
};

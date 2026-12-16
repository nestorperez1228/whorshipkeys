#pragma once
#include <JuceHeader.h>
#include <array>

class WorshipStageAudioProcessor final : public juce::AudioProcessor
{
public:
    WorshipStageAudioProcessor();
    ~WorshipStageAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    bool loadSample (int layer, const juce::File& file);
    juce::String getSampleName (int layer) const;
    void setLayerGain (int layer, float gain);
    void setLayerEnvelope (int layer, float attackSeconds, float releaseSeconds);

private:
    struct Layer
    {
        juce::Synthesiser synth;
        juce::String sampleName { "No sample loaded" };
        juce::File sampleFile;
        float gain = 0.8f;
        float attack = 0.01f;
        float release = 1.2f;
    };

    std::array<Layer, 4> layers;
    juce::AudioFormatManager formatManager;
    juce::AudioBuffer<float> layerBuffer;
    juce::AudioBuffer<float> mixBuffer;
    double currentSampleRate = 48000.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WorshipStageAudioProcessor)
};

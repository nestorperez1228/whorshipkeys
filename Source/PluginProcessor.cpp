#include "PluginProcessor.h"
#include "PluginEditor.h"

WorshipStageAudioProcessor::WorshipStageAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    formatManager.registerBasicFormats();
    for (auto& layer : layers)
        for (int i = 0; i < 16; ++i)
            layer.synth.addVoice (new juce::SamplerVoice());
}

void WorshipStageAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    for (auto& layer : layers)
        layer.synth.setCurrentPlaybackSampleRate (sampleRate);
    layerBuffer.setSize (2, samplesPerBlock, false, false, true);
    mixBuffer.setSize (2, samplesPerBlock, false, false, true);
}

void WorshipStageAudioProcessor::releaseResources() {}

bool WorshipStageAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
}

void WorshipStageAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();
    buffer.clear();
    if (layerBuffer.getNumSamples() < samples)
    {
        layerBuffer.setSize (2, samples, false, false, true);
        mixBuffer.setSize (2, samples, false, false, true);
    }

    for (auto& layer : layers)
    {
        layerBuffer.clear();
        layer.synth.renderNextBlock (layerBuffer, midi, 0, samples);
        for (int ch = 0; ch < channels; ++ch)
            buffer.addFrom (ch, 0, layerBuffer, juce::jmin (ch, 1), 0, samples, layer.gain);
    }
}

bool WorshipStageAudioProcessor::loadSample (int layerIndex, const juce::File& file)
{
    if (! juce::isPositiveAndBelow (layerIndex, (int) layers.size()) || ! file.existsAsFile())
        return false;

    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
    if (reader == nullptr || reader->lengthInSamples <= 0 || reader->lengthInSamples > (juce::int64) (reader->sampleRate * 60.0 * 15.0))
        return false;

    auto& layer = layers[(size_t) layerIndex];
    layer.synth.clearSounds();
    juce::BigInteger notes;
    notes.setRange (0, 128, true);
    auto* sound = new juce::SamplerSound (file.getFileNameWithoutExtension(), *reader, notes, 60,
                                          layer.attack, layer.release, 15.0);
    layer.synth.addSound (sound);
    layer.sampleName = file.getFileNameWithoutExtension();
    layer.sampleFile = file;
    return true;
}

juce::String WorshipStageAudioProcessor::getSampleName (int layer) const
{
    if (! juce::isPositiveAndBelow (layer, (int) layers.size())) return {};
    return layers[(size_t) layer].sampleName;
}

void WorshipStageAudioProcessor::setLayerGain (int layer, float gain)
{
    if (juce::isPositiveAndBelow (layer, (int) layers.size()))
        layers[(size_t) layer].gain = juce::jlimit (0.0f, 1.5f, gain);
}

void WorshipStageAudioProcessor::setLayerEnvelope (int layer, float attack, float release)
{
    if (! juce::isPositiveAndBelow (layer, (int) layers.size())) return;
    auto& item = layers[(size_t) layer];
    item.attack = juce::jlimit (0.001f, 10.0f, attack);
    item.release = juce::jlimit (0.01f, 20.0f, release);
    // SamplerSound envelope values are fixed when the sample is loaded; reload to apply changes.
    if (item.sampleFile.existsAsFile()) loadSample (layer, item.sampleFile);
}

void WorshipStageAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    juce::ValueTree state ("WorshipStageState");
    for (int i = 0; i < (int) layers.size(); ++i)
    {
        juce::ValueTree node ("Layer");
        node.setProperty ("index", i, nullptr);
        node.setProperty ("file", layers[(size_t) i].sampleFile.getFullPathName(), nullptr);
        node.setProperty ("gain", layers[(size_t) i].gain, nullptr);
        node.setProperty ("attack", layers[(size_t) i].attack, nullptr);
        node.setProperty ("release", layers[(size_t) i].release, nullptr);
        state.addChild (node, -1, nullptr);
    }
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void WorshipStageAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml == nullptr || ! xml->hasTagName ("WorshipStageState")) return;
    auto state = juce::ValueTree::fromXml (*xml);
    for (int i = 0; i < state.getNumChildren(); ++i)
    {
        auto node = state.getChild (i);
        const int index = (int) node.getProperty ("index", -1);
        if (! juce::isPositiveAndBelow (index, (int) layers.size())) continue;
        auto& layer = layers[(size_t) index];
        layer.gain = (float) node.getProperty ("gain", 0.8);
        layer.attack = (float) node.getProperty ("attack", 0.01);
        layer.release = (float) node.getProperty ("release", 1.2);
        juce::File file (node.getProperty ("file").toString());
        if (file.existsAsFile()) loadSample (index, file);
    }
}

juce::AudioProcessorEditor* WorshipStageAudioProcessor::createEditor()
{
    return new WorshipStageAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WorshipStageAudioProcessor();
}

#include "PluginEditor.h"

WorshipStageAudioProcessorEditor::WorshipStageAudioProcessorEditor (WorshipStageAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (820, 540);
    for (int i = 0; i < 4; ++i)
    {
        auto& c = controls[(size_t) i];
        c.title.setText ("LAYER " + juce::String (i + 1) + "  |  " + processor.getSampleName (i), juce::dontSendNotification);
        c.title.setColour (juce::Label::textColourId, juce::Colours::white);
        c.title.setFont (juce::Font (16.0f, juce::Font::bold));
        addAndMakeVisible (c.title);
        addAndMakeVisible (c.loadButton);
        c.loadButton.onClick = [this, i] { loadLayerSample (i); };
        auto setupSlider = [this] (juce::Slider& slider, juce::Label& label, const juce::String& text, double min, double max, double value)
        {
            label.setText (text, juce::dontSendNotification);
            label.setColour (juce::Label::textColourId, juce::Colours::lightgrey);
            addAndMakeVisible (label);
            slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
            slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 66, 20);
            slider.setRange (min, max, 0.01);
            slider.setValue (value);
            addAndMakeVisible (slider);
        };
        setupSlider (c.gain, c.gainLabel, "LEVEL", 0.0, 1.5, 0.8);
        setupSlider (c.attack, c.attackLabel, "ATTACK", 0.001, 5.0, 0.01);
        setupSlider (c.release, c.releaseLabel, "RELEASE", 0.01, 12.0, 1.2);
        c.gain.onValueChange = [this, i, &c] { processor.setLayerGain (i, (float) c.gain.getValue()); };
        c.attack.onValueChange = [this, i, &c] { processor.setLayerEnvelope (i, (float) c.attack.getValue(), (float) c.release.getValue()); };
        c.release.onValueChange = [this, i, &c] { processor.setLayerEnvelope (i, (float) c.attack.getValue(), (float) c.release.getValue()); };
    }
}

void WorshipStageAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour::fromRGB (17, 20, 25));
    g.setColour (juce::Colour::fromRGB (212, 165, 92));
    g.setFont (juce::Font (27.0f, juce::Font::bold));
    g.drawText ("WORSHIP STAGE", 24, 18, 360, 38, juce::Justification::left);
    g.setColour (juce::Colours::grey);
    g.setFont (12.0f);
    g.drawText ("SAMPLE INSTRUMENT  |  24-BIT / 48 kHz TARGET  |  BUILD 0.1", 26, 55, 500, 20, juce::Justification::left);
    g.setColour (juce::Colour::fromRGB (36, 42, 50));
    for (int i = 0; i < 4; ++i)
        g.fillRoundedRectangle (juce::Rectangle<float> (20.0f + (i % 2) * 400.0f, 94.0f + (i / 2) * 218.0f, 380.0f, 198.0f), 10.0f);
}

void WorshipStageAudioProcessorEditor::resized()
{
    for (int i = 0; i < 4; ++i)
    {
        auto& c = controls[(size_t) i];
        const int x = 32 + (i % 2) * 400;
        const int y = 105 + (i / 2) * 218;
        c.title.setBounds (x, y, 350, 24);
        c.loadButton.setBounds (x, y + 30, 145, 30);
        c.gainLabel.setBounds (x, y + 72, 95, 18);
        c.attackLabel.setBounds (x + 120, y + 72, 95, 18);
        c.releaseLabel.setBounds (x + 240, y + 72, 95, 18);
        c.gain.setBounds (x, y + 88, 105, 100);
        c.attack.setBounds (x + 120, y + 88, 105, 100);
        c.release.setBounds (x + 240, y + 88, 105, 100);
    }
}

void WorshipStageAudioProcessorEditor::loadLayerSample (int index)
{
    chooser = std::make_unique<juce::FileChooser> ("Choose a piano or pad sample", juce::File{}, "*.wav;*.aiff;*.flac");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this, index] (const juce::FileChooser& fc)
        {
            const auto file = fc.getResult();
            if (file.existsAsFile() && processor.loadSample (index, file))
                controls[(size_t) index].title.setText ("LAYER " + juce::String (index + 1) + "  |  " + processor.getSampleName (index), juce::dontSendNotification);
        });
}

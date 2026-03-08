#include <PluginProcessor.hpp>
#include <PluginEditor.hpp>

AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor(AudioPluginAudioProcessor& p):
    AudioProcessorEditor (&p),
    audioProcessor (p)
{
    (void) audioProcessor;

    // Your plugin window size
    setSize(400, 300);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& window)
{
    window.fillAll (juce::Colours::black);

    window.setColour (juce::Colours::white);
    window.setFont (15.0f);
    window.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void AudioPluginAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}

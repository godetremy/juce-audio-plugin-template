#ifndef PLUGIN_EDITOR_HPP
#define PLUGIN_EDITOR_HPP

#include "PluginProcessor.hpp"

class AudioPluginAudioProcessorEditor final: public juce::AudioProcessorEditor {
    private:
        AudioPluginAudioProcessor                       &audioProcessor;
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR    (AudioPluginAudioProcessorEditor)
    public:
        explicit AudioPluginAudioProcessorEditor(AudioPluginAudioProcessor&);
        ~AudioPluginAudioProcessorEditor() override;

        void            paint(juce::Graphics&) override;
        void            resized() override;
};

#endif //PLUGIN_EDITOR_HPP
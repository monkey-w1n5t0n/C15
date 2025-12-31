#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

class C15VstAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    C15VstAudioProcessorEditor (C15VstAudioProcessor&);
    ~C15VstAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    C15VstAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (C15VstAudioProcessorEditor)
};

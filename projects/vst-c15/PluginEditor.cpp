#include "PluginProcessor.h"
#include "PluginEditor.h"

C15VstAudioProcessorEditor::C15VstAudioProcessorEditor (C15VstAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (400, 300);
}

C15VstAudioProcessorEditor::~C15VstAudioProcessorEditor()
{
}

void C15VstAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("C15 VST Placeholder", getLocalBounds(), juce::Justification::centred, 1);
}

void C15VstAudioProcessorEditor::resized()
{
}

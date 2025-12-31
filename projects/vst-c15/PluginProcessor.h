#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "dsp_host_dual.h"
#include <memory>

class C15VstAudioProcessor : public juce::AudioProcessor
{
public:
    C15VstAudioProcessor();
    ~C15VstAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

private:
    std::unique_ptr<dsp_host_dual> m_dsp;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (C15VstAudioProcessor)
};
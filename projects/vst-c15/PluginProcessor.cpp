#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <parameter_list.h>

#ifdef __arm__
#else
#include <immintrin.h>
#endif

class C15AudioParameter : public juce::AudioParameterFloat
{
public:
    C15AudioParameter(const C15::ParameterDescriptor& desc, dsp_host_dual* dsp)
        : juce::AudioParameterFloat(juce::String(desc.m_param.m_index),
                                    desc.m_pg.m_param_label_full[0] == '\0' ? desc.m_pg.m_param_label_short : desc.m_pg.m_param_label_full,
                                    0.0f, 1.0f, desc.m_initial),
          m_desc(desc), m_dsp(dsp)
    {
    }

    void setValue(float newValue) override
    {
        juce::AudioParameterFloat::setValue(newValue);
        triggerUpdate(newValue);
    }

    void triggerUpdate(float value)
    {
        if (!m_dsp) return;

        switch (m_desc.m_param.m_type)
        {
            case C15::Descriptors::ParameterType::Global_Modulateable:
            {
                nltools::msg::ModulateableParameterChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                m_dsp->globalParChg(m_desc.m_param.m_index, msg);
                break;
            }
            case C15::Descriptors::ParameterType::Global_Unmodulateable:
            {
                nltools::msg::UnmodulateableParameterChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                m_dsp->globalParChg(m_desc.m_param.m_index, msg);
                break;
            }
            case C15::Descriptors::ParameterType::Local_Modulateable:
            {
                nltools::msg::ModulateableParameterChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                msg.voiceGroup = VoiceGroup::I;
                m_dsp->localParChg(m_desc.m_param.m_index, msg);
                break;
            }
            case C15::Descriptors::ParameterType::Local_Unmodulateable:
            {
                nltools::msg::UnmodulateableParameterChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                msg.voiceGroup = VoiceGroup::I;
                
                // Special cases for unison/mono
                switch(static_cast<C15::Parameters::Local_Unmodulateables>(m_desc.m_param.m_index))
                {
                    case C15::Parameters::Local_Unmodulateables::Unison_Voices:
                        m_dsp->localUnisonVoicesChg(msg);
                        break;
                    case C15::Parameters::Local_Unmodulateables::Mono_Grp_Enable:
                        m_dsp->localMonoEnableChg(msg);
                        break;
                    case C15::Parameters::Local_Unmodulateables::Mono_Grp_Prio:
                        m_dsp->localMonoPriorityChg(msg);
                        break;
                    case C15::Parameters::Local_Unmodulateables::Mono_Grp_Legato:
                        m_dsp->localMonoLegatoChg(msg);
                        break;
                    default:
                        m_dsp->localParChg(m_desc.m_param.m_index, msg);
                        break;
                }
                break;
            }
            case C15::Descriptors::ParameterType::Macro_Control:
            {
                nltools::msg::MacroControlChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                m_dsp->globalParChg(m_desc.m_param.m_index, msg);
                break;
            }
            case C15::Descriptors::ParameterType::Macro_Time:
            {
                nltools::msg::UnmodulateableParameterChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                m_dsp->globalTimeChg(m_desc.m_param.m_index, msg);
                break;
            }
            case C15::Descriptors::ParameterType::Hardware_Amount:
            {
                nltools::msg::HWAmountChangedMessage msg{};
                msg.parameterId = m_desc.m_param.m_index;
                msg.controlPosition = value;
                m_dsp->globalParChg(m_desc.m_param.m_index, msg);
                break;
            }
            case C15::Descriptors::ParameterType::Hardware_Source:
            {
                m_dsp->onHWChanged(m_desc.m_param.m_index, value, false);
                break;
            }
            case C15::Descriptors::ParameterType::None:
                break;
        }
    }

private:
    const C15::ParameterDescriptor& m_desc;
    dsp_host_dual* m_dsp;
};

C15VstAudioProcessor::C15VstAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       m_dsp(std::make_unique<dsp_host_dual>())
#endif
{
    for (int i = 0; i < C15::Config::tcd_elements; ++i)
    {
        const auto& desc = C15::ParameterList[i];
        if (desc.m_param.m_type != C15::Descriptors::ParameterType::None)
        {
            addParameter(new C15AudioParameter(desc, m_dsp.get()));
        }
    }
}

C15VstAudioProcessor::~C15VstAudioProcessor()
{
}

const juce::String C15VstAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool C15VstAudioProcessor::acceptsMidi() const
{
    return true;
}

bool C15VstAudioProcessor::producesMidi() const
{
    return false;
}

bool C15VstAudioProcessor::isMidiEffect() const
{
    return false;
}

double C15VstAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int C15VstAudioProcessor::getNumPrograms()
{
    return 1;
}

int C15VstAudioProcessor::getCurrentProgram()
{
    return 0;
}

void C15VstAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String C15VstAudioProcessor::getProgramName (int index)
{
    return {};
}

void C15VstAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

void C15VstAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    m_dsp->init(static_cast<uint32_t>(sampleRate), 24);
    
    // Push current parameter values to the engine
    for (auto* p : getParameters())
    {
        if (auto* c15p = dynamic_cast<C15AudioParameter*>(p))
        {
            c15p->triggerUpdate(c15p->get());
        }
    }
}

void C15VstAudioProcessor::releaseResources()
{
}

bool C15VstAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}

void C15VstAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

#ifdef __arm__
#else
    _mm_setcsr(_mm_getcsr() | (1 << 15) | (1 << 6));
#endif

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Handle MIDI
    for (const auto metadata : midiMessages)
    {
        auto message = metadata.getMessage();
        if (message.isNoteOn())
        {
            m_dsp->onKeyDown(message.getNoteNumber(), message.getVelocity() / 127.0f, dsp_host_dual::InputEventSource::External_Primary);
        }
        else if (message.isNoteOff())
        {
            m_dsp->onKeyUp(message.getNoteNumber(), message.getVelocity() / 127.0f, dsp_host_dual::InputEventSource::External_Primary);
        }
    }

    // Render Audio
    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = totalNumOutputChannels > 1 ? buffer.getWritePointer(1) : nullptr;

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        m_dsp->render();
        leftChannel[i] = m_dsp->m_mainOut_L;
        if (rightChannel)
            rightChannel[i] = m_dsp->m_mainOut_R;
    }
}

bool C15VstAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* C15VstAudioProcessor::createEditor()
{
    return new C15VstAudioProcessorEditor (*this);
}

void C15VstAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
}

void C15VstAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new C15VstAudioProcessor();
}

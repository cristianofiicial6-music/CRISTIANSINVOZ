#include "PluginProcessor.h"
#include "PluginEditor.h"

CristiansinvozAudioProcessor::CristiansinvozAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

CristiansinvozAudioProcessor::APVTS::ParameterLayout
CristiansinvozAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "reverb", "Reverb Reduce", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 35.0f));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "echo", "Echo Reduce", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 25.0f));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "room", "Room Reduce", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 20.0f));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "preserve", "Voice Preserve", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 75.0f));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "mix", "Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "output", "Output", juce::NormalisableRange<float>(-18.0f, 6.0f, 0.1f), 0.0f));
    return layout;
}

void CristiansinvozAudioProcessor::prepareToPlay (double sampleRate, int)
{
    juce::dsp::ProcessSpec spec { sampleRate, 512, (juce::uint32) getTotalNumOutputChannels() };
    juce::dsp::IIR::Coefficients<float>::Ptr hp =
        juce::dsp::IIR::Coefficients<float>::makeHighPass (sampleRate, 65.0f);
    highPassL.coefficients = hp;
    highPassR.coefficients = hp;
    highPassL.reset();
    highPassR.reset();
}

void CristiansinvozAudioProcessor::releaseResources() {}

void CristiansinvozAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin (2, getTotalNumInputChannels());
    const int samples = buffer.getNumSamples();
    auto* dryL = buffer.getWritePointer (0);
    juce::AudioBuffer<float> dry;
    dry.makeCopyOf (buffer);

    // Safe starting point: remove subsonic rumble and provide output/mix staging.
    // Reverb/echo controls are parameter/UI scaffolding only in this first prototype;
    // dedicated de-reverb/de-echo DSP is not implemented yet.
    for (int i = 0; i < samples; ++i)
    {
        float l = highPassL.processSample (dry.getSample (0, i));
        float r = channels > 1 ? highPassR.processSample (dry.getSample (1, i)) : l;
        const float mix = *parameters.getRawParameterValue ("mix") * 0.01f;
        const float gain = juce::Decibels::decibelsToGain (*parameters.getRawParameterValue ("output"));
        dryL[i] = (dry.getSample (0, i) * (1.0f - mix) + l * mix) * gain;
        if (channels > 1)
            buffer.getWritePointer (1)[i] = (dry.getSample (1, i) * (1.0f - mix) + r * mix) * gain;
    }
}

juce::AudioProcessorEditor* CristiansinvozAudioProcessor::createEditor()
{
    return new CristiansinvozAudioProcessorEditor (*this);
}

void CristiansinvozAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}

void CristiansinvozAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CristiansinvozAudioProcessor();
}

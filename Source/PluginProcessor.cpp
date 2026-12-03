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
    auto hp = juce::dsp::IIR::Coefficients<float>::makeHighPass (sampleRate, 65.0f);
    highPassL.coefficients = hp;
    highPassR.coefficients = hp;
    highPassL.reset();
    highPassR.reset();

    // Smoothed amplitude follower used by the first ambience-expander stage.
    envelopeAttack  = std::exp (-1.0f / (0.005f * (float) sampleRate));
    envelopeRelease = std::exp (-1.0f / (0.180f * (float) sampleRate));
    ambienceEnvelopeL = ambienceEnvelopeR = 0.0f;
}

void CristiansinvozAudioProcessor::releaseResources() {}

void CristiansinvozAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int inputChannels = getTotalNumInputChannels();
    const int channels = juce::jmin (2, inputChannels);
    const int samples = buffer.getNumSamples();
    const float mix = *parameters.getRawParameterValue ("mix") * 0.01f;
    const float outputGain = juce::Decibels::decibelsToGain (
        *parameters.getRawParameterValue ("output"));

    const float reverb = *parameters.getRawParameterValue ("reverb") * 0.01f;
    const float room = *parameters.getRawParameterValue ("room") * 0.01f;
    const float preserve = *parameters.getRawParameterValue ("preserve") * 0.01f;

    // Gentle downward expander: attenuates low-level ambience between vocal phrases.
    // It does not unmix a printed reverb or identify/remove discrete delay repeats.
    const float amount = juce::jlimit (0.0f, 1.0f, 0.65f * reverb + 0.35f * room);
    const float thresholdDb = -54.0f + (1.0f - preserve) * 18.0f;
    const float threshold = juce::Decibels::decibelsToGain (thresholdDb);
    const float maxAttenuationDb = amount * 12.0f;
    const float maxAttenuation = juce::Decibels::decibelsToGain (-maxAttenuationDb);

    for (int ch = 0; ch < channels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        auto& envelope = (ch == 0 ? ambienceEnvelopeL : ambienceEnvelopeR);
        auto& filter = (ch == 0 ? highPassL : highPassR);

        for (int i = 0; i < samples; ++i)
        {
            const float drySample = data[i];
            const float filtered = filter.processSample (drySample);
            const float magnitude = std::abs (filtered);
            const float coefficient = magnitude > envelope ? envelopeAttack : envelopeRelease;
            envelope = coefficient * envelope + (1.0f - coefficient) * magnitude;

            float reduction = 1.0f;
            if (amount > 0.001f && envelope < threshold)
            {
                const float position = juce::jlimit (0.0f, 1.0f,
                    (threshold - envelope) / juce::jmax (threshold, 0.00001f));
                reduction = 1.0f - position * (1.0f - maxAttenuation);
            }

            const float processed = filtered * reduction;
            data[i] = (drySample * (1.0f - mix) + processed * mix) * outputGain;
        }
    }

    for (int ch = channels; ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, samples);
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

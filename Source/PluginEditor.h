#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class CristiansinvozAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit CristiansinvozAudioProcessorEditor (CristiansinvozAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    CristiansinvozAudioProcessor& audioProcessor;
    juce::Slider reverb, echo, room, preserve, mix, output;
    juce::Label title, subtitle, status;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> reverbAttachment, echoAttachment, roomAttachment,
        preserveAttachment, mixAttachment, outputAttachment;
    void styleSlider (juce::Slider&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CristiansinvozAudioProcessorEditor)
};

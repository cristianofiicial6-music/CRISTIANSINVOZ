#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>

class CristiansinvozAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit CristiansinvozAudioProcessorEditor (CristiansinvozAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    CristiansinvozAudioProcessor& audioProcessor;
    juce::Slider reverb, echo, room, preserve, mix, output;
    juce::TextButton autoCleanButton { "AUTO CLEAN" };
    juce::Label title, subtitle, status;
    std::array<juce::Label, 6> sliderLabels;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> reverbAttachment, echoAttachment, roomAttachment,
        preserveAttachment, mixAttachment, outputAttachment;
    void styleSlider (juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CristiansinvozAudioProcessorEditor)
};

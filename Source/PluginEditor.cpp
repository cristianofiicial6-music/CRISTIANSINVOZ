#include "PluginEditor.h"

CristiansinvozAudioProcessorEditor::CristiansinvozAudioProcessorEditor (CristiansinvozAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (620, 420);
    title.setText ("VOX CLEAN PRO", juce::dontSendNotification);
    title.setFont (juce::Font (juce::FontOptions (27.0f, juce::Font::bold)));
    title.setColour (juce::Label::textColourId, juce::Colour (0xfff2f7fa));
    addAndMakeVisible (title);
    subtitle.setText ("CRISTIANSINVOZ  •  VOCAL AMBIENCE WORKSTATION", juce::dontSendNotification);
    subtitle.setFont (juce::Font (juce::FontOptions (10.0f)));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xff54d9e8));
    addAndMakeVisible (subtitle);
    status.setText ("PROTOTYPE  •  DE-REVERB / DE-ECHO DSP IN DEVELOPMENT", juce::dontSendNotification);
    status.setFont (juce::Font (juce::FontOptions (10.0f)));
    status.setColour (juce::Label::textColourId, juce::Colour (0xffffc66d));
    addAndMakeVisible (status);

    styleSlider (reverb, sliderLabels[0], "REVERB REDUCE");
    styleSlider (echo, sliderLabels[1], "ECHO REDUCE");
    styleSlider (room, sliderLabels[2], "ROOM REDUCE");
    styleSlider (preserve, sliderLabels[3], "VOICE PRESERVE");
    styleSlider (mix, sliderLabels[4], "MIX");
    styleSlider (output, sliderLabels[5], "OUTPUT");

    autoCleanButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff167d8c));
    autoCleanButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    autoCleanButton.onClick = [this]
    {
        auto& state = audioProcessor.parameters;
        if (auto* p = state.getParameter ("reverb"))   p->setValueNotifyingHost (0.70f);
        if (auto* p = state.getParameter ("echo"))     p->setValueNotifyingHost (0.30f);
        if (auto* p = state.getParameter ("room"))     p->setValueNotifyingHost (0.65f);
        if (auto* p = state.getParameter ("preserve")) p->setValueNotifyingHost (0.85f);
    };
    addAndMakeVisible (autoCleanButton);

    auto& params = audioProcessor.parameters;
    reverbAttachment = std::make_unique<Attachment>(params, "reverb", reverb);
    echoAttachment = std::make_unique<Attachment>(params, "echo", echo);
    roomAttachment = std::make_unique<Attachment>(params, "room", room);
    preserveAttachment = std::make_unique<Attachment>(params, "preserve", preserve);
    mixAttachment = std::make_unique<Attachment>(params, "mix", mix);
    outputAttachment = std::make_unique<Attachment>(params, "output", output);
}

void CristiansinvozAudioProcessorEditor::styleSlider (juce::Slider& s, juce::Label& label, const juce::String& name)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff42cddd));
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff263943));
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xffe9fbff));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff263943));
    s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff111a20));
    addAndMakeVisible (s);
    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, juce::Colour (0xffa8bac3));
    addAndMakeVisible (label);
    s.getProperties().set ("caption", name);
}

void CristiansinvozAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff0a1117));
    g.setColour (juce::Colour (0xff14232c));
    g.fillRoundedRectangle (18.0f, 88.0f, 584.0f, 300.0f, 16.0f);
    g.setColour (juce::Colour (0xff42cddd));
    g.fillRoundedRectangle (18.0f, 18.0f, 4.0f, 48.0f, 2.0f);
    g.setColour (juce::Colour (0xff223944));
    g.drawRoundedRectangle (18.0f, 88.0f, 584.0f, 300.0f, 16.0f, 1.0f);
    g.setColour (juce::Colour (0xff6d818c));
    g.setFont (11.0f);
    g.drawText ("INSERT ON ANY VOCAL TRACK", 390, 40, 210, 18, juce::Justification::centredRight);
}

void CristiansinvozAudioProcessorEditor::resized()
{
    title.setBounds (32, 18, 330, 34);
    subtitle.setBounds (33, 52, 420, 20);
    status.setBounds (32, 360, 560, 18);
    autoCleanButton.setBounds (420, 345, 160, 34);

    const int x0 = 34, y0 = 112, w = 175, h = 112;
    juce::Slider* sliders[] = { &reverb, &echo, &room, &preserve, &mix, &output };
    for (int i = 0; i < 6; ++i)
    {
        const int col = i % 3, row = i / 3;
        const int x = x0 + col * 188, y = y0 + row * 126;
        sliderLabels[(size_t) i].setBounds (x, y, w, 18);
        sliders[i]->setBounds (x, y + 18, w, h - 18);
    }
}

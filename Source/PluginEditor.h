#pragma once
#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
class nnAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    nnAudioProcessorEditor(nnAudioProcessor&);
    ~nnAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;
private:
    nnAudioProcessor& processorRef;
    nnLookAndFeel lnf;
    juce::Slider knob_INPUT_GAIN;
    juce::Label lbl_INPUT_GAIN;
    juce::AudioProcessorValueTreeState::SliderAttachment att_INPUT_GAIN;
    juce::Slider knob_EXCITER_FREQ_EIVH;
    juce::Label lbl_EXCITER_FREQ_EIVH;
    juce::AudioProcessorValueTreeState::SliderAttachment att_EXCITER_FREQ_EIVH;
    juce::Slider knob_EXCITER_DRIVE_EIVH;
    juce::Label lbl_EXCITER_DRIVE_EIVH;
    juce::AudioProcessorValueTreeState::SliderAttachment att_EXCITER_DRIVE_EIVH;
    juce::Slider knob_EXCITER_MIX_EIVH;
    juce::Label lbl_EXCITER_MIX_EIVH;
    juce::AudioProcessorValueTreeState::SliderAttachment att_EXCITER_MIX_EIVH;
    juce::Slider knob_OUTPUT_GAIN;
    juce::Label lbl_OUTPUT_GAIN;
    juce::AudioProcessorValueTreeState::SliderAttachment att_OUTPUT_GAIN;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(nnAudioProcessorEditor)
};

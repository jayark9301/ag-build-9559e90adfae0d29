#include "PluginEditor.h"
nnAudioProcessorEditor::nnAudioProcessorEditor(nnAudioProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p),
      att_INPUT_GAIN(processorRef.apvts,"INPUT_GAIN",knob_INPUT_GAIN),
      att_EXCITER_FREQ_EIVH(processorRef.apvts,"EXCITER_FREQ_EIVH",knob_EXCITER_FREQ_EIVH),
      att_EXCITER_DRIVE_EIVH(processorRef.apvts,"EXCITER_DRIVE_EIVH",knob_EXCITER_DRIVE_EIVH),
      att_EXCITER_MIX_EIVH(processorRef.apvts,"EXCITER_MIX_EIVH",knob_EXCITER_MIX_EIVH),
      att_OUTPUT_GAIN(processorRef.apvts,"OUTPUT_GAIN",knob_OUTPUT_GAIN)
{
    setLookAndFeel(&lnf); setSize(524,292);
    knob_INPUT_GAIN.setSliderStyle(juce::Slider::RotaryVerticalDrag); knob_INPUT_GAIN.setTextBoxStyle(juce::Slider::TextBoxBelow,false,112,16); knob_INPUT_GAIN.setLookAndFeel(&lnf); knob_INPUT_GAIN.setDoubleClickReturnValue(true,0.0f); addAndMakeVisible(knob_INPUT_GAIN); lbl_INPUT_GAIN.setText("INPUT",juce::dontSendNotification); lbl_INPUT_GAIN.setJustificationType(juce::Justification::centred); lbl_INPUT_GAIN.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),9.5f,juce::Font::bold)); lbl_INPUT_GAIN.setColour(juce::Label::textColourId,juce::Colour(0xffe8eaf0).withAlpha(0.6f)); addAndMakeVisible(lbl_INPUT_GAIN);
    knob_EXCITER_FREQ_EIVH.setSliderStyle(juce::Slider::RotaryVerticalDrag); knob_EXCITER_FREQ_EIVH.setTextBoxStyle(juce::Slider::TextBoxBelow,false,112,16); knob_EXCITER_FREQ_EIVH.setLookAndFeel(&lnf); knob_EXCITER_FREQ_EIVH.setDoubleClickReturnValue(true,5000.0f); addAndMakeVisible(knob_EXCITER_FREQ_EIVH); lbl_EXCITER_FREQ_EIVH.setText("EXCITER FREQ",juce::dontSendNotification); lbl_EXCITER_FREQ_EIVH.setJustificationType(juce::Justification::centred); lbl_EXCITER_FREQ_EIVH.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),9.5f,juce::Font::bold)); lbl_EXCITER_FREQ_EIVH.setColour(juce::Label::textColourId,juce::Colour(0xffe8eaf0).withAlpha(0.6f)); addAndMakeVisible(lbl_EXCITER_FREQ_EIVH);
    knob_EXCITER_DRIVE_EIVH.setSliderStyle(juce::Slider::RotaryVerticalDrag); knob_EXCITER_DRIVE_EIVH.setTextBoxStyle(juce::Slider::TextBoxBelow,false,112,16); knob_EXCITER_DRIVE_EIVH.setLookAndFeel(&lnf); knob_EXCITER_DRIVE_EIVH.setDoubleClickReturnValue(true,40.0f); addAndMakeVisible(knob_EXCITER_DRIVE_EIVH); lbl_EXCITER_DRIVE_EIVH.setText("EXCITER DRIVE",juce::dontSendNotification); lbl_EXCITER_DRIVE_EIVH.setJustificationType(juce::Justification::centred); lbl_EXCITER_DRIVE_EIVH.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),9.5f,juce::Font::bold)); lbl_EXCITER_DRIVE_EIVH.setColour(juce::Label::textColourId,juce::Colour(0xffe8eaf0).withAlpha(0.6f)); addAndMakeVisible(lbl_EXCITER_DRIVE_EIVH);
    knob_EXCITER_MIX_EIVH.setSliderStyle(juce::Slider::RotaryVerticalDrag); knob_EXCITER_MIX_EIVH.setTextBoxStyle(juce::Slider::TextBoxBelow,false,112,16); knob_EXCITER_MIX_EIVH.setLookAndFeel(&lnf); knob_EXCITER_MIX_EIVH.setDoubleClickReturnValue(true,40.0f); addAndMakeVisible(knob_EXCITER_MIX_EIVH); lbl_EXCITER_MIX_EIVH.setText("EXCITER MIX",juce::dontSendNotification); lbl_EXCITER_MIX_EIVH.setJustificationType(juce::Justification::centred); lbl_EXCITER_MIX_EIVH.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),9.5f,juce::Font::bold)); lbl_EXCITER_MIX_EIVH.setColour(juce::Label::textColourId,juce::Colour(0xffe8eaf0).withAlpha(0.6f)); addAndMakeVisible(lbl_EXCITER_MIX_EIVH);
    knob_OUTPUT_GAIN.setSliderStyle(juce::Slider::RotaryVerticalDrag); knob_OUTPUT_GAIN.setTextBoxStyle(juce::Slider::TextBoxBelow,false,112,16); knob_OUTPUT_GAIN.setLookAndFeel(&lnf); knob_OUTPUT_GAIN.setDoubleClickReturnValue(true,0.0f); addAndMakeVisible(knob_OUTPUT_GAIN); lbl_OUTPUT_GAIN.setText("OUTPUT",juce::dontSendNotification); lbl_OUTPUT_GAIN.setJustificationType(juce::Justification::centred); lbl_OUTPUT_GAIN.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),9.5f,juce::Font::bold)); lbl_OUTPUT_GAIN.setColour(juce::Label::textColourId,juce::Colour(0xffe8eaf0).withAlpha(0.6f)); addAndMakeVisible(lbl_OUTPUT_GAIN);
    startTimerHz(30);
}
nnAudioProcessorEditor::~nnAudioProcessorEditor() { setLookAndFeel(nullptr); }
void nnAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff8e0606));
    g.setColour(juce::Colour(0xff0d1628)); g.fillRect(0,0,524,44);
    g.setColour(juce::Colour(0xff000000).withAlpha(0.2f)); g.fillRect(0,43,524,1);
    g.setColour(juce::Colour(0xffe8eaf0).withAlpha(0.4f)); g.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),11.0f,juce::Font::bold));
    g.drawText("H4",14,0,524-28,44,juce::Justification::centredLeft,false);
    g.setColour(juce::Colour(0xff000000)); g.setFont(juce::Font(juce::Font::getDefaultSansSerifFontName(),15.0f,juce::Font::bold));
    g.drawText("NN",14,0,524-28,44,juce::Justification::centredRight,false);
    { float vu=juce::jlimit(0.0f,1.0f,processorRef.vuLevel.load()*2.0f); float vuW=float(524-28)*vu; juce::ColourGradient grad(juce::Colour(0xff22d3a5),14.f,float(44-6),juce::Colour(0xffef4444),float(524-14),float(44-6),false); grad.addColour(0.7,juce::Colour(0xfffbbf24)); g.setGradientFill(grad); g.fillRoundedRectangle(14.f,float(44-7),vuW,4.f,2.f); }
}
void nnAudioProcessorEditor::resized() {
    knob_INPUT_GAIN.setBounds(24,60,112,86); lbl_INPUT_GAIN.setBounds(24,146,120,14);
    knob_EXCITER_FREQ_EIVH.setBounds(144,60,112,86); lbl_EXCITER_FREQ_EIVH.setBounds(144,146,120,14);
    knob_EXCITER_DRIVE_EIVH.setBounds(264,60,112,86); lbl_EXCITER_DRIVE_EIVH.setBounds(264,146,120,14);
    knob_EXCITER_MIX_EIVH.setBounds(24,168,112,86); lbl_EXCITER_MIX_EIVH.setBounds(24,254,120,14);
    knob_OUTPUT_GAIN.setBounds(384,60,112,86); lbl_OUTPUT_GAIN.setBounds(384,146,120,14);
}
void nnAudioProcessorEditor::timerCallback() { repaint(0,0,524,44); }

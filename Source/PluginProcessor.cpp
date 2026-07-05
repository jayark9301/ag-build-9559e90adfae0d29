#include "PluginProcessor.h"
#include "PluginEditor.h"
nnAudioProcessor::nnAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo()).withOutput("Output",juce::AudioChannelSet::stereo())),
      apvts(*this,nullptr,"Parameters",createParameterLayout()) {}
nnAudioProcessor::~nnAudioProcessor() {}
juce::AudioProcessorValueTreeState::ParameterLayout nnAudioProcessor::createParameterLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("INPUT_GAIN","Input Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("OUTPUT_GAIN","Output Gain",juce::NormalisableRange<float>(-24.0f,24.0f,0.01f),0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EXCITER_FREQ_EIVH","Exciter Freq",juce::NormalisableRange<float>(1000.0f,16000.0f,1.0f,0.5f),5000.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EXCITER_DRIVE_EIVH","Exciter Drive",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),40.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("EXCITER_MIX_EIVH","Exciter Mix",juce::NormalisableRange<float>(0.0f,100.0f,0.01f),40.0f));
    return layout;
}
void nnAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec;
    spec.sampleRate=(uint32_t)sampleRate; spec.maximumBlockSize=(uint32_t)samplesPerBlock; spec.numChannels=(uint32_t)getTotalNumOutputChannels();
    inputGainDsp.prepare(spec); inputGainDsp.setGainDecibels(0.0f);
    outputGainDsp.prepare(spec); outputGainDsp.setGainDecibels(0.0f);
    *excHp_EIVH.state=*juce::dsp::IIR::Coefficients<float>::makeHighPass(spec.sampleRate,5000.0f,0.707); excHp_EIVH.prepare(spec); excMix_EIVH.prepare(spec); excMix_EIVH.setWetMixProportion(0.4f);
}
void nnAudioProcessor::releaseResources() {}
bool nnAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
    return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo()&&l.getMainInputChannelSet()==juce::AudioChannelSet::stereo();
}
void nnAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    inputGainDsp.setGainDecibels(*apvts.getRawParameterValue("INPUT_GAIN")); inputGainDsp.process(context);
    { excMix_EIVH.pushDrySamples(block); *excHp_EIVH.state=*juce::dsp::IIR::Coefficients<float>::makeHighPass(currentSampleRate,juce::jmax(200.0f,(float)*apvts.getRawParameterValue("EXCITER_FREQ_EIVH")),0.707f); excHp_EIVH.process(context); float excDrv=*apvts.getRawParameterValue("EXCITER_DRIVE_EIVH")/100.0f*3.0f+1.0f; for(int ch=0;ch<buffer.getNumChannels();++ch){auto*d=buffer.getWritePointer(ch);for(int i=0;i<buffer.getNumSamples();++i){d[i]=d[i]-std::tanh(d[i]*excDrv)/excDrv;}} excMix_EIVH.setWetMixProportion(*apvts.getRawParameterValue("EXCITER_MIX_EIVH")/100.0f); excMix_EIVH.mixWetSamples(block); }
    outputGainDsp.setGainDecibels(*apvts.getRawParameterValue("OUTPUT_GAIN")); outputGainDsp.process(context);
    { float _vr=0.0f; int _vc=buffer.getNumChannels(),_vs=buffer.getNumSamples(); for(int _c=0;_c<_vc;++_c){auto*_p=buffer.getReadPointer(_c);for(int _i=0;_i<_vs;++_i)_vr+=_p[_i]*_p[_i];} vuLevel=std::sqrt(_vr/float(_vc*_vs+1)); }
}
void nnAudioProcessor::getStateInformation(juce::MemoryBlock& d) {
    auto s=apvts.copyState(); std::unique_ptr<juce::XmlElement> xml(s.createXml()); copyXmlToBinary(*xml,d);
}
void nnAudioProcessor::setStateInformation(const void* d,int sz) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(d,sz));
    if(xml&&xml->hasTagName(apvts.state.getType())) apvts.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* nnAudioProcessor::createEditor() { return new nnAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new nnAudioProcessor(); }

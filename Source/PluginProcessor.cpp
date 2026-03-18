#include "PluginProcessor.h"
#include "PluginEditor.h"

XOstinatoProcessor::XOstinatoProcessor()
    : AudioProcessor (BusesProperties()
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "XOstinato", createLayout())
{
}

XOstinatoProcessor::~XOstinatoProcessor() {}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout XOstinatoProcessor::createLayout()
{
    return xostinato::OstinatoEngine::createParameterLayout();
}

//==============================================================================
void XOstinatoProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    engine.prepare (sampleRate, samplesPerBlock);
}

void XOstinatoProcessor::releaseResources()
{
    engine.releaseResources();
}

bool XOstinatoProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

void XOstinatoProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                        juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    engine.renderBlock (buffer, midiMessages);
}

//==============================================================================
juce::AudioProcessorEditor* XOstinatoProcessor::createEditor()
{
    return new XOstinatoEditor (*this);
}

//==============================================================================
void XOstinatoProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void XOstinatoProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new XOstinatoProcessor();
}

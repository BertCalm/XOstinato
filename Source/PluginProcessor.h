#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "DSP/OstinatoEngine.h"

// =============================================================================
// XOstinatoProcessor — JUCE AudioProcessor wrapper
// Engine: Ostinato (Communal drum circle synth)
// Accent: Firelight Orange #E8701A
// Param prefix: osti_
// =============================================================================

class XOstinatoProcessor : public juce::AudioProcessor
{
public:
    XOstinatoProcessor();
    ~XOstinatoProcessor() override;

    //--------------------------------------------------------------------------
    // AudioProcessor interface
    //--------------------------------------------------------------------------
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //--------------------------------------------------------------------------
    // Editor
    //--------------------------------------------------------------------------
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    //--------------------------------------------------------------------------
    // Metadata
    //--------------------------------------------------------------------------
    const juce::String getName() const override { return "XOstinato"; }

    bool   acceptsMidi()               const override { return true; }
    bool   producesMidi()              const override { return false; }
    bool   isMidiEffect()              const override { return false; }
    double getTailLengthSeconds()      const override { return 2.0; }

    //--------------------------------------------------------------------------
    // Programs
    //--------------------------------------------------------------------------
    int  getNumPrograms()                            override { return 1; }
    int  getCurrentProgram()                         override { return 0; }
    void setCurrentProgram (int)                     override {}
    const juce::String getProgramName (int)          override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    //--------------------------------------------------------------------------
    // State
    //--------------------------------------------------------------------------
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //--------------------------------------------------------------------------
    // APVTS
    //--------------------------------------------------------------------------
    juce::AudioProcessorValueTreeState apvts;

private:
    xostinato::OstinatoEngine engine;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (XOstinatoProcessor)
};

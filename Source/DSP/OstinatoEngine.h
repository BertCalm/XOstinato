#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>

// =============================================================================
// OstinatoEngine — Communal drum circle synth
//
// Identity : Firelight Orange #E8701A
// Param prefix : osti_
// Engine ID : Ostinato
//
// DSP implementation: Opus session pending
//
// Design pillars:
//   - Layered rhythmic voices modeled on communal percussion traditions
//   - Shared resonant body — voices couple through a common acoustic space
//   - FIRE macro: density of attack transients (sparse → dense)
//   - CIRCLE macro: spread of voices around a virtual pit (mono → wide)
//   - SMOKE macro: body resonance / tail sustain character
//   - PULSE macro: global swing / groove quantization depth
//
// Parameter prefix: osti_
// Example params: osti_fireMacro, osti_circleMacro, osti_smokeMacro,
//                 osti_pulseMacro, osti_bodyDecay, osti_pitchRoot
// =============================================================================

namespace xostinato {

class OstinatoEngine
{
public:
    OstinatoEngine() = default;
    ~OstinatoEngine() = default;

    //--------------------------------------------------------------------------
    // Identity
    //--------------------------------------------------------------------------
    static const char* getEngineId() noexcept { return "Ostinato"; }
    static const char* getParamPrefix() noexcept { return "osti_"; }
    static const char* getAccentColor() noexcept { return "#E8701A"; }  // Firelight Orange

    //--------------------------------------------------------------------------
    // Lifecycle (stubs — Opus DSP session pending)
    //--------------------------------------------------------------------------
    void prepare (double sampleRate, int maxBlockSize)
    {
        currentSampleRate = sampleRate;
        currentBlockSize  = maxBlockSize;
        // TODO: initialize voices, resonant body filter, envelope generators
    }

    void releaseResources()
    {
        // TODO: free voice resources
    }

    void reset()
    {
        // TODO: reset all envelope/filter/oscillator state
    }

    //--------------------------------------------------------------------------
    // Render (stub)
    //--------------------------------------------------------------------------
    void renderBlock (juce::AudioBuffer<float>& buffer,
                      juce::MidiBuffer& midiMessages)
    {
        // TODO: process MIDI events, advance rhythmic voices, apply body resonance
        buffer.clear();
        juce::ignoreUnused (midiMessages);
    }

    //--------------------------------------------------------------------------
    // Parameter layout (stub — returns empty layout until Opus session)
    //--------------------------------------------------------------------------
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        // TODO: add osti_ prefixed parameters
        // e.g. osti_fireMacro, osti_circleMacro, osti_smokeMacro, osti_pulseMacro
        //      osti_bodyDecay, osti_pitchRoot, osti_velocity, osti_swingDepth
        return layout;
    }

private:
    double currentSampleRate = 44100.0;
    int    currentBlockSize  = 512;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OstinatoEngine)
};

} // namespace xostinato

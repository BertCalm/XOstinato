#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// =============================================================================
// XOstinatoEditor — stub editor
// Accent: Firelight Orange #E8701A
// Full Gallery Model UI: Opus session pending
// =============================================================================

class XOstinatoEditor : public juce::AudioProcessorEditor
{
public:
    explicit XOstinatoEditor (XOstinatoProcessor& p);
    ~XOstinatoEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    XOstinatoProcessor& processorRef;

    // Accent color: Firelight Orange #E8701A
    static constexpr uint32_t kAccentColor = 0xFFE8701A;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (XOstinatoEditor)
};

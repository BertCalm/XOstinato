#include "PluginEditor.h"

XOstinatoEditor::XOstinatoEditor (XOstinatoProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (800, 500);
}

XOstinatoEditor::~XOstinatoEditor() {}

void XOstinatoEditor::paint (juce::Graphics& g)
{
    // Gallery Model shell — warm white background, Firelight Orange accent
    g.fillAll (juce::Colour (0xFFF8F6F3));

    // Accent bar
    g.setColour (juce::Colour (kAccentColor));
    g.fillRect (0, 0, getWidth(), 6);

    // Engine name
    g.setColour (juce::Colour (kAccentColor));
    g.setFont (juce::Font ("Space Grotesk", 28.0f, juce::Font::bold));
    g.drawText ("XOstinato", getLocalBounds().reduced (32), juce::Justification::centred, false);

    // Stub label
    g.setColour (juce::Colours::grey);
    g.setFont (14.0f);
    g.drawText ("Communal Drum Circle  |  DSP: Opus session pending",
                getLocalBounds().reduced (32).translated (0, 40),
                juce::Justification::centred, false);
}

void XOstinatoEditor::resized() {}

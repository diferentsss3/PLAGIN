#pragma once
#include <JuceHeader.h>

class LyricEngine
{
public:
    enum class Mode { Local, Hybrid };
    struct Result { juce::String text; juce::String tag; };

    void setMode(Mode newMode) { mode = newMode; }
    Mode getMode() const { return mode; }

    // Local baseline is available without an account or network.
    // Hybrid mode is intentionally staged: cloud requests will be routed
    // through the companion backend so API credentials never live in the VST.
    juce::Array<Result> generate(const juce::String& line,
                                 const juce::String& style,
                                 const juce::String& language) const;

private:
    Mode mode = Mode::Hybrid;
};

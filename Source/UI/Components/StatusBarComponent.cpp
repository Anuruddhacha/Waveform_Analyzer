#include "StatusBarComponent.h"

namespace forge
{
    void StatusBarComponent::setSnapshot (const AnalysisSnapshot& newSnapshot)
    {
        snapshot = newSnapshot;
        repaint();
    }

    void StatusBarComponent::paint (juce::Graphics& g)
    {
        g.fillAll (juce::Colour (0xff2a2a2a));

        juce::String status;
        status << juce::String (snapshot.sampleRate, 0) << " Hz"
               << "  |  Block " << snapshot.blockSize
               << "  |  Peak " << juce::String (snapshot.peakDb, 1) << " dB"
               << "  |  RMS " << juce::String (snapshot.rmsDb, 1) << " dB";

        if (snapshot.isRecording)
            status << "  |  REC " << juce::String (snapshot.recordSeconds, 1) << " s";

        if (snapshot.isFrozen)
            status << "  |  FROZEN";

        g.setColour (juce::Colour (0xff888888));
        g.setFont (juce::FontOptions (13.0f));
        g.drawText (status, getLocalBounds().reduced (10, 4), juce::Justification::centredLeft);
    }
}

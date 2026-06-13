#include "LevelMeterComponent.h"

namespace forge
{
    void LevelMeterComponent::setSnapshot (const AnalysisSnapshot& newSnapshot)
    {
        snapshot = newSnapshot;
        repaint();
    }

    void LevelMeterComponent::paint (juce::Graphics& g)
    {
        auto area = getLocalBounds();
        g.setColour (juce::Colour (0xff252525));
        g.fillRect (area);
        g.setColour (juce::Colour (0xff444444));
        g.drawRect (area);

        const auto drawMeter = [&g, area] (float levelDb, float xOffset, const juce::String& name, juce::Colour colour)
        {
            auto meterArea = juce::Rectangle<float> (area.getX() + xOffset,
                                                     (float) area.getY() + 8.0f,
                                                     24.0f,
                                                     (float) area.getHeight() - 36.0f);

            g.setColour (juce::Colour (0xff1a1a1a));
            g.fillRect (meterArea);

            const float normalised = juce::jlimit (0.0f, 1.0f, (levelDb + 60.0f) / 60.0f);
            auto filledArea = meterArea.removeFromBottom (meterArea.getHeight() * normalised);
            g.setColour (colour);
            g.fillRect (filledArea);

            g.setColour (juce::Colour (0xffaaaaaa));
            g.setFont (juce::FontOptions (10.0f));
            g.drawText (name, (int) (area.getX() + xOffset - 4), area.getBottom() - 24, 32, 12, juce::Justification::centred);
            g.drawText (juce::String (levelDb, 1), (int) (area.getX() + xOffset - 8), area.getBottom() - 12, 40, 12, juce::Justification::centred);
        };

        drawMeter (snapshot.displayPeakDb, 10.0f, "PK", juce::Colour (0xffff4444));
        drawMeter (snapshot.rmsDb, 38.0f, "RMS", juce::Colour (0xff44cc88));
    }
}

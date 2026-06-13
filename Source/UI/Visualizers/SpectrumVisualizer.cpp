#include "SpectrumVisualizer.h"
#include "UI/Drawing/SpectrumMapper.h"

namespace forge
{
    SpectrumVisualizer::SpectrumVisualizer (DisplaySettings& settings)
        : displaySettings (settings)
    {
    }

    void SpectrumVisualizer::paint (juce::Graphics& g)
    {
        auto area = getLocalBounds();
        g.fillAll (juce::Colour (0xff303030));
        drawGrid (g, area, true, displaySettings.spectrumScale);

        g.setFont (juce::FontOptions (12.0f));
        g.setColour (juce::Colour (0xffe0e0e0));
        g.drawText (getName(), area.reduced (6), juce::Justification::topLeft);

        constexpr int bars = 128;
        const float barWidth = (float) area.getWidth() / (float) bars;

        for (int i = 0; i < bars; ++i)
        {
            const float magnitude = SpectrumMapper::getBarMagnitude (i, bars, snapshot.spectrum,
                                                                     snapshot.sampleRate,
                                                                     displaySettings.spectrumScale);
            const float barHeight = magnitude * (float) (area.getHeight() - 18);

            g.setColour (juce::Colour (0xffff6a00).withAlpha (0.85f));
            g.fillRect (area.getX() + i * (int) barWidth,
                        area.getBottom() - 14 - (int) barHeight,
                        (int) barWidth - 2,
                        (int) barHeight);

            const float peak = SpectrumMapper::getBarMagnitude (i, bars, snapshot.peakHold,
                                                                snapshot.sampleRate,
                                                                displaySettings.spectrumScale);
            const float peakY = (float) area.getBottom() - 14.0f - peak * (float) (area.getHeight() - 18);
            g.setColour (juce::Colours::white.withAlpha (0.7f));
            g.drawHorizontalLine ((int) peakY,
                                  area.getX() + i * barWidth,
                                  area.getX() + (i + 1) * barWidth - 2.0f);
        }
    }
}

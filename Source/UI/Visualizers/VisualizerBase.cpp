#include "VisualizerBase.h"
#include "UI/Drawing/SpectrumMapper.h"
#include <cmath>

namespace forge
{
    void VisualizerBase::setSnapshot (const AnalysisSnapshot& newSnapshot)
    {
        snapshot = newSnapshot;
        repaint();
    }

    void VisualizerBase::drawGrid (juce::Graphics& g,
                                   juce::Rectangle<int> area,
                                   bool drawFrequencyLabels,
                                   SpectrumScale scale) const
    {
        g.setColour (juce::Colour (0xff2f2f2f));

        for (int i = 1; i < 4; ++i)
        {
            const float y = (float) area.getY() + (float) area.getHeight() * (float) i / 4.0f;
            g.drawHorizontalLine ((int) y, (float) area.getX(), (float) area.getRight());
        }

        for (int i = 1; i < 8; ++i)
        {
            const float x = (float) area.getX() + (float) area.getWidth() * (float) i / 8.0f;
            g.drawVerticalLine ((int) x, (float) area.getY(), (float) area.getBottom());
        }

        if (drawFrequencyLabels && scale == SpectrumScale::logarithmic)
        {
            g.setColour (juce::Colour (0xff666666));
            g.setFont (juce::FontOptions (11.0f));

            for (float freq : { 100.0f, 1000.0f, 10000.0f })
            {
                const float minFreq = 20.0f;
                const float maxFreq = (float) (snapshot.sampleRate * 0.5);
                const float t = std::log10 (freq / minFreq) / std::log10 (maxFreq / minFreq);
                const float x = (float) area.getX() + t * (float) area.getWidth();
                g.drawVerticalLine ((int) x, (float) area.getBottom() - 12.0f, (float) area.getBottom());
                g.drawText (freq >= 1000.0f ? juce::String (freq / 1000.0f, 0) + "k"
                                             : juce::String ((int) freq),
                            (int) x + 2, area.getBottom() - 12, 40, 12,
                            juce::Justification::left);
            }
        }
    }

    juce::Colour VisualizerBase::magnitudeToColour (float magnitude)
    {
        const float clamped = juce::jlimit (0.0f, 1.0f, magnitude);
        return juce::Colour::fromFloatRGBA (0.15f + clamped * 0.85f,
                                            0.08f + clamped * 0.45f,
                                            0.02f,
                                            1.0f);
    }
}

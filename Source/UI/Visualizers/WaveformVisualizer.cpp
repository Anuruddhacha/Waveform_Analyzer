#include "WaveformVisualizer.h"

namespace forge
{
    void WaveformVisualizer::paint (juce::Graphics& g)
    {
        auto area = getLocalBounds();
        g.fillAll (juce::Colour (0xff303030));
        drawGrid (g, area, false, SpectrumScale::linear);

        g.setColour (juce::Colour (0xffe0e0e0));
        g.setFont (juce::FontOptions (12.0f));
        g.drawText (getName(), area.reduced (6), juce::Justification::topLeft);

        if (snapshot.waveform.empty())
            return;

        juce::Path wave;
        const float midY = (float) area.getCentreY();
        wave.startNewSubPath ((float) area.getX(), midY);

        for (size_t i = 0; i < snapshot.waveform.size(); ++i)
        {
            const float x = juce::jmap ((float) i, 0.0f, (float) snapshot.waveform.size(),
                                        (float) area.getX(), (float) area.getRight());
            const float y = midY - snapshot.waveform[i] * (float) area.getHeight() * 0.35f;
            wave.lineTo (x, y);
        }

        g.strokePath (wave, juce::PathStrokeType (1.5f));
    }
}

#include "SpectrogramVisualizer.h"
#include "UI/Drawing/SpectrumMapper.h"
#include "Core/AnalysisConstants.h"

namespace forge
{
    SpectrogramVisualizer::SpectrogramVisualizer (DisplaySettings& settings)
        : displaySettings (settings)
    {
    }

    void SpectrogramVisualizer::paint (juce::Graphics& g)
    {
        auto area = getLocalBounds();
        g.fillAll (juce::Colour (0xff101010));
        drawGrid (g, area, true, displaySettings.spectrumScale);

        g.setFont (juce::FontOptions (12.0f));
        g.setColour (juce::Colour (0xffe0e0e0));
        g.drawText (getName(), area.reduced (6), juce::Justification::topLeft);

        if (snapshot.spectrogramRowCount <= 0)
            return;

        const float rowHeight = (float) area.getHeight() / (float) spectrogramHistory;
        constexpr int columns = 128;

        for (int row = 0; row < snapshot.spectrogramRowCount; ++row)
        {
            const auto& spectrumRow = snapshot.spectrogramRows[(size_t) row];
            const float y = (float) area.getBottom() - (float) (row + 1) * rowHeight;

            for (int col = 0; col < columns; ++col)
            {
                const float magnitude = SpectrumMapper::getBarMagnitude (col, columns, spectrumRow,
                                                                         snapshot.sampleRate,
                                                                         displaySettings.spectrumScale);
                g.setColour (magnitudeToColour (magnitude));

                g.fillRect (area.getX() + (int) ((float) col / (float) columns * (float) area.getWidth()),
                            (int) y,
                            juce::jmax (1, (int) std::ceil ((float) area.getWidth() / (float) columns)),
                            juce::jmax (1, (int) std::ceil (rowHeight)));
            }
        }
    }
}

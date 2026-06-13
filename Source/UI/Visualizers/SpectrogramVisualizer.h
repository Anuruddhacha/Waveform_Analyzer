#pragma once
#include "VisualizerBase.h"

namespace forge
{
    class SpectrogramVisualizer : public VisualizerBase
    {
    public:
        explicit SpectrogramVisualizer (DisplaySettings& displaySettings);

        juce::String getName() const override { return "Spectrogram"; }
        void paint (juce::Graphics& g) override;

    private:
        DisplaySettings& displaySettings;
    };
}

#pragma once
#include "VisualizerBase.h"

namespace forge
{
    class SpectrumVisualizer : public VisualizerBase
    {
    public:
        explicit SpectrumVisualizer (DisplaySettings& displaySettings);

        juce::String getName() const override { return "Spectrum"; }
        void paint (juce::Graphics& g) override;

    private:
        DisplaySettings& displaySettings;
    };
}

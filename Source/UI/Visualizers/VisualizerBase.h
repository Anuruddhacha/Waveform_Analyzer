#pragma once
#include "Core/AppSettings.h"
#include "IVisualizer.h"

namespace forge
{
    class VisualizerBase : public juce::Component, public IVisualizer
    {
    public:
        void setSnapshot (const AnalysisSnapshot& snapshot) override;

    protected:
        AnalysisSnapshot snapshot;

        void drawGrid (juce::Graphics& g,
                       juce::Rectangle<int> area,
                       bool drawFrequencyLabels,
                       SpectrumScale scale) const;

        static juce::Colour magnitudeToColour (float magnitude);
    };
}

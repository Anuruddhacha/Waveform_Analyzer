#pragma once
#include "VisualizerBase.h"

namespace forge
{
    class WaveformVisualizer : public VisualizerBase
    {
    public:
        juce::String getName() const override { return "Waveform"; }
        void paint (juce::Graphics& g) override;
    };
}

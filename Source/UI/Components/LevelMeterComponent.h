#pragma once
#include "Core/AnalysisSnapshot.h"
#include <JuceHeader.h>

namespace forge
{
    class LevelMeterComponent : public juce::Component
    {
    public:
        void setSnapshot (const AnalysisSnapshot& snapshot);

        void paint (juce::Graphics& g) override;

    private:
        AnalysisSnapshot snapshot;
    };
}

#pragma once
#include "Core/AnalysisSnapshot.h"
#include <JuceHeader.h>

namespace forge
{
    class IVisualizer
    {
    public:
        virtual ~IVisualizer() = default;

        virtual juce::String getName() const = 0;
        virtual void setSnapshot (const AnalysisSnapshot& snapshot) = 0;
    };
}

#pragma once
#include <cmath>
#include <juce_core/juce_core.h>

namespace forge
{
    inline float sampleToDb (float sample)
    {
        return 20.0f * std::log10 (juce::jmax (sample, 1.0e-6f));
    }
}

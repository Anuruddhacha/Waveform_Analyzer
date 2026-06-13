#pragma once
#include "Core/AnalysisConstants.h"
#include "Core/AppSettings.h"
#include <array>

namespace forge
{
    class SpectrumMapper
    {
    public:
        static float getBarMagnitude (int barIndex,
                                      int numBars,
                                      const std::array<float, fftBinCount>& spectrum,
                                      double sampleRate,
                                      SpectrumScale scale);
    };
}

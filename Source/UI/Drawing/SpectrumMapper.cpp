#include "SpectrumMapper.h"
#include <JuceHeader.h>
#include <cmath>

namespace forge
{
    float SpectrumMapper::getBarMagnitude (int barIndex,
                                           int numBars,
                                           const std::array<float, fftBinCount>& spectrum,
                                           double sampleRate,
                                           SpectrumScale scale)
    {
        if (scale == SpectrumScale::linear)
        {
            const int index = juce::jmap (barIndex, 0, numBars - 1, 0, fftBinCount - 1);
            return spectrum[(size_t) index];
        }

        const float minFreq = 20.0f;
        const float maxFreq = (float) (sampleRate * 0.5);
        const float t0 = (float) barIndex / (float) numBars;
        const float t1 = (float) (barIndex + 1) / (float) numBars;
        const float f0 = minFreq * std::pow (maxFreq / minFreq, t0);
        const float f1 = minFreq * std::pow (maxFreq / minFreq, t1);

        const int bin0 = juce::jlimit (0, fftBinCount - 1,
                                       (int) std::floor (f0 * (float) fftSize / (float) sampleRate));
        const int bin1 = juce::jlimit (bin0 + 1, fftBinCount,
                                       (int) std::ceil (f1 * (float) fftSize / (float) sampleRate));

        float peak = 0.0f;

        for (int bin = bin0; bin < bin1; ++bin)
            peak = juce::jmax (peak, spectrum[(size_t) bin]);

        return peak;
    }
}

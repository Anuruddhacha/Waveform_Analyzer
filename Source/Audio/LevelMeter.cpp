#include "LevelMeter.h"

namespace forge
{
    void LevelMeter::processBlock (const float* samples, int numSamples)
    {
        float blockPeak = 0.0f;
        float sumSquares = 0.0f;

        for (int i = 0; i < numSamples; ++i)
        {
            blockPeak = juce::jmax (blockPeak, std::abs (samples[i]));
            sumSquares += samples[i] * samples[i];
        }

        peakLevel.store (blockPeak);
        rmsLevel.store (std::sqrt (sumSquares / (float) juce::jmax (1, numSamples)));
    }

    void LevelMeter::updateBallisticPeak()
    {
        displayPeakDb = juce::jmax (getPeakDb(), displayPeakDb - 2.5f);
    }
}

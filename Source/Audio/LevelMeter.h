#pragma once
#include "Core/AudioUtils.h"
#include <atomic>

namespace forge
{
    class LevelMeter
    {
    public:
        void processBlock (const float* samples, int numSamples);
        void updateBallisticPeak();

        float getPeak() const noexcept       { return peakLevel.load(); }
        float getRms() const noexcept        { return rmsLevel.load(); }
        float getDisplayPeakDb() const       { return displayPeakDb; }

        float getPeakDb() const              { return sampleToDb (peakLevel.load()); }
        float getRmsDb() const               { return sampleToDb (rmsLevel.load()); }

    private:
        std::atomic<float> peakLevel { 0.0f };
        std::atomic<float> rmsLevel  { 0.0f };
        float displayPeakDb = -100.0f;
    };
}

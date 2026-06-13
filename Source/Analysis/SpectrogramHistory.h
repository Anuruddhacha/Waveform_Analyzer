#pragma once
#include "Core/AnalysisConstants.h"
#include "FftAnalyzer.h"
#include <mutex>
#include <vector>

namespace forge
{
    class SpectrogramHistory
    {
    public:
        SpectrogramHistory();

        void reset();
        void pushRow (const std::array<float, fftBinCount>& row);

        void copyToSnapshot (std::vector<std::array<float, fftBinCount>>& rows, int& rowCount) const;

    private:
        std::vector<std::array<float, fftBinCount>> rows;
        int writeIndex = 0;
        int rowCount   = 0;
        mutable std::mutex mutex;
    };
}

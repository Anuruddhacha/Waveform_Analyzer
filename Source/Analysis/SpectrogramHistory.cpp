#include "SpectrogramHistory.h"

namespace forge
{
    SpectrogramHistory::SpectrogramHistory()
    {
        rows.assign ((size_t) spectrogramHistory, {});
    }

    void SpectrogramHistory::reset()
    {
        std::lock_guard<std::mutex> lock (mutex);

        for (auto& row : rows)
            row.fill (0.0f);

        writeIndex = 0;
        rowCount = 0;
    }

    void SpectrogramHistory::pushRow (const std::array<float, fftBinCount>& row)
    {
        std::lock_guard<std::mutex> lock (mutex);
        rows[(size_t) writeIndex] = row;
        writeIndex = (writeIndex + 1) % spectrogramHistory;
        rowCount = juce::jmin (rowCount + 1, spectrogramHistory);
    }

    void SpectrogramHistory::copyToSnapshot (std::vector<std::array<float, fftBinCount>>& outRows,
                                             int& outRowCount) const
    {
        std::lock_guard<std::mutex> lock (mutex);

        outRows.clear();
        outRowCount = rowCount;

        if (rowCount <= 0)
            return;

        outRows.reserve ((size_t) rowCount);

        for (int row = 0; row < rowCount; ++row)
        {
            const int index = (writeIndex - rowCount + row + spectrogramHistory) % spectrogramHistory;
            outRows.push_back (rows[(size_t) index]);
        }
    }
}

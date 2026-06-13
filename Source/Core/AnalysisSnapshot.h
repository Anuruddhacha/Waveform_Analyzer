#pragma once
#include "AnalysisConstants.h"
#include <array>
#include <vector>

namespace forge
{
    struct AnalysisSnapshot
    {
        std::vector<float> waveform;
        std::array<float, fftBinCount> spectrum {};
        std::array<float, fftBinCount> peakHold {};
        std::vector<std::array<float, fftBinCount>> spectrogramRows;
        int spectrogramRowCount = 0;

        double sampleRate     = 44100.0;
        float peakDb          = -100.0f;
        float rmsDb           = -100.0f;
        float displayPeakDb   = -100.0f;
        bool isRecording      = false;
        bool isFrozen         = false;
        double recordSeconds  = 0.0;
        int blockSize         = 512;
    };
}

#pragma once
#include "Core/AnalysisConstants.h"
#include <JuceHeader.h>
#include <array>
#include <mutex>

namespace forge
{
    struct SpectrumFrame
    {
        std::array<float, fftBinCount> raw {};
        std::array<float, fftBinCount> smoothed {};
        std::array<float, fftBinCount> peakHold {};
    };

    class FftAnalyzer
    {
    public:
        FftAnalyzer();

        void pushSample (float sample);
        bool processPending (SpectrumFrame& output);

        void reset();

    private:
        juce::dsp::FFT fft;
        juce::dsp::WindowingFunction<float> window;

        std::array<float, fftSize> fifo {};
        std::array<float, fftSize> inputPending {};
        std::array<float, fftSize * 2> workBuffer {};

        std::array<float, fftBinCount> smoothedSpectrum {};
        std::array<float, fftBinCount> peakHoldSpectrum {};

        int fifoIndex = 0;
        bool pendingReady = false;
        std::mutex mutex;
    };
}

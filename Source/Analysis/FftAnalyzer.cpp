#include "FftAnalyzer.h"

namespace forge
{
    FftAnalyzer::FftAnalyzer()
        : fft (fftOrder),
          window (fftSize, juce::dsp::WindowingFunction<float>::hann)
    {
    }

    void FftAnalyzer::reset()
    {
        std::lock_guard<std::mutex> lock (mutex);
        fifo.fill (0.0f);
        fifoIndex = 0;
        pendingReady = false;
        smoothedSpectrum.fill (0.0f);
        peakHoldSpectrum.fill (0.0f);
    }

    void FftAnalyzer::pushSample (float sample)
    {
        fifo[(size_t) fifoIndex++] = sample;

        if (fifoIndex == fftSize)
        {
            std::lock_guard<std::mutex> lock (mutex);
            std::copy (fifo.begin(), fifo.end(), inputPending.begin());
            pendingReady = true;
            fifoIndex = 0;
        }
    }

    bool FftAnalyzer::processPending (SpectrumFrame& output)
    {
        {
            std::lock_guard<std::mutex> lock (mutex);

            if (! pendingReady)
                return false;

            std::copy (inputPending.begin(), inputPending.end(), workBuffer.begin());
            pendingReady = false;
        }

        window.multiplyWithWindowingTable (workBuffer.data(), fftSize);
        fft.performFrequencyOnlyForwardTransform (workBuffer.data());

        const auto maxVal = juce::FloatVectorOperations::findMinAndMax (workBuffer.data(), fftBinCount);
        const float maxMagnitude = juce::jmax (maxVal.getEnd(), 1.0e-6f);

        for (int i = 0; i < fftBinCount; ++i)
        {
            const float normalised = juce::jmap (workBuffer[(size_t) i],
                                                  0.0f,
                                                  maxMagnitude,
                                                  0.0f,
                                                  1.0f);

            output.raw[(size_t) i] = normalised;
            smoothedSpectrum[(size_t) i] = juce::jmax (normalised, smoothedSpectrum[(size_t) i] * 0.88f);
            peakHoldSpectrum[(size_t) i] = juce::jmax (normalised, peakHoldSpectrum[(size_t) i] * 0.992f);
        }

        output.smoothed = smoothedSpectrum;
        output.peakHold = peakHoldSpectrum;
        return true;
    }
}

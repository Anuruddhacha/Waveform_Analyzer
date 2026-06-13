#pragma once
#include <atomic>

namespace forge
{
    enum class ViewMode { split, waveform, spectrum, spectrogram };
    enum class SpectrumScale { linear, logarithmic };

    struct AudioSettings
    {
        std::atomic<float> gain           { 1.0f };
        std::atomic<float> gateThreshold  { 0.0f };
        std::atomic<bool> freezeDisplay   { false };
    };

    struct DisplaySettings
    {
        ViewMode viewMode             = ViewMode::split;
        SpectrumScale spectrumScale   = SpectrumScale::logarithmic;
    };
}

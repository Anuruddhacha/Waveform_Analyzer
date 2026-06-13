#pragma once
#include "Core/AnalysisSnapshot.h"
#include "FftAnalyzer.h"
#include "SpectrogramHistory.h"

namespace forge
{
    class WaveformRingBuffer;
    class LevelMeter;
    class AudioRecorder;

    class AnalysisEngine
    {
    public:
        AnalysisEngine (FftAnalyzer& fftAnalyzer, SpectrogramHistory& spectrogramHistory);

        bool tick (SpectrumFrame& latestFrame);

        AnalysisSnapshot buildSnapshot (const WaveformRingBuffer& waveform,
                                        const LevelMeter& levelMeter,
                                        const AudioRecorder& recorder,
                                        double sampleRate,
                                        int blockSize,
                                        bool isFrozen) const;

    private:
        FftAnalyzer& fftAnalyzer;
        SpectrogramHistory& spectrogramHistory;

        SpectrumFrame lastFrame {};
        bool hasFrame = false;
    };
}

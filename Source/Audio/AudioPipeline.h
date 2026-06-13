#pragma once
#include "Core/AppSettings.h"
#include "AudioRecorder.h"
#include "LevelMeter.h"
#include "WaveformRingBuffer.h"

namespace forge
{
    class FftAnalyzer;

    class AudioPipeline
    {
    public:
        AudioPipeline (WaveformRingBuffer& waveform,
                       FftAnalyzer& fftAnalyzer,
                       LevelMeter& levelMeter,
                       AudioRecorder& recorder,
                       const AudioSettings& settings);

        void processBlock (const juce::AudioSourceChannelInfo& bufferToFill);

    private:
        WaveformRingBuffer& waveform;
        FftAnalyzer& fftAnalyzer;
        LevelMeter& levelMeter;
        AudioRecorder& recorder;
        const AudioSettings& settings;
    };
}

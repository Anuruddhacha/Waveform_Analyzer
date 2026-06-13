#pragma once
#include <JuceHeader.h>
#include <atomic>

namespace forge
{
    class AudioRecorder
    {
    public:
        bool start (double sampleRate);
        void stop();

        void writeBlock (const float* samples, int numSamples);

        bool isRecording() const noexcept              { return recording.load(); }
        juce::int64 getRecordedSampleCount() const     { return recordedSamples.load(); }

    private:
        juce::CriticalSection lock;
        std::unique_ptr<juce::AudioFormatWriter> writer;
        juce::File outputFile;
        std::atomic<bool> recording { false };
        std::atomic<juce::int64> recordedSamples { 0 };
    };
}

#include "AudioRecorder.h"

namespace forge
{
    bool AudioRecorder::start (double sampleRate)
    {
        const juce::ScopedLock scopedLock (lock);

        if (writer != nullptr)
            return false;

        auto dir = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                       .getChildFile ("ForgeScope");

        dir.createDirectory();
        outputFile = dir.getNonexistentChildFile ("capture_", ".wav");

        if (auto stream = std::unique_ptr<juce::FileOutputStream> (outputFile.createOutputStream()))
        {
            juce::WavAudioFormat wavFormat;

            if (auto* newWriter = wavFormat.createWriterFor (stream.get(),
                                                               sampleRate,
                                                               1,
                                                               16,
                                                               {},
                                                               0))
            {
                stream.release();
                writer.reset (newWriter);
                recordedSamples.store (0);
                recording.store (true);
                return true;
            }
        }

        return false;
    }

    void AudioRecorder::stop()
    {
        const juce::ScopedLock scopedLock (lock);
        writer.reset();
        recording.store (false);
    }

    void AudioRecorder::writeBlock (const float* samples, int numSamples)
    {
        if (! recording.load())
            return;

        const juce::ScopedLock scopedLock (lock);

        if (writer == nullptr)
            return;

        const float* channels[] = { samples };
        writer->writeFromFloatArrays (channels, 1, numSamples);
        recordedSamples.fetch_add (numSamples);
    }
}

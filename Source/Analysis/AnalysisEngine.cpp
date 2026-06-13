#include "AnalysisEngine.h"
#include "Audio/AudioRecorder.h"
#include "Audio/LevelMeter.h"
#include "Audio/WaveformRingBuffer.h"
#include "Core/AudioUtils.h"

namespace forge
{
    AnalysisEngine::AnalysisEngine (FftAnalyzer& fft, SpectrogramHistory& history)
        : fftAnalyzer (fft),
          spectrogramHistory (history)
    {
    }

    bool AnalysisEngine::tick (SpectrumFrame& latestFrame)
    {
        if (fftAnalyzer.processPending (latestFrame))
        {
            lastFrame = latestFrame;
            hasFrame = true;
            spectrogramHistory.pushRow (latestFrame.raw);
            return true;
        }

        return false;
    }

    AnalysisSnapshot AnalysisEngine::buildSnapshot (const WaveformRingBuffer& waveform,
                                                    const LevelMeter& levelMeter,
                                                    const AudioRecorder& recorder,
                                                    double sampleRate,
                                                    int blockSize,
                                                    bool isFrozen) const
    {
        AnalysisSnapshot snapshot;
        snapshot.waveform = waveform.copyChronological();
        snapshot.sampleRate = sampleRate;
        snapshot.blockSize = blockSize;
        snapshot.peakDb = levelMeter.getPeakDb();
        snapshot.rmsDb = levelMeter.getRmsDb();
        snapshot.displayPeakDb = levelMeter.getDisplayPeakDb();
        snapshot.isRecording = recorder.isRecording();
        snapshot.isFrozen = isFrozen;
        snapshot.recordSeconds = (double) recorder.getRecordedSampleCount() / juce::jmax (1.0, sampleRate);

        if (hasFrame)
        {
            snapshot.spectrum = lastFrame.smoothed;
            snapshot.peakHold = lastFrame.peakHold;
        }

        spectrogramHistory.copyToSnapshot (snapshot.spectrogramRows, snapshot.spectrogramRowCount);
        return snapshot;
    }
}

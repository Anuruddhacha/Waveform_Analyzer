#include "AudioPipeline.h"
#include "Analysis/FftAnalyzer.h"

namespace forge
{
    AudioPipeline::AudioPipeline (WaveformRingBuffer& waveformBuffer,
                                  FftAnalyzer& fft,
                                  LevelMeter& meter,
                                  AudioRecorder& rec,
                                  const AudioSettings& audioSettings)
        : waveform (waveformBuffer),
          fftAnalyzer (fft),
          levelMeter (meter),
          recorder (rec),
          settings (audioSettings)
    {
    }

    void AudioPipeline::processBlock (const juce::AudioSourceChannelInfo& bufferToFill)
    {
        if (bufferToFill.buffer->getNumChannels() < 1)
        {
            bufferToFill.clearActiveBufferRegion();
            return;
        }

        const float gain = settings.gain.load();
        const float gate = settings.gateThreshold.load();
        const bool frozen = settings.freezeDisplay.load();
        auto* input = bufferToFill.buffer->getReadPointer (0);

        juce::AudioBuffer<float> scratch (1, bufferToFill.numSamples);

        for (int i = 0; i < bufferToFill.numSamples; ++i)
        {
            const float sample = input[i] * gain;
            scratch.setSample (0, i, sample);

            if (! frozen && std::abs (sample) >= gate)
            {
                waveform.write (sample);
                fftAnalyzer.pushSample (sample);
            }
        }

        levelMeter.processBlock (scratch.getReadPointer (0), bufferToFill.numSamples);
        recorder.writeBlock (scratch.getReadPointer (0), bufferToFill.numSamples);
    }
}

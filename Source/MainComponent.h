#pragma once
#include <JuceHeader.h>

#include "Analysis/AnalysisEngine.h"
#include "Analysis/FftAnalyzer.h"
#include "Analysis/SpectrogramHistory.h"
#include "Audio/AudioPipeline.h"
#include "Audio/AudioRecorder.h"
#include "Audio/LevelMeter.h"
#include "Audio/WaveformRingBuffer.h"
#include "Core/AppSettings.h"
#include "UI/Components/AnalysisDisplayPanel.h"
#include "UI/Components/ControlPanel.h"
#include "UI/Components/StatusBarComponent.h"

class MainComponent : public juce::AudioAppComponent,
                       private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void resized() override;

private:
    forge::AudioSettings audioSettings;
    forge::DisplaySettings displaySettings;

    forge::WaveformRingBuffer waveformBuffer;
    forge::FftAnalyzer fftAnalyzer;
    forge::SpectrogramHistory spectrogramHistory;
    forge::LevelMeter levelMeter;
    forge::AudioRecorder recorder;

    forge::AudioPipeline audioPipeline;
    forge::AnalysisEngine analysisEngine;

    forge::ControlPanel controlPanel;
    forge::AnalysisDisplayPanel displayPanel;
    forge::StatusBarComponent statusBar;

    double currentSampleRate = 44100.0;
    int currentBlockSize     = 512;

    forge::SpectrumFrame latestFrame;

    void toggleRecording();
    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

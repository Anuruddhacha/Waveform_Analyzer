#include "MainComponent.h"
#include "Core/AnalysisConstants.h"

MainComponent::MainComponent()
    : audioPipeline (waveformBuffer, fftAnalyzer, levelMeter, recorder, audioSettings),
      analysisEngine (fftAnalyzer, spectrogramHistory),
      controlPanel (audioSettings, displaySettings),
      displayPanel (displaySettings)
{
    addAndMakeVisible (controlPanel);
    addAndMakeVisible (displayPanel);
    addAndMakeVisible (statusBar);

    controlPanel.onDeviceChanged = [this] (const juce::String& deviceName)
    {
        auto setup = deviceManager.getAudioDeviceSetup();
        setup.inputDeviceName = deviceName;
        deviceManager.setAudioDeviceSetup (setup, true);
    };

    controlPanel.onRecordToggled = [this] { toggleRecording(); };

    controlPanel.onViewModeChanged = [this]
    {
        displayPanel.setViewMode (displaySettings.viewMode);
    };

    controlPanel.onDisplaySettingsChanged = [this]
    {
        displayPanel.repaint();
    };

    setAudioChannels (1, 0);
    controlPanel.refreshDeviceList (deviceManager);
    waveformBuffer.setCapacity ((int) currentSampleRate);

    startTimerHz (forge::displayRefreshHz);
    setSize (1024, 720);
}

MainComponent::~MainComponent()
{
    recorder.stop();
    shutdownAudio();
}

void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlockExpected;
    waveformBuffer.setCapacity ((int) std::round (sampleRate));
}

void MainComponent::releaseResources() {}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    audioPipeline.processBlock (bufferToFill);
}

void MainComponent::toggleRecording()
{
    if (recorder.isRecording())
    {
        recorder.stop();
        controlPanel.setRecordingState (false);
    }
    else if (recorder.start (currentSampleRate))
    {
        controlPanel.setRecordingState (true);
    }
}

void MainComponent::timerCallback()
{
    levelMeter.updateBallisticPeak();
    analysisEngine.tick (latestFrame);

    const auto snapshot = analysisEngine.buildSnapshot (waveformBuffer,
                                                        levelMeter,
                                                        recorder,
                                                        currentSampleRate,
                                                        currentBlockSize,
                                                        audioSettings.freezeDisplay.load());

    displayPanel.setSnapshot (snapshot);
    statusBar.setSnapshot (snapshot);
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds();

    statusBar.setBounds (bounds.removeFromBottom (forge::statusBarHeight));
    controlPanel.setBounds (bounds.removeFromTop (forge::controlBarHeight));
    displayPanel.setBounds (bounds);
}

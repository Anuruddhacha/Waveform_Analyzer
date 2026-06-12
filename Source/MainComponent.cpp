#include "MainComponent.h"

MainComponent::MainComponent()
{
    gainLabel.setText ("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType (juce::Justification::centredRight);
    gainLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaaaaaa));
    addAndMakeVisible (gainLabel);

    gainSlider.setRange (0.0, 4.0, 0.01);
    gainSlider.setValue (1.0);
    gainSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 56, 20);
    gainSlider.onValueChange = [this] { gain.store ((float) gainSlider.getValue()); };
    addAndMakeVisible (gainSlider);

    deviceLabel.setText ("Input", juce::dontSendNotification);
    deviceLabel.setJustificationType (juce::Justification::centredRight);
    deviceLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaaaaaa));
    addAndMakeVisible (deviceLabel);

    deviceCombo.onChange = [this]
    {
        if (deviceCombo.getSelectedId() <= 0)
            return;

        auto setup = deviceManager.getAudioDeviceSetup();
        setup.inputDeviceName = deviceCombo.getText();
        deviceManager.setAudioDeviceSetup (setup, true);
    };
    addAndMakeVisible (deviceCombo);

    viewModeLabel.setText ("View", juce::dontSendNotification);
    viewModeLabel.setJustificationType (juce::Justification::centredRight);
    viewModeLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaaaaaa));
    addAndMakeVisible (viewModeLabel);

    viewModeCombo.addItem ("Split",          1);
    viewModeCombo.addItem ("Waveform",       2);
    viewModeCombo.addItem ("Spectrum",       3);
    viewModeCombo.addItem ("Spectrogram",    4);
    viewModeCombo.setSelectedId (1, juce::dontSendNotification);
    viewModeCombo.onChange = [this]
    {
        switch (viewModeCombo.getSelectedId())
        {
            case 2:  viewMode = ViewMode::waveform; break;
            case 3:  viewMode = ViewMode::spectrum; break;
            case 4:  viewMode = ViewMode::spectrogram; break;
            default: viewMode = ViewMode::split; break;
        }
    };
    addAndMakeVisible (viewModeCombo);

    scaleLabel.setText ("Scale", juce::dontSendNotification);
    scaleLabel.setJustificationType (juce::Justification::centredRight);
    scaleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaaaaaa));
    addAndMakeVisible (scaleLabel);

    scaleCombo.addItem ("Log",     1);
    scaleCombo.addItem ("Linear",  2);
    scaleCombo.setSelectedId (1, juce::dontSendNotification);
    scaleCombo.onChange = [this]
    {
        spectrumScale = scaleCombo.getSelectedId() == 2 ? SpectrumScale::linear
                                                        : SpectrumScale::logarithmic;
    };
    addAndMakeVisible (scaleCombo);

    gateLabel.setText ("Gate", juce::dontSendNotification);
    gateLabel.setJustificationType (juce::Justification::centredRight);
    gateLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaaaaaa));
    addAndMakeVisible (gateLabel);

    gateSlider.setRange (0.0, 0.2, 0.001);
    gateSlider.setValue (0.0);
    gateSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 56, 20);
    gateSlider.onValueChange = [this] { gateThreshold.store ((float) gateSlider.getValue()); };
    addAndMakeVisible (gateSlider);

    recordButton.setClickingTogglesState (true);
    recordButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff333333));
    recordButton.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff6a00));
    recordButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    recordButton.setColour (juce::TextButton::textColourOnId, juce::Colours::black);
    recordButton.onClick = [this] { toggleRecording(); };
    addAndMakeVisible (recordButton);

    freezeButton.setClickingTogglesState (true);
    freezeButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff333333));
    freezeButton.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff6a00));
    freezeButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    freezeButton.setColour (juce::TextButton::textColourOnId, juce::Colours::black);
    freezeButton.onClick = [this] { freezeDisplay.store (freezeButton.getToggleState()); };
    addAndMakeVisible (freezeButton);

    statusLabel.setJustificationType (juce::Justification::centredLeft);
    statusLabel.setColour (juce::Label::textColourId, juce::Colour (0xff888888));
    addAndMakeVisible (statusLabel);

    spectrogramRows.assign ((size_t) spectrogramHistory, {});
    resetSpectrogram();

    setAudioChannels (1, 0);
    refreshDeviceList();
    updateWaveformBufferSize();
    updateStatusBar();

    startTimerHz (60);
    setSize (1024, 720);
}

MainComponent::~MainComponent()
{
    stopRecording();
    shutdownAudio();
}

void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlockExpected;
    updateWaveformBufferSize();
    updateStatusBar();
}

void MainComponent::releaseResources() {}

void MainComponent::updateWaveformBufferSize()
{
    const int newCapacity = juce::jmax (1, (int) std::round (currentSampleRate));

    std::lock_guard<std::mutex> lock (waveformMutex);
    waveformCapacity = newCapacity;
    waveformBuffer.assign ((size_t) waveformCapacity, 0.0f);
    waveformWriteIndex = 0;
    waveformSampleCount = 0;
}

void MainComponent::resetSpectrogram()
{
    std::lock_guard<std::mutex> lock (spectrumMutex);

    for (auto& row : spectrogramRows)
        row.fill (0.0f);

    spectrogramWriteIndex = 0;
    spectrogramRowCount = 0;
}

void MainComponent::pushSpectrogramRow (const std::array<float, fftSize / 2>& row)
{
    spectrogramRows[(size_t) spectrogramWriteIndex] = row;
    spectrogramWriteIndex = (spectrogramWriteIndex + 1) % spectrogramHistory;
    spectrogramRowCount = juce::jmin (spectrogramRowCount + 1, spectrogramHistory);
}

void MainComponent::refreshDeviceList()
{
    deviceCombo.clear();

    if (auto* deviceType = deviceManager.getCurrentDeviceTypeObject())
    {
        deviceType->scanForDevices();
        const auto devices = deviceType->getDeviceNames (true);

        for (int i = 0; i < devices.size(); ++i)
            deviceCombo.addItem (devices[i], i + 1);
    }

    const auto setup = deviceManager.getAudioDeviceSetup();

    if (setup.inputDeviceName.isNotEmpty())
        deviceCombo.setText (setup.inputDeviceName, juce::dontSendNotification);
    else if (deviceCombo.getNumItems() > 0)
        deviceCombo.setSelectedId (1, juce::dontSendNotification);
}

void MainComponent::startRecording()
{
    const juce::ScopedLock lock (recordLock);

    if (recordWriter != nullptr)
        return;

    auto dir = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                   .getChildFile ("ForgeScope");

    dir.createDirectory();

    recordFile = dir.getNonexistentChildFile ("capture_", ".wav");

    if (auto stream = std::unique_ptr<juce::FileOutputStream> (recordFile.createOutputStream()))
    {
        juce::WavAudioFormat wavFormat;

        if (auto* writer = wavFormat.createWriterFor (stream.get(),
                                                      currentSampleRate,
                                                      1,
                                                      16,
                                                      {},
                                                      0))
        {
            stream.release();
            recordWriter.reset (writer);
            recordedSampleCount.store (0);
            isRecording.store (true);
            recordButton.setToggleState (true, juce::dontSendNotification);
            recordButton.setButtonText ("Stop");
        }
    }
}

void MainComponent::stopRecording()
{
    const juce::ScopedLock lock (recordLock);
    recordWriter.reset();
    isRecording.store (false);
    recordButton.setToggleState (false, juce::dontSendNotification);
    recordButton.setButtonText ("Record");
}

void MainComponent::toggleRecording()
{
    if (isRecording.load())
        stopRecording();
    else
        startRecording();
}

void MainComponent::updateStatusBar()
{
    const auto peakDb = sampleToDb (peakLevel.load());
    const auto rmsDb  = sampleToDb (rmsLevel.load());
    const double recordSeconds = (double) recordedSampleCount.load() / juce::jmax (1.0, currentSampleRate);

    juce::String status;
    status << juce::String (currentSampleRate, 0) << " Hz"
           << "  |  Block " << currentBlockSize
           << "  |  Peak " << juce::String (peakDb, 1) << " dB"
           << "  |  RMS " << juce::String (rmsDb, 1) << " dB";

    if (isRecording.load())
        status << "  |  REC " << juce::String (recordSeconds, 1) << " s";

    if (freezeDisplay.load())
        status << "  |  FROZEN";

    statusLabel.setText (status, juce::dontSendNotification);
}

float MainComponent::sampleToDb (float sample) const
{
    return 20.0f * std::log10 (juce::jmax (sample, 1.0e-6f));
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (bufferToFill.buffer->getNumChannels() < 1)
    {
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    const float currentGain = gain.load();
    const float gate = gateThreshold.load();
    auto* input = bufferToFill.buffer->getReadPointer (0);

    float blockPeak = 0.0f;
    float sumSquares = 0.0f;

    juce::AudioBuffer<float> recordScratch (1, bufferToFill.numSamples);

    for (int i = 0; i < bufferToFill.numSamples; ++i)
    {
        const float sample = input[i] * currentGain;
        blockPeak = juce::jmax (blockPeak, std::abs (sample));
        sumSquares += sample * sample;

        recordScratch.setSample (0, i, sample);

        if (! freezeDisplay.load() && std::abs (sample) >= gate)
        {
            {
                std::lock_guard<std::mutex> lock (waveformMutex);

                if (waveformCapacity > 0)
                {
                    waveformBuffer[(size_t) waveformWriteIndex] = sample;
                    waveformWriteIndex = (waveformWriteIndex + 1) % waveformCapacity;
                    waveformSampleCount = juce::jmin (waveformSampleCount + 1, waveformCapacity);
                }
            }

            pushSample (sample);
        }
    }

    peakLevel.store (blockPeak);
    rmsLevel.store (std::sqrt (sumSquares / (float) juce::jmax (1, bufferToFill.numSamples)));

    if (isRecording.load())
    {
        const juce::ScopedLock lock (recordLock);

        if (recordWriter != nullptr)
        {
            recordWriter->writeFromFloatArrays (recordScratch.getArrayOfReadPointers(), 1, bufferToFill.numSamples);
            recordedSampleCount.fetch_add (bufferToFill.numSamples);
        }
    }
}

void MainComponent::pushSample (float sample)
{
    fifo[(size_t) fifoIndex++] = sample;

    if (fifoIndex == fftSize)
    {
        std::lock_guard<std::mutex> lock (fftMutex);
        std::copy (fifo.begin(), fifo.end(), fftInputPending.begin());
        fftPendingReady = true;
        fifoIndex = 0;
    }
}

void MainComponent::processFFT()
{
    window.multiplyWithWindowingTable (fftWorkBuffer.data(), fftSize);
    fft.performFrequencyOnlyForwardTransform (fftWorkBuffer.data());

    const auto maxVal = juce::FloatVectorOperations::findMinAndMax (fftWorkBuffer.data(), fftSize / 2);
    const float maxMagnitude = juce::jmax (maxVal.getEnd(), 1.0e-6f);

    for (int i = 0; i < fftSize / 2; ++i)
    {
        const float normalised = juce::jmap (fftWorkBuffer[(size_t) i],
                                              0.0f,
                                              maxMagnitude,
                                              0.0f,
                                              1.0f);

        spectrumWork[(size_t) i] = normalised;
        smoothedSpectrum[(size_t) i] = juce::jmax (normalised, smoothedSpectrum[(size_t) i] * 0.88f);
        peakHoldSpectrum[(size_t) i] = juce::jmax (normalised, peakHoldSpectrum[(size_t) i] * 0.992f);
    }
}

float MainComponent::getBarMagnitude (int barIndex, int numBars,
                                      const std::array<float, fftSize / 2>& spectrum) const
{
    if (spectrumScale == SpectrumScale::linear)
    {
        const int index = juce::jmap (barIndex, 0, numBars - 1, 0, fftSize / 2 - 1);
        return spectrum[(size_t) index];
    }

    const float minFreq = 20.0f;
    const float maxFreq = (float) (currentSampleRate * 0.5);
    const float t0 = (float) barIndex / (float) numBars;
    const float t1 = (float) (barIndex + 1) / (float) numBars;
    const float f0 = minFreq * std::pow (maxFreq / minFreq, t0);
    const float f1 = minFreq * std::pow (maxFreq / minFreq, t1);

    const int bin0 = juce::jlimit (0, fftSize / 2 - 1, (int) std::floor (f0 * (float) fftSize / (float) currentSampleRate));
    const int bin1 = juce::jlimit (bin0 + 1, fftSize / 2, (int) std::ceil (f1 * (float) fftSize / (float) currentSampleRate));

    float peak = 0.0f;

    for (int bin = bin0; bin < bin1; ++bin)
        peak = juce::jmax (peak, spectrum[(size_t) bin]);

    return peak;
}

juce::Colour MainComponent::magnitudeToColour (float magnitude) const
{
    const float clamped = juce::jlimit (0.0f, 1.0f, magnitude);
    return juce::Colour::fromFloatRGBA (0.15f + clamped * 0.85f,
                                        0.08f + clamped * 0.45f,
                                        0.02f,
                                        1.0f);
}

void MainComponent::timerCallback()
{
    displayPeakDb = juce::jmax (sampleToDb (peakLevel.load()), displayPeakDb - 2.5f);
    displayRmsDb  = sampleToDb (rmsLevel.load());

    bool shouldProcess = false;

    {
        std::lock_guard<std::mutex> lock (fftMutex);

        if (fftPendingReady)
        {
            std::copy (fftInputPending.begin(), fftInputPending.end(), fftWorkBuffer.begin());
            fftPendingReady = false;
            shouldProcess = true;
        }
    }

    if (shouldProcess)
    {
        processFFT();

        std::lock_guard<std::mutex> lock (spectrumMutex);
        displaySpectrum = smoothedSpectrum;
        pushSpectrogramRow (spectrumWork);
    }

    updateStatusBar();
    repaint();
}

void MainComponent::drawGrid (juce::Graphics& g, juce::Rectangle<int> area, bool drawFrequencyLabels) const
{
    g.setColour (juce::Colour (0xff2f2f2f));

    for (int i = 1; i < 4; ++i)
    {
        const float y = (float) area.getY() + (float) area.getHeight() * (float) i / 4.0f;
        g.drawHorizontalLine ((int) y, (float) area.getX(), (float) area.getRight());
    }

    for (int i = 1; i < 8; ++i)
    {
        const float x = (float) area.getX() + (float) area.getWidth() * (float) i / 8.0f;
        g.drawVerticalLine ((int) x, (float) area.getY(), (float) area.getBottom());
    }

    if (drawFrequencyLabels && spectrumScale == SpectrumScale::logarithmic)
    {
        g.setColour (juce::Colour (0xff666666));
        g.setFont (juce::FontOptions (11.0f));

        for (float freq : { 100.0f, 1000.0f, 10000.0f })
        {
            const float minFreq = 20.0f;
            const float maxFreq = (float) (currentSampleRate * 0.5);
            const float t = std::log10 (freq / minFreq) / std::log10 (maxFreq / minFreq);
            const float x = (float) area.getX() + t * (float) area.getWidth();
            g.drawVerticalLine ((int) x, (float) area.getBottom() - 12.0f, (float) area.getBottom());
            g.drawText (freq >= 1000.0f ? juce::String (freq / 1000.0f, 0) + "k"
                                         : juce::String ((int) freq),
                        (int) x + 2, area.getBottom() - 12, 40, 12,
                        juce::Justification::left);
        }
    }
}

void MainComponent::drawWaveform (juce::Graphics& g, juce::Rectangle<int> area,
                                  const std::vector<float>& waveformCopy) const
{
    g.setColour (juce::Colour (0xff303030));
    g.fillRect (area);
    drawGrid (g, area, false);

    g.setColour (juce::Colour (0xffe0e0e0));
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("Waveform", area.reduced (6), juce::Justification::topLeft);

    if (waveformCopy.empty())
        return;

    juce::Path wave;
    const float midY = (float) area.getCentreY();
    wave.startNewSubPath ((float) area.getX(), midY);

    for (size_t i = 0; i < waveformCopy.size(); ++i)
    {
        const float x = juce::jmap ((float) i, 0.0f, (float) waveformCopy.size(),
                                    (float) area.getX(), (float) area.getRight());
        const float y = midY - waveformCopy[i] * (float) area.getHeight() * 0.35f;
        wave.lineTo (x, y);
    }

    g.strokePath (wave, juce::PathStrokeType (1.5f));
}

void MainComponent::drawSpectrum (juce::Graphics& g, juce::Rectangle<int> area,
                                  const std::array<float, fftSize / 2>& spectrumCopy,
                                  const std::array<float, fftSize / 2>& peakHoldCopy) const
{
    g.setColour (juce::Colour (0xff303030));
    g.fillRect (area);
    drawGrid (g, area, true);

    g.setFont (juce::FontOptions (12.0f));
    g.setColour (juce::Colour (0xffe0e0e0));
    g.drawText ("Spectrum", area.reduced (6), juce::Justification::topLeft);

    constexpr int bars = 128;
    const float barWidth = (float) area.getWidth() / (float) bars;

    for (int i = 0; i < bars; ++i)
    {
        const float magnitude = getBarMagnitude (i, bars, spectrumCopy);
        const float barHeight = magnitude * (float) (area.getHeight() - 18);

        g.setColour (juce::Colour (0xffff6a00).withAlpha (0.85f));
        g.fillRect (area.getX() + i * (int) barWidth,
                    area.getBottom() - 14 - (int) barHeight,
                    (int) barWidth - 2,
                    (int) barHeight);

        const float peak = getBarMagnitude (i, bars, peakHoldCopy);
        const float peakY = (float) area.getBottom() - 14.0f - peak * (float) (area.getHeight() - 18);
        g.setColour (juce::Colours::white.withAlpha (0.7f));
        g.drawHorizontalLine ((int) peakY,
                              area.getX() + i * barWidth,
                              area.getX() + (i + 1) * barWidth - 2.0f);
    }
}

void MainComponent::drawSpectrogram (juce::Graphics& g, juce::Rectangle<int> area) const
{
    g.fillAll (juce::Colour (0xff101010));
    drawGrid (g, area, true);

    g.setFont (juce::FontOptions (12.0f));
    g.setColour (juce::Colour (0xffe0e0e0));
    g.drawText ("Spectrogram", area.reduced (6), juce::Justification::topLeft);

    std::lock_guard<std::mutex> lock (spectrumMutex);

    if (spectrogramRowCount <= 0)
        return;

    const float rowHeight = (float) area.getHeight() / (float) spectrogramHistory;

    for (int row = 0; row < spectrogramRowCount; ++row)
    {
        const int dataIndex = (spectrogramWriteIndex - spectrogramRowCount + row + spectrogramHistory) % spectrogramHistory;
        const auto& spectrumRow = spectrogramRows[(size_t) dataIndex];
        const float y = (float) area.getBottom() - (float) (row + 1) * rowHeight;

        constexpr int columns = 128;

        for (int col = 0; col < columns; ++col)
        {
            const float magnitude = getBarMagnitude (col, columns, spectrumRow);
            g.setColour (magnitudeToColour (magnitude));

            g.fillRect (area.getX() + (int) ((float) col / (float) columns * (float) area.getWidth()),
                        (int) y,
                        juce::jmax (1, (int) std::ceil ((float) area.getWidth() / (float) columns)),
                        juce::jmax (1, (int) std::ceil (rowHeight)));
        }
    }
}

void MainComponent::drawLevelMeters (juce::Graphics& g, juce::Rectangle<int> area) const
{
    g.setColour (juce::Colour (0xff252525));
    g.fillRect (area);
    g.setColour (juce::Colour (0xff444444));
    g.drawRect (area);

    const auto drawMeter = [&g, area] (float levelDb, float xOffset, const juce::String& name, juce::Colour colour)
    {
        auto meterArea = juce::Rectangle<float> (area.getX() + xOffset,
                                                 (float) area.getY() + 8.0f,
                                                 24.0f,
                                                 (float) area.getHeight() - 36.0f);

        g.setColour (juce::Colour (0xff1a1a1a));
        g.fillRect (meterArea);

        const float normalised = juce::jlimit (0.0f, 1.0f, (levelDb + 60.0f) / 60.0f);
        auto filledArea = meterArea.removeFromBottom (meterArea.getHeight() * normalised);
        g.setColour (colour);
        g.fillRect (filledArea);

        g.setColour (juce::Colour (0xffaaaaaa));
        g.setFont (juce::FontOptions (10.0f));
        g.drawText (name, (int) (area.getX() + xOffset - 4), area.getBottom() - 24, 32, 12, juce::Justification::centred);
        g.drawText (juce::String (levelDb, 1), (int) (area.getX() + xOffset - 8), area.getBottom() - 12, 40, 12, juce::Justification::centred);
    };

    drawMeter (displayPeakDb, 10.0f, "PK", juce::Colour (0xffff4444));
    drawMeter (displayRmsDb,  38.0f, "RMS", juce::Colour (0xff44cc88));
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1a1a1a));

    auto bounds = getLocalBounds();
    bounds.removeFromTop (controlBarHeight);
    bounds.removeFromBottom (statusBarHeight);

    g.setColour (juce::Colour (0xff2a2a2a));
    g.fillRect (0, 0, getWidth(), controlBarHeight);
    g.fillRect (0, getHeight() - statusBarHeight, getWidth(), statusBarHeight);
    g.setColour (juce::Colour (0xff555555));
    g.drawHorizontalLine (controlBarHeight, 0.0f, (float) getWidth());
    g.drawHorizontalLine (getHeight() - statusBarHeight, 0.0f, (float) getWidth());

    auto meterArea = bounds.removeFromRight (meterBarWidth);
    drawLevelMeters (g, meterArea);

    std::vector<float> waveformCopy;

    {
        std::lock_guard<std::mutex> lock (waveformMutex);
        const int count = waveformSampleCount;

        if (count > 0 && waveformCapacity > 0)
        {
            waveformCopy.resize ((size_t) count);
            const int start = (waveformWriteIndex - count + waveformCapacity) % waveformCapacity;

            for (int i = 0; i < count; ++i)
                waveformCopy[(size_t) i] = waveformBuffer[(size_t) ((start + i) % waveformCapacity)];
        }
    }

    std::array<float, fftSize / 2> spectrumCopy {};
    std::array<float, fftSize / 2> peakHoldCopy {};

    {
        std::lock_guard<std::mutex> lock (spectrumMutex);
        spectrumCopy = displaySpectrum;
        peakHoldCopy = peakHoldSpectrum;
    }

    switch (viewMode)
    {
        case ViewMode::waveform:
            drawWaveform (g, bounds, waveformCopy);
            break;

        case ViewMode::spectrum:
            drawSpectrum (g, bounds, spectrumCopy, peakHoldCopy);
            break;

        case ViewMode::spectrogram:
            drawSpectrogram (g, bounds);
            break;

        case ViewMode::split:
        default:
        {
            auto top = bounds.removeFromTop (bounds.getHeight() / 2).reduced (0, 2);
            auto bottom = bounds.reduced (0, 2);
            drawWaveform (g, top, waveformCopy);
            drawSpectrum (g, bottom, spectrumCopy, peakHoldCopy);
            break;
        }
    }
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds();
    statusLabel.setBounds (bounds.removeFromBottom (statusBarHeight).reduced (10, 4));

    auto controlArea = bounds.removeFromTop (controlBarHeight).reduced (8);
    auto row1 = controlArea.removeFromTop (34);
    auto row2 = controlArea.removeFromTop (34);

    auto deviceArea = row1.removeFromLeft (250);
    deviceLabel.setBounds (deviceArea.removeFromLeft (48));
    deviceCombo.setBounds (deviceArea.reduced (0, 4));

    auto gainArea = row1.removeFromLeft (220);
    gainLabel.setBounds (gainArea.removeFromLeft (48));
    gainSlider.setBounds (gainArea.reduced (0, 4));

    auto viewArea = row1.removeFromLeft (180);
    viewModeLabel.setBounds (viewArea.removeFromLeft (48));
    viewModeCombo.setBounds (viewArea.reduced (0, 4));

    auto scaleArea = row1.removeFromLeft (160);
    scaleLabel.setBounds (scaleArea.removeFromLeft (48));
    scaleCombo.setBounds (scaleArea.reduced (0, 4));

    auto gateArea = row2.removeFromLeft (250);
    gateLabel.setBounds (gateArea.removeFromLeft (48));
    gateSlider.setBounds (gateArea.reduced (0, 4));

    recordButton.setBounds (row2.removeFromLeft (100).reduced (0, 4));
    freezeButton.setBounds (row2.removeFromLeft (100).reduced (0, 4));
}

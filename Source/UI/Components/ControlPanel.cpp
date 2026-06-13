#include "ControlPanel.h"
#include "Core/AnalysisConstants.h"

namespace forge
{
    ControlPanel::ControlPanel (AudioSettings& audio, DisplaySettings& display)
        : audioSettings (audio),
          displaySettings (display)
    {
        setupLabel (gainLabel, "Gain");
        addAndMakeVisible (gainLabel);

        gainSlider.setRange (0.0, 4.0, 0.01);
        gainSlider.setValue (1.0);
        gainSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 56, 20);
        gainSlider.onValueChange = [this] { audioSettings.gain.store ((float) gainSlider.getValue()); };
        addAndMakeVisible (gainSlider);

        setupLabel (deviceLabel, "Input");
        addAndMakeVisible (deviceLabel);

        deviceCombo.onChange = [this]
        {
            if (deviceCombo.getSelectedId() > 0 && onDeviceChanged)
                onDeviceChanged (deviceCombo.getText());
        };
        addAndMakeVisible (deviceCombo);

        setupLabel (viewModeLabel, "View");
        addAndMakeVisible (viewModeLabel);

        viewModeCombo.addItem ("Split",       1);
        viewModeCombo.addItem ("Waveform",    2);
        viewModeCombo.addItem ("Spectrum",    3);
        viewModeCombo.addItem ("Spectrogram", 4);
        viewModeCombo.setSelectedId (1, juce::dontSendNotification);
        viewModeCombo.onChange = [this]
        {
            switch (viewModeCombo.getSelectedId())
            {
                case 2:  displaySettings.viewMode = ViewMode::waveform; break;
                case 3:  displaySettings.viewMode = ViewMode::spectrum; break;
                case 4:  displaySettings.viewMode = ViewMode::spectrogram; break;
                default: displaySettings.viewMode = ViewMode::split; break;
            }

            if (onViewModeChanged)
                onViewModeChanged();
        };
        addAndMakeVisible (viewModeCombo);

        setupLabel (scaleLabel, "Scale");
        addAndMakeVisible (scaleLabel);

        scaleCombo.addItem ("Log",    1);
        scaleCombo.addItem ("Linear", 2);
        scaleCombo.setSelectedId (1, juce::dontSendNotification);
        scaleCombo.onChange = [this]
        {
            displaySettings.spectrumScale = scaleCombo.getSelectedId() == 2 ? SpectrumScale::linear
                                                                            : SpectrumScale::logarithmic;

            if (onDisplaySettingsChanged)
                onDisplaySettingsChanged();
        };
        addAndMakeVisible (scaleCombo);

        setupLabel (gateLabel, "Gate");
        addAndMakeVisible (gateLabel);

        gateSlider.setRange (0.0, 0.2, 0.001);
        gateSlider.setValue (0.0);
        gateSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 56, 20);
        gateSlider.onValueChange = [this] { audioSettings.gateThreshold.store ((float) gateSlider.getValue()); };
        addAndMakeVisible (gateSlider);

        setupToggleButton (recordButton, "Record");
        recordButton.onClick = [this]
        {
            if (onRecordToggled)
                onRecordToggled();
        };
        addAndMakeVisible (recordButton);

        setupToggleButton (freezeButton, "Freeze");
        freezeButton.onClick = [this] { audioSettings.freezeDisplay.store (freezeButton.getToggleState()); };
        addAndMakeVisible (freezeButton);
    }

    void ControlPanel::setupLabel (juce::Label& label, const juce::String& text)
    {
        label.setText (text, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centredRight);
        label.setColour (juce::Label::textColourId, juce::Colour (0xffaaaaaa));
    }

    void ControlPanel::setupToggleButton (juce::TextButton& button, const juce::String& text)
    {
        button.setButtonText (text);
        button.setClickingTogglesState (true);
        button.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff333333));
        button.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff6a00));
        button.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
        button.setColour (juce::TextButton::textColourOnId, juce::Colours::black);
    }

    void ControlPanel::refreshDeviceList (juce::AudioDeviceManager& deviceManager)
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

    void ControlPanel::setRecordingState (bool isRecording)
    {
        recordButton.setToggleState (isRecording, juce::dontSendNotification);
        recordButton.setButtonText (isRecording ? "Stop" : "Record");
    }

    void ControlPanel::resized()
    {
        auto area = getLocalBounds().reduced (8);
        auto row1 = area.removeFromTop (34);
        auto row2 = area.removeFromTop (34);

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
}

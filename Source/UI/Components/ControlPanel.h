#pragma once
#include "Core/AppSettings.h"
#include <JuceHeader.h>
#include <functional>

namespace forge
{
    class ControlPanel : public juce::Component
    {
    public:
        using DeviceChangeCallback = std::function<void (const juce::String& deviceName)>;
        using RecordToggleCallback = std::function<void()>;

        ControlPanel (AudioSettings& audioSettings, DisplaySettings& displaySettings);

        void refreshDeviceList (juce::AudioDeviceManager& deviceManager);
        void setRecordingState (bool isRecording);

        DeviceChangeCallback onDeviceChanged;
        RecordToggleCallback onRecordToggled;
        std::function<void()> onViewModeChanged;
        std::function<void()> onDisplaySettingsChanged;

    private:
        AudioSettings& audioSettings;
        DisplaySettings& displaySettings;

        juce::Slider gainSlider;
        juce::Label gainLabel;
        juce::ComboBox deviceCombo;
        juce::Label deviceLabel;
        juce::ComboBox viewModeCombo;
        juce::Label viewModeLabel;
        juce::ComboBox scaleCombo;
        juce::Label scaleLabel;
        juce::Slider gateSlider;
        juce::Label gateLabel;
        juce::TextButton recordButton { "Record" };
        juce::TextButton freezeButton { "Freeze" };

        void setupLabel (juce::Label& label, const juce::String& text);
        void setupToggleButton (juce::TextButton& button, const juce::String& text);

        void resized() override;
    };
}

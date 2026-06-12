#pragma once
#include <JuceHeader.h>

class MainComponent : public juce::AudioAppComponent,
                       private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    enum class ViewMode { split, waveform, spectrum, spectrogram };
    enum class SpectrumScale { linear, logarithmic };

    static constexpr int controlBarHeight = 80;
    static constexpr int statusBarHeight  = 26;
    static constexpr int meterBarWidth    = 72;
    static constexpr int fftOrder         = 11;
    static constexpr int fftSize        = 1 << fftOrder;
    static constexpr int spectrogramHistory = 256;

    // ================= WAVEFORM RING BUFFER =================
    std::vector<float> waveformBuffer;
    int waveformCapacity = 44100;
    int waveformWriteIndex = 0;
    int waveformSampleCount = 0;
    std::mutex waveformMutex;

    // ================= FFT / SPECTRUM =================
    juce::dsp::FFT fft { fftOrder };
    juce::dsp::WindowingFunction<float> window { fftSize,
        juce::dsp::WindowingFunction<float>::hann };

    std::array<float, fftSize> fifo {};
    std::array<float, fftSize> fftInputPending {};
    std::array<float, fftSize * 2> fftWorkBuffer {};
    std::array<float, fftSize / 2> spectrumWork {};
    std::array<float, fftSize / 2> smoothedSpectrum {};
    std::array<float, fftSize / 2> peakHoldSpectrum {};
    std::array<float, fftSize / 2> displaySpectrum {};

    std::vector<std::array<float, fftSize / 2>> spectrogramRows;
    int spectrogramWriteIndex = 0;
    int spectrogramRowCount = 0;

    int fifoIndex = 0;
    bool fftPendingReady = false;
    std::mutex fftMutex;
    mutable std::mutex spectrumMutex;

    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;

    // ================= LEVELS =================
    std::atomic<float> peakLevel { 0.0f };
    std::atomic<float> rmsLevel  { 0.0f };
    float displayPeakDb = -100.0f;
    float displayRmsDb  = -100.0f;

    // ================= RECORDING =================
    juce::CriticalSection recordLock;
    std::unique_ptr<juce::AudioFormatWriter> recordWriter;
    juce::File recordFile;
    std::atomic<bool> isRecording { false };
    std::atomic<juce::int64> recordedSampleCount { 0 };

    // ================= UI STATE =================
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
    juce::Label statusLabel;

    std::atomic<float> gain { 1.0f };
    std::atomic<float> gateThreshold { 0.0f };
    std::atomic<bool> freezeDisplay { false };
    ViewMode viewMode = ViewMode::split;
    SpectrumScale spectrumScale = SpectrumScale::logarithmic;

    void pushSample (float sample);
    void processFFT();
    void refreshDeviceList();
    void updateWaveformBufferSize();
    void resetSpectrogram();
    void pushSpectrogramRow (const std::array<float, fftSize / 2>& row);

    void startRecording();
    void stopRecording();
    void toggleRecording();
    void updateStatusBar();

    float sampleToDb (float sample) const;
    float getBarMagnitude (int barIndex, int numBars, const std::array<float, fftSize / 2>& spectrum) const;
    juce::Colour magnitudeToColour (float magnitude) const;

    void drawWaveform (juce::Graphics& g, juce::Rectangle<int> area,
                       const std::vector<float>& waveformCopy) const;
    void drawSpectrum (juce::Graphics& g, juce::Rectangle<int> area,
                       const std::array<float, fftSize / 2>& spectrumCopy,
                       const std::array<float, fftSize / 2>& peakHoldCopy) const;
    void drawSpectrogram (juce::Graphics& g, juce::Rectangle<int> area) const;
    void drawLevelMeters (juce::Graphics& g, juce::Rectangle<int> area) const;
    void drawGrid (juce::Graphics& g, juce::Rectangle<int> area, bool drawFrequencyLabels) const;

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

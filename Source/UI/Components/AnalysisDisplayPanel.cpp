#include "AnalysisDisplayPanel.h"
#include "Core/AnalysisConstants.h"

namespace forge
{
    AnalysisDisplayPanel::AnalysisDisplayPanel (DisplaySettings& settings)
        : displaySettings (settings),
          spectrumView (settings),
          spectrumViewClone (settings),
          spectrogramView (settings)
    {
        addAndMakeVisible (waveformView);
        addAndMakeVisible (spectrumView);
        addAndMakeVisible (spectrumViewClone);
        addAndMakeVisible (spectrogramView);
        addAndMakeVisible (levelMeters);

        visualizers = { &waveformView, &spectrumView, &spectrumViewClone, &spectrogramView };
    }

    void AnalysisDisplayPanel::registerVisualizer (std::unique_ptr<IVisualizer> visualizer)
    {
        juce::ignoreUnused (visualizer);
        // Extension point: additional visualizers can be registered here in future builds.
    }

    void AnalysisDisplayPanel::setSnapshot (const AnalysisSnapshot& snapshot)
    {
        for (auto* visualizer : visualizers)
            visualizer->setSnapshot (snapshot);

        levelMeters.setSnapshot (snapshot);
    }

    void AnalysisDisplayPanel::setViewMode (ViewMode mode)
    {
        displaySettings.viewMode = mode;
        layoutViews();
    }

    void AnalysisDisplayPanel::layoutViews()
    {
        auto bounds = getLocalBounds();
        auto meterArea = bounds.removeFromRight (meterBarWidth);

        waveformView.setVisible (false);
        spectrumView.setVisible (false);
        spectrumViewClone.setVisible (false);
        spectrogramView.setVisible (false);

        switch (displaySettings.viewMode)
        {
            case ViewMode::waveform:
                waveformView.setVisible (true);
                waveformView.setBounds (bounds);
                break;

            case ViewMode::spectrum:
                spectrumView.setVisible (true);
                spectrumView.setBounds (bounds);
                break;

            case ViewMode::spectrogram:
                spectrogramView.setVisible (true);
                spectrogramView.setBounds (bounds);
                break;

            case ViewMode::split:
            default:
            {
                auto top = bounds.removeFromTop (bounds.getHeight() / 2).reduced (0, 2);
                auto bottom = bounds.reduced (0, 2);
                waveformView.setVisible (true);
                spectrumViewClone.setVisible (true);
                waveformView.setBounds (top);
                spectrumViewClone.setBounds (bottom);
                break;
            }
        }

        levelMeters.setBounds (meterArea);
    }

    void AnalysisDisplayPanel::resized()
    {
        layoutViews();
    }
}

#pragma once
#include "Core/AnalysisSnapshot.h"
#include "Core/AppSettings.h"
#include "UI/Visualizers/SpectrogramVisualizer.h"
#include "UI/Visualizers/SpectrumVisualizer.h"
#include "UI/Visualizers/WaveformVisualizer.h"
#include "LevelMeterComponent.h"
#include <JuceHeader.h>
#include <memory>
#include <vector>

namespace forge
{
    class AnalysisDisplayPanel : public juce::Component
    {
    public:
        AnalysisDisplayPanel (DisplaySettings& displaySettings);

        void setSnapshot (const AnalysisSnapshot& snapshot);
        void setViewMode (ViewMode mode);

        void registerVisualizer (std::unique_ptr<IVisualizer> visualizer);

    private:
        DisplaySettings& displaySettings;

        WaveformVisualizer waveformView;
        SpectrumVisualizer spectrumView;
        SpectrumVisualizer spectrumViewClone;
        SpectrogramVisualizer spectrogramView;
        LevelMeterComponent levelMeters;

        std::vector<IVisualizer*> visualizers;

        void layoutViews();
        void resized() override;
    };
}

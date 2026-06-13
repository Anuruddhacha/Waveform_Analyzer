cmake_minimum_required(VERSION 3.22)

project(ForgeScope VERSION 0.3.0)

add_subdirectory(JUCE)

juce_add_gui_app(ForgeScope
    PRODUCT_NAME "ForgeScope"
)

juce_generate_juce_header(ForgeScope)

target_include_directories(ForgeScope
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

target_sources(ForgeScope
    PRIVATE
        Source/Main.cpp
        Source/MainComponent.cpp

        Source/Audio/WaveformRingBuffer.cpp
        Source/Audio/LevelMeter.cpp
        Source/Audio/AudioRecorder.cpp
        Source/Audio/AudioPipeline.cpp

        Source/Analysis/FftAnalyzer.cpp
        Source/Analysis/SpectrogramHistory.cpp
        Source/Analysis/AnalysisEngine.cpp

        Source/UI/Drawing/SpectrumMapper.cpp
        Source/UI/Visualizers/VisualizerBase.cpp
        Source/UI/Visualizers/WaveformVisualizer.cpp
        Source/UI/Visualizers/SpectrumVisualizer.cpp
        Source/UI/Visualizers/SpectrogramVisualizer.cpp
        Source/UI/Components/LevelMeterComponent.cpp
        Source/UI/Components/StatusBarComponent.cpp
        Source/UI/Components/ControlPanel.cpp
        Source/UI/Components/AnalysisDisplayPanel.cpp
)

target_link_libraries(ForgeScope
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_basics
        juce::juce_audio_formats
        juce::juce_audio_devices
        juce::juce_core
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_dsp
)

target_compile_definitions(ForgeScope
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

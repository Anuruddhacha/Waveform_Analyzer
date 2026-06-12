cmake_minimum_required(VERSION 3.22)

project(ForgeScope VERSION 0.2.0)

add_subdirectory(JUCE)

juce_add_gui_app(ForgeScope
    PRODUCT_NAME "ForgeScope"
)

juce_generate_juce_header(ForgeScope)

target_sources(ForgeScope
    PRIVATE
        Source/Main.cpp
        Source/MainComponent.cpp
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

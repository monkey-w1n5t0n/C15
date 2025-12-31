cmake_minimum_required(VERSION 3.22)

project(C15_VST VERSION 0.0.1)

# --- JUCE Setup ---
include(FetchContent)
FetchContent_Declare(
    juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.12
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(juce)

add_subdirectory(libs/nltools_mock)

juce_add_plugin(C15Vst
    COMPANY_NAME "Nonlinear Labs"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    PLUGIN_MANUFACTURER_CODE NlLa
    PLUGIN_CODE C15S
    FORMATS VST3
    PRODUCT_NAME "C15 VST"
)

set(ENGINE_DIR "${CMAKE_SOURCE_DIR}/projects/epc/audio-engine/src/synth/c15-audio-engine")
file(GLOB_RECURSE ENGINE_SOURCES 
    "${ENGINE_DIR}/*.cpp"
)
file(GLOB_RECURSE ENGINE_HEADERS
    "${ENGINE_DIR}/*.h"
)

target_sources(C15Vst PRIVATE
    PluginProcessor.cpp
    PluginProcessor.h
    PluginEditor.cpp
    PluginEditor.h
    ${ENGINE_SOURCES}
    ${ENGINE_HEADERS}
)

target_link_libraries(C15Vst PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_gui_extra
    nltools_mock
)

target_include_directories(C15Vst PRIVATE
    "${CMAKE_SOURCE_DIR}/projects/epc/audio-engine/src"
    "${CMAKE_SOURCE_DIR}/projects/epc/audio-engine/src/synth/c15-audio-engine"
    "${CMAKE_SOURCE_DIR}/projects/shared/parameter-db/generated"
)

target_compile_definitions(C15Vst PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    _DEVELOPMENT_PC=1
)
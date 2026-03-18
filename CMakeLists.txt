cmake_minimum_required(VERSION 3.22)

# OSX_ARCHITECTURES must come BEFORE project() on macOS
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "")

project(XOstinato VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Platform detection
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(XO_MOBILE ON)
    set(XO_FORMATS AUv3 Standalone)
    add_compile_definitions(XO_MOBILE=1)
else()
    set(XO_MOBILE OFF)
    set(XO_FORMATS AU Standalone)  # VST3 added in v2
endif()

# JUCE — expects Libs/JUCE symlink or submodule
add_subdirectory(Libs/JUCE)

juce_add_plugin(XOstinato
    COMPANY_NAME "XO_OX Designs"
    PLUGIN_MANUFACTURER_CODE Xoox
    PLUGIN_CODE Xost
    FORMATS ${XO_FORMATS}
    PRODUCT_NAME "XOstinato"
    BUNDLE_ID "com.xo-ox.xostinato"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

target_sources(XOstinato PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
    Source/DSP/OstinatoEngine.h
)

target_include_directories(XOstinato PRIVATE Source)

target_compile_definitions(XOstinato PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(XOstinato PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

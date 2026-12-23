cmake_minimum_required(VERSION 3.15)

project(kVstSequencer VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(JUCE_PATH "" CACHE PATH "Optional path to a local JUCE checkout (leave empty to use system JUCE)")
set(KOHAERENZSTIFTUNG_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../kohaerenzstiftung" CACHE PATH "Path to libkohaerenzstiftung")

if (JUCE_PATH)
    add_subdirectory("${JUCE_PATH}" "${CMAKE_CURRENT_BINARY_DIR}/JUCE")
else()
    find_package(JUCE CONFIG REQUIRED)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(GLIB REQUIRED IMPORTED_TARGET glib-2.0)

juce_add_plugin(kVstSequencer
    VERSION 1.0.0
    COMPANY_NAME "kohaerenzstiftung"
    BUNDLE_ID "org.kohaerenzstiftung.kVstSequencer"
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE Hwvk
    FORMATS VST3
    PRODUCT_NAME "kVstSequencer"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Fx Tools
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(kVstSequencer)

target_sources(kVstSequencer
    PRIVATE
        "${KOHAERENZSTIFTUNG_PATH}/kohaerenzstiftung.c"
        Source/kVstSequencer.cpp
        Source/table.c
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_include_directories(kVstSequencer
    PRIVATE
        "${KOHAERENZSTIFTUNG_PATH}"
        Source
)

target_compile_definitions(kVstSequencer
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_MODAL_LOOPS_PERMITTED=1
        JUCE_VST3_CAN_REPLACE_VST2=1
        JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1
)

target_link_libraries(kVstSequencer
    PRIVATE
        PkgConfig::GLIB
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_core
        juce::juce_data_structures
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
)

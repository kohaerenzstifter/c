cmake_minimum_required(VERSION 3.15)

if (APPLE AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment version")
endif()

project(kVstSequencer VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(JUCE_PATH "" CACHE PATH "Optional path to a local JUCE checkout")
option(USE_SYSTEM_JUCE "Use system-installed JUCE package instead of fetching upstream JUCE (note: Debian/Ubuntu juce-modules-source links libjpeg.so.8 which breaks Flatpak DAWs)" OFF)
option(KVST_COPY_PLUGIN_AFTER_BUILD "Copy built plugin to the user plug-in folder after build" OFF)

if (APPLE)
    set(KVST_DEFAULT_FORMATS VST3 AU)
else()
    set(KVST_DEFAULT_FORMATS VST3)
endif()
set(KVST_FORMATS "${KVST_DEFAULT_FORMATS}" CACHE STRING "Plugin formats to build (e.g. VST3, AU)")

if (JUCE_PATH)
    add_subdirectory("${JUCE_PATH}" "${CMAKE_CURRENT_BINARY_DIR}/JUCE")
elseif (USE_SYSTEM_JUCE)
    find_package(JUCE CONFIG REQUIRED)
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.12
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(kVstSequencer
    VERSION 1.0.0
    COMPANY_NAME "kohaerenzstiftung"
    BUNDLE_ID "org.kohaerenzstiftung.kVstSequencer"
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE Hwvk
    FORMATS ${KVST_FORMATS}
    PRODUCT_NAME "kVstSequencer"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Instrument
    COPY_PLUGIN_AFTER_BUILD ${KVST_COPY_PLUGIN_AFTER_BUILD}
)

juce_generate_juce_header(kVstSequencer)

target_sources(kVstSequencer
    PRIVATE
        Source/kVstCompat.c
        Source/kVstSequencer.cpp
        Source/table.c
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_include_directories(kVstSequencer
    PRIVATE
        Source
)

target_compile_definitions(kVstSequencer
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_MODAL_LOOPS_PERMITTED=0
        JUCE_VST3_CAN_REPLACE_VST2=1
        JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1
    PRIVATE
        $<$<BOOL:${WIN32}>:NOMINMAX>
        $<$<BOOL:${WIN32}>:WIN32_LEAN_AND_MEAN>
        $<$<BOOL:${WIN32}>:_CRT_SECURE_NO_WARNINGS>
        $<$<BOOL:${WIN32}>:_CRT_NONSTDC_NO_DEPRECATE>
)

if (MSVC)
    target_compile_options(kVstSequencer PRIVATE /utf-8)
endif()

target_link_libraries(kVstSequencer
    PRIVATE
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

if (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND TARGET kVstSequencer_VST3)
    # Avoid GLIBC_2.43-only atan2f/sqrtf symbols so the plugin loads in older runtimes (e.g. Flatpak).
    # Link glibc_compat.c directly into the VST3 target without LTO so GNU ld resolves --wrap symbols reliably.
    set_source_files_properties(Source/glibc_compat.c PROPERTIES COMPILE_OPTIONS "-fno-lto")
    target_sources(kVstSequencer_VST3 PRIVATE Source/glibc_compat.c)
    target_link_options(kVstSequencer_VST3 PRIVATE
        -Wl,--as-needed
        -Wl,--wrap=atan2f
        -Wl,--wrap=sqrtf
    )
endif()

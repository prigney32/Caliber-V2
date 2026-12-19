cmake_minimum_required(VERSION 3.22)
project(CalibreMaster VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Automatically fetches JUCE 8 — no manual SDK setup required
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

set(CALIBRE_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND CALIBRE_FORMATS AU)
endif()

juce_add_plugin(CalibreMaster
    COMPANY_NAME "Calibre Audio"
    PRODUCT_NAME "Calibre Master"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/icon.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/Assets/icon.png"
    BUNDLE_ID "com.calibreaudio.calibremaster"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Clbr
    PLUGIN_CODE ClMs
    FORMATS ${CALIBRE_FORMATS}
    VST3_CATEGORIES "Fx" "Mastering"
)

juce_add_binary_data(CalibreMasterAssets
    SOURCES
        Assets/background.jpg
        Assets/logo.jpg
        Assets/inter.ttf
        Assets/jetbrains_mono.ttf
)

target_include_directories(CalibreMaster PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/asiosdk/common" "${CMAKE_CURRENT_SOURCE_DIR}/third_party/asiosdk/ASIOSDK" "${CMAKE_CURRENT_SOURCE_DIR}/third_party/asiosdk/ASIOSDK/common")

target_sources(CalibreMaster
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(CalibreMaster
    PUBLIC
        JUCE_ASIO=1
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(CalibreMaster
    PRIVATE
        CalibreMasterAssets
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

cmake_minimum_required(VERSION 3.22)
project(CaliberV2 VERSION 1.0.0)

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

juce_add_plugin(CaliberV2
    COMPANY_NAME "Calibre Audio"
    PRODUCT_NAME "Caliber V2"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/icon.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/Assets/icon.png"
    BUNDLE_ID "com.calibreaudio.caliberv2"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Clbr
    PLUGIN_CODE CbV2
    FORMATS ${CALIBRE_FORMATS}
    VST3_CATEGORIES "Fx" "Mastering"
)

juce_add_binary_data(CalibreMasterAssets
    SOURCES
        
        Assets/Hardware3D/brushed_gunmetal_tile.png
        Assets/Hardware3D/hex_screw.png
        Assets/Hardware3D/knob_amber_64.png
        Assets/Hardware3D/knob_cyan_64.png
        Assets/Hardware3D/vu_gr_faceplate.png
        Assets/Hardware3D/chassis_page1_eq.png
        Assets/Hardware3D/chassis_page2_scope.png
        Assets/Hardware3D/chassis_page3_dynamics.png
        Assets/Hardware3D/rack_bay_frame_9slice.png
        Assets/Hardware3D/scope_glass_bezel_9slice.png
        Assets/Hardware3D/compliance_plate_9slice.png
        Assets/Hardware3D/toggle_off.png
        Assets/Hardware3D/toggle_on.png
        Assets/Hardware3D/btn_off.png
        Assets/Hardware3D/btn_hover.png
        Assets/Hardware3D/btn_on_cyan.png
        Assets/Hardware3D/btn_on_amber.png
Assets/background.jpg
        Assets/logo.jpg
        Assets/inter.ttf
        Assets/jetbrains_mono.ttf
)

set(CALIBRE_ASIO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/asiosdk")
if(EXISTS "${CALIBRE_ASIO_ROOT}/common/iasiodrv.h")
    set(CALIBRE_ASIO_INC "${CALIBRE_ASIO_ROOT}/common")
elseif(EXISTS "${CALIBRE_ASIO_ROOT}/ASIOSDK/common/iasiodrv.h")
    set(CALIBRE_ASIO_INC "${CALIBRE_ASIO_ROOT}/ASIOSDK/common")
else()
    set(CALIBRE_ASIO_INC "")
endif()

target_include_directories(CaliberV2 PRIVATE
    $<$<BOOL:${CALIBRE_ASIO_INC}>:${CALIBRE_ASIO_INC}>)

target_sources(CaliberV2
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/V2DSPContracts.h
        Source/V2ApvtsParams.h
        Source/V2DynamicEqHelper.h
        Source/V2MatchScanStrip.h
        Source/V2DynamicScanWorker.h
)

target_compile_definitions(CaliberV2
    PUBLIC
        JUCE_ASIO=1
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(CaliberV2
    PRIVATE
        CalibreMasterAssets
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

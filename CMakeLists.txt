cmake_minimum_required(VERSION 3.22)
if(POLICY CMP0175)
    cmake_policy(SET CMP0175 OLD)
endif()
project(CaliberV2 VERSION 1.0.2)

option(CALIBER_COPY_AFTER_BUILD "Copy VST3 to Common Files after build" ON)

set(CALIBRE_ASIO_INC "")
foreach(CANDIDATE_ASIO
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/asiosdk/common"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/asiosdk/ASIOSDK/common"
    "C:/Dev/_SharedSDKs/asiosdk/common"
    "C:/Dev/_SharedSDKs/asiosdk/ASIOSDK/common")
    if(EXISTS "${CANDIDATE_ASIO}/iasiodrv.h")
        set(CALIBRE_ASIO_INC "${CANDIDATE_ASIO}")
        break()
    endif()
endforeach()

if(CALIBRE_ASIO_INC STREQUAL "")
    set(CALIBRE_JUCE_ASIO_VAL 0)
else()
    set(CALIBRE_JUCE_ASIO_VAL 1)
    message(STATUS "Using ASIO SDK headers at ${CALIBRE_ASIO_INC}")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
unset(FETCHCONTENT_SOURCE_DIR_JUCE CACHE)
if(EXISTS "C:/Dev/_SharedSDKs/juce-src/CMakeLists.txt")
    message(STATUS "Using shared cached JUCE 8 at C:/Dev/_SharedSDKs/juce-src")
    FetchContent_Declare(JUCE
        SOURCE_DIR "C:/Dev/_SharedSDKs/juce-src"
    )
else()
    message(STATUS "Shared JUCE not found -- fetching JUCE 8.0.4 from GitHub")
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.4
        GIT_SHALLOW    TRUE
    )
endif()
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
    COPY_PLUGIN_AFTER_BUILD ${CALIBER_COPY_AFTER_BUILD}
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

if(NOT CALIBRE_ASIO_INC STREQUAL "")
    target_include_directories(CaliberV2 PRIVATE "${CALIBRE_ASIO_INC}")
endif()

target_sources(CaliberV2
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/V2DSPContracts.h
        Source/V2ApvtsParams.h
        Source/V2DynamicEqHelper.h
        Source/V2MatchScanStrip.h
        Source/V2DynamicScanWorker.h
        Source/PRigneySuiteHub.h
)

target_compile_definitions(CaliberV2
    PUBLIC
        JUCE_ASIO=${CALIBRE_JUCE_ASIO_VAL}
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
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

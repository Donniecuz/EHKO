cmake_minimum_required(VERSION 3.22)
project(EHKO VERSION 0.6.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(CTest)
option(EHKO_BUILD_PLUGIN "Build the JUCE VST3" ON)
if(BUILD_TESTING)
    add_executable(ehko_dsp_tests Tests/dsp_tests.cpp)
    # Keep asserts active even in a release CI build.
    if(MSVC)
        target_compile_options(ehko_dsp_tests PRIVATE /UNDEBUG)
    else()
        target_compile_options(ehko_dsp_tests PRIVATE -UNDEBUG)
    endif()
    add_test(NAME ehko-dsp COMMAND ehko_dsp_tests)
endif()
if(EHKO_BUILD_PLUGIN)
    include(FetchContent)
    FetchContent_Declare(juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.6
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
    juce_add_plugin(EHKO
        COMPANY_NAME "Amuze Audio"
        BUNDLE_ID "com.easelaudio.ehko"
        PLUGIN_MANUFACTURER_CODE Easl
        PLUGIN_CODE Ehko
        FORMATS VST3
        PRODUCT_NAME "EHKO"
        VST3_CATEGORIES Fx Delay
        IS_SYNTH FALSE
        NEEDS_MIDI_INPUT FALSE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE)
    juce_add_binary_data(EhkoAssets HEADER_NAME EhkoAssets.h NAMESPACE EhkoAssets SOURCES Artwork/BabyDoll.ttf Artwork/AmuzeAudioWhite.png)
    juce_generate_juce_header(EHKO)
    target_sources(EHKO PRIVATE
        Source/PluginProcessor.cpp Source/PluginProcessor.h
        Source/PluginEditor.cpp Source/PluginEditor.h Source/DelayEngine.h Source/ScopeHistory.h Source/FactoryPresets.h)
    if(MSVC)
        target_compile_options(EHKO PRIVATE /utf-8)
    endif()
    target_compile_definitions(EHKO PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
    target_link_libraries(EHKO PRIVATE EhkoAssets juce::juce_audio_utils
        PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
endif()

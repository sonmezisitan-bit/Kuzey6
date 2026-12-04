cmake_minimum_required(VERSION 3.22)
project(Kuzey6 VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Windows'ta Visual C++ calisma zamanini eklentinin icine gom (ek kurulum gerekmesin)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# JUCE otomatik indirilir (git gerekmez). Yerel bir kopya kullanmak icin:
#   cmake -B build -DFETCHCONTENT_SOURCE_DIR_JUCE=C:/yol/JUCE
include(FetchContent)
FetchContent_Declare(JUCE
    URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.15.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(JUCE)

if(WIN32 OR APPLE)
    set(KZ_FORMATS VST3 Standalone)
else()
    set(KZ_FORMATS VST3)
endif()

juce_add_plugin(Kuzey6
    COMPANY_NAME "Kuzey Audio"
    BUNDLE_ID com.kuzeyaudio.kuzey6
    PRODUCT_NAME "Kuzey 6"
    VERSION 1.0.0
    PLUGIN_MANUFACTURER_CODE Kzad
    PLUGIN_CODE Kz6s
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Instrument Synth
    FORMATS ${KZ_FORMATS})

target_sources(Kuzey6 PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_include_directories(Kuzey6 PRIVATE Source)

target_compile_definitions(Kuzey6 PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

if(MSVC)
    target_compile_options(Kuzey6 PRIVATE /utf-8)
endif()

target_link_libraries(Kuzey6
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

cmake_minimum_required(VERSION 3.22)
project(VocesSubliminales VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Usa -DJUCE_DIR=ruta para un JUCE local; si no, se descarga la versión fijada.
if(JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
    add_subdirectory("${JUCE_DIR}" juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.4 GIT_SHALLOW ON)
    FetchContent_MakeAvailable(juce)
endif()

juce_add_plugin(VocesSubliminales
    COMPANY_NAME "Deejaycito"
    PRODUCT_NAME "Voces Subliminales - Deejaycito"
    PLUGIN_MANUFACTURER_CODE Djct
    PLUGIN_CODE VcSb
    FORMATS VST3 Standalone
    VST3_CATEGORIES Fx Spatial
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

juce_add_binary_data(VocesAssets SOURCES Resources/hero.png Resources/logo.png)

target_sources(VocesSubliminales PRIVATE Source/Processor.cpp Source/Editor.cpp Source/Presets.cpp)
target_compile_definitions(VocesSubliminales PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_DISPLAY_SPLASH_SCREEN=0)
if(MSVC)
    target_compile_options(VocesSubliminales PUBLIC /utf-8)
endif()
target_link_libraries(VocesSubliminales
    PRIVATE VocesAssets juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)

option(VOCES_TESTS "Compilar pruebas" OFF)
if(VOCES_TESTS)
    add_executable(VocesTest Tests/Test.cpp)
    target_link_libraries(VocesTest PRIVATE VocesSubliminales)
    target_include_directories(VocesTest PRIVATE Source $<TARGET_PROPERTY:VocesSubliminales,INCLUDE_DIRECTORIES>)
    target_compile_definitions(VocesTest PRIVATE $<TARGET_PROPERTY:VocesSubliminales,COMPILE_DEFINITIONS>)
endif()

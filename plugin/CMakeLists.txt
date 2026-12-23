cmake_minimum_required(VERSION 3.22)
project(Noise VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory("${JUCE_DIR}" JUCE)
juce_add_plugin(Noise COMPANY_NAME DVD BUNDLE_ID audio.dvd.noise PLUGIN_MANUFACTURER_CODE Dvds PLUGIN_CODE NsDv NEEDS_MIDI_INPUT FALSE FORMATS VST3 PRODUCT_NAME "dvd.noise" VST3_CATEGORIES Fx Other)
target_sources(Noise PRIVATE Plugin.cpp)
target_compile_definitions(Noise PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(Noise PRIVATE juce::juce_audio_utils juce::juce_recommended_config_flags)
add_executable(Check Check.cpp)
target_include_directories(Check PRIVATE "$<TARGET_PROPERTY:juce::juce_audio_utils,INTERFACE_INCLUDE_DIRECTORIES>")
target_compile_definitions(Check PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
target_link_libraries(Check PRIVATE Noise)



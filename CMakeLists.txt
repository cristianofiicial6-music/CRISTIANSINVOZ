cmake_minimum_required(VERSION 3.22)
project(CRISTIANSINVOZ VERSION 0.1.0)

if(NOT DEFINED JUCE_PATH)
    message(FATAL_ERROR "Define JUCE_PATH con la ruta local a JUCE 8.")
endif()
add_subdirectory("${JUCE_PATH}" JUCE)

juce_add_plugin(CRISTIANSINVOZ
    COMPANY_NAME "CristianSinVoz"
    BUNDLE_ID "com.cristiansinvoz.voxcleanpro"
    PLUGIN_MANUFACTURER_CODE CrSV
    PLUGIN_CODE VxCp
    FORMATS AU VST3
    PRODUCT_NAME "VOX CLEAN PRO"
    DESCRIPTION "Experimental vocal ambience reduction"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(CRISTIANSINVOZ)

target_sources(CRISTIANSINVOZ PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_features(CRISTIANSINVOZ PUBLIC cxx_std_17)
target_compile_definitions(CRISTIANSINVOZ PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
)

target_link_libraries(CRISTIANSINVOZ PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

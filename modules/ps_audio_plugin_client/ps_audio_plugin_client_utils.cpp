// What the headless wrappers need from juce_audio_processors that is not GUI: PluginHostType.
// Compiled into each format binary (the shared code never compiles juce_audio_processors here).
#define JUCE_HEADLESS_PLUGIN_CLIENT 1
#include <juce_audio_plugin_client/detail/juce_IncludeModuleHeaders.h>
#include <juce_audio_processors/utilities/juce_PluginHostType.cpp>
#include <juce_audio_processors/utilities/juce_AudioProcessorValueTreeState.cpp>   // the plug-in's parameter state (its JUCE-control attachments are guarded out)

/*
 ==============================================================================

 BEGIN_JUCE_MODULE_DECLARATION

  ID:                 ps_audio_plugin_client
  vendor:             pscodepro
  version:            9.0.6
  name:               Headless plug-in wrappers (no juce_graphics / juce_gui_*)
  description:        JUCE's VST3 / AU / AAX / Standalone wrappers built against juce_audio_processors_headless.
                      The plug-in's editor is a PsNativeEditor (a native view the wrapper attaches to the host's
                      window), never an AudioProcessorEditor.
  website:            https://philspeiser.com
  license:            AGPLv3/Commercial
  minimumCppStandard: 17

  dependencies:       juce_audio_processors_headless juce_data_structures

 END_JUCE_MODULE_DECLARATION

 PsCodePro fork. The wrappers are JUCE's own files (juce_audio_plugin_client/), compiled with
 JUCE_HEADLESS_PLUGIN_CLIENT 1: every GUI part of them is guarded by that macro and replaced by the
 PsNativeEditor host. Pick this module with `set (JUCE_PLUGIN_CLIENT_MODULE ps_audio_plugin_client)` before
 juce_add_plugin (JUCEUtils.cmake). See dev/juce-patches/README.md in PsCodePro.

 ==============================================================================
*/

#pragma once

#ifndef JUCE_HEADLESS_PLUGIN_CLIENT
 #define JUCE_HEADLESS_PLUGIN_CLIENT 1
#endif

#include <juce_audio_processors_headless/juce_audio_processors_headless.h>
#include <juce_data_structures/juce_data_structures.h>          // the VST3 wrapper keeps its private state in a ValueTree
#include <juce_audio_plugin_client/juce_audio_plugin_client.h>       // the wrappers' config macros (no code)
#if ! JUCE_MODULE_AVAILABLE_juce_audio_processors   // the GUI module declares these itself (its headers have no guards)
 namespace juce
 {
     class Image;   // PluginHostType::getHostIcon's return type: declared, never defined or called here
     // APVTS's attachments name JUCE's controls by reference only; a headless plug-in never makes one
     class Slider; class ComboBox; class Button;
     class SliderParameterAttachment; class ComboBoxParameterAttachment; class ButtonParameterAttachment;
 }
 #include <juce_audio_processors/utilities/juce_PluginHostType.h>
 #include <juce_audio_processors/utilities/juce_AudioProcessorValueTreeState.h>   // the plug-in's parameter state
#endif

#include "ps_NativeEditor.h"

/** Your plug-in's factory (as juce_audio_processors.h declares it for JUCE's own wrappers). */
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

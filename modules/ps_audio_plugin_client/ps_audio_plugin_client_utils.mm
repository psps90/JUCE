// Objective-C++ on Apple (PluginHostType reads NSRunningApplication)
#import <AppKit/AppKit.h>
#include <objc/runtime.h>
#include <objc/message.h>
#define JUCE_HEADLESS_PLUGIN_CLIENT 1
#include <juce_audio_plugin_client/detail/juce_IncludeModuleHeaders.h>
#include <juce_core/native/juce_CFHelpers_mac.h>
#include <juce_core/native/juce_ObjCHelpers_mac.h>
#include "ps_audio_plugin_client_utils.cpp"

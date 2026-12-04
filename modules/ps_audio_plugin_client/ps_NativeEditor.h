#pragma once

#include <functional>
#include <memory>

namespace juce
{

/**
    A plug-in editor without JUCE's GUI: the plug-in's own native view, which a format wrapper attaches to the
    window the host gives it. All sizes are LOGICAL (macOS points; on Windows the wrapper divides the host's
    pixels by the scale it reports through setScaleFactor).

    Lifetime: the wrapper creates one per opened editor (PsNativeEditorProvider::createNativeEditor), may ask
    getWidth / getHeight before attach (hosts size the window first), and deletes it after detach. Everything
    happens on the message thread.
*/
class PsNativeEditor
{
public:
    virtual ~PsNativeEditor() = default;

    /** Add the editor's view to the host's parent: an NSView* on macOS, an HWND on Windows. */
    virtual void attach (void* nativeParent) = 0;
    /** Take the view out of the parent again (the host closes the window, or moves the editor elsewhere). */
    virtual void detach() = 0;

    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;

    virtual bool isResizable() const { return false; }
    /** A size the host proposes (a window edge dragged): change it to the nearest size the editor takes. */
    virtual void constrainSize (int& /*width*/, int& /*height*/) const {}
    /** The host has given the view this size. */
    virtual void setSize (int /*width*/, int /*height*/) {}
    /** Windows: the scale the host reports for its window (1 = 96 dpi). macOS reads the backing scale itself. */
    virtual void setScaleFactor (float /*scale*/) {}

    /** Set by the wrapper before attach: the editor asks the host for another size (its own zoom, a resizer of
        its own). Returns true when the host has taken it; setSize then follows (or has already happened). */
    std::function<bool (int width, int height)> requestHostResize;
};

/**
    Implemented by an AudioProcessor that has a PsNativeEditor. Such a processor returns nullptr from
    createEditor() and false from hasEditor() (there is no AudioProcessorEditor in a headless build); the
    headless wrappers ask this interface instead.
*/
class PsNativeEditorProvider
{
public:
    virtual ~PsNativeEditorProvider() = default;
    virtual std::unique_ptr<PsNativeEditor> createNativeEditor() = 0;
};


} // namespace juce

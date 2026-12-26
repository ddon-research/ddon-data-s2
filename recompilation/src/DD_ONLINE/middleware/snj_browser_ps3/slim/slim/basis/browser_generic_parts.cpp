// Reconstructed from the game's DWARF debug information.
#include <new>
#include "base.h"
#include "../../../sdk/wave/apps/browser/parts/browser_toolbar.h"
#include "guibase.h"
#include "../wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TAlignedButtonWnd_Finalize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TAlignedButtonWnd_Initialize(TWnd self, slim_int in_align);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" void TAlignedButtonWnd_SetProgressMode(TWnd self, slim_bool in_progress);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TAlignedButtonWnd_SetProgressPercent(TWnd self, slim_int in_percent);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TBrowserButtonWnd_Finalize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool TBrowserButtonWnd_Initialize(TWnd self);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TToolBar TBrowserButtonWnd_ToolBar(TWnd self);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TBrowserButtonWnd_WBP(TWnd self, TEvent* in_event) __asm__("TBrowserButtonWnd_WBP");
static __attribute__((used)) slim_bool TBrowserButtonWnd_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("TBrowserButtonWnd_WBP")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TAlignedButtonWnd_WBP(TWnd self, TEvent* in_event) __asm__("TAlignedButtonWnd_WBP");
static __attribute__((used)) slim_bool TAlignedButtonWnd_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("TAlignedButtonWnd_WBP")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void TAlignedButtonWnd_ProgressUpdateTimer(TWnd self, slim_opaque in_arg) __asm__("TAlignedButtonWnd_ProgressUpdateTimer");
static __attribute__((used)) void TAlignedButtonWnd_ProgressUpdateTimer(TWnd self, slim_opaque in_arg) {
    DDON_STUB("TAlignedButtonWnd_ProgressUpdateTimer")
    /* stub */
}

using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void TAlignedButtonWnd_ProgressValidateCheckTimer(TWnd self, slim_opaque in_arg) __asm__("TAlignedButtonWnd_ProgressValidateCheckTimer");
static __attribute__((used)) void TAlignedButtonWnd_ProgressValidateCheckTimer(TWnd self, slim_opaque in_arg) {
    DDON_STUB("TAlignedButtonWnd_ProgressValidateCheckTimer")
    /* stub */
}

using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void TAlignedButtonWnd_CloseTimer(TWnd self, slim_opaque in_arg) __asm__("TAlignedButtonWnd_CloseTimer");
static __attribute__((used)) void TAlignedButtonWnd_CloseTimer(TWnd self, slim_opaque in_arg) {
    DDON_STUB("TAlignedButtonWnd_CloseTimer")
    /* stub */
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TAlignedButtonWnd_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("TAlignedButtonWnd_HandlePaint");
static __attribute__((used)) slim_bool TAlignedButtonWnd_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("TAlignedButtonWnd_HandlePaint")
    return {};
}

__attribute__((weak)) slim_bool TBrowserButtonWnd_Initialize(TWnd self) {
    DDON_STUB("TBrowserButtonWnd_Initialize")
    return {};
}

__attribute__((weak)) void TBrowserButtonWnd_Finalize(TWnd self) {
    DDON_STUB("TBrowserButtonWnd_Finalize")
    /* stub */
}

__attribute__((weak)) TToolBar TBrowserButtonWnd_ToolBar(TWnd self) {
    DDON_STUB("TBrowserButtonWnd_ToolBar")
    return {};
}

__attribute__((weak)) slim_bool TAlignedButtonWnd_Initialize(TWnd self, slim_int in_align) {
    DDON_STUB("TAlignedButtonWnd_Initialize")
    return {};
}

__attribute__((weak)) void TAlignedButtonWnd_SetProgressMode(TWnd self, slim_bool in_progress) {
    DDON_STUB("TAlignedButtonWnd_SetProgressMode")
    /* stub */
}

__attribute__((weak)) void TAlignedButtonWnd_SetProgressPercent(TWnd self, slim_int in_percent) {
    DDON_STUB("TAlignedButtonWnd_SetProgressPercent")
    /* stub */
}

__attribute__((weak)) void TAlignedButtonWnd_Finalize(TWnd self) {
    DDON_STUB("TAlignedButtonWnd_Finalize")
    /* stub */
}


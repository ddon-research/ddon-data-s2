// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "browser_toolbar.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
extern "C" void TToolBar_Delete(TToolBar self);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
extern "C" void TToolBar_Hide(TToolBar self);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
using slim_bool = unsigned int;
extern "C" slim_bool TToolBar_IsShowing(TToolBar self);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
extern "C" void TToolBar_SetFocus(TToolBar self);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
extern "C" void TToolBar_Update(TToolBar self);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TToolBar_UpdateLabel(TToolBar self, TWnd in_button);
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TToolBar_Wnd(TToolBar self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
extern "C" TToolBar ToolBar_New(TStandardBrowser in_browser);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ToolBar_WBP(TWnd in_wnd, TEvent* in_event) __asm__("ToolBar_WBP");
static __attribute__((used)) slim_bool ToolBar_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("ToolBar_WBP")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool ToolBar_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("ToolBar_HandleAction");
static __attribute__((used)) slim_bool ToolBar_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("ToolBar_HandleAction")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ToolBar_HandleGotFocus(TWnd in_wnd, TWnd in_lost, TEvent* in_event) __asm__("ToolBar_HandleGotFocus");
static __attribute__((used)) slim_bool ToolBar_HandleGotFocus(TWnd in_wnd, TWnd in_lost, TEvent* in_event) {
    DDON_STUB("ToolBar_HandleGotFocus")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ToolBar_HandleLostFocus(TWnd in_wnd, TWnd in_got, TEvent* in_event) __asm__("ToolBar_HandleLostFocus");
static __attribute__((used)) slim_bool ToolBar_HandleLostFocus(TWnd in_wnd, TWnd in_got, TEvent* in_event) {
    DDON_STUB("ToolBar_HandleLostFocus")
    return {};
}

__attribute__((weak)) TToolBar ToolBar_New(TStandardBrowser in_browser) {
    DDON_STUB("ToolBar_New")
    return {};
}

__attribute__((weak)) void TToolBar_Delete(TToolBar self) {
    DDON_STUB("TToolBar_Delete")
    /* stub */
}

__attribute__((weak)) TWnd TToolBar_Wnd(TToolBar self) {
    DDON_STUB("TToolBar_Wnd")
    return {};
}

__attribute__((weak)) void TToolBar_Update(TToolBar self) {
    DDON_STUB("TToolBar_Update")
    /* stub */
}

__attribute__((weak)) void TToolBar_Hide(TToolBar self) {
    DDON_STUB("TToolBar_Hide")
    /* stub */
}

__attribute__((weak)) slim_bool TToolBar_IsShowing(TToolBar self) {
    DDON_STUB("TToolBar_IsShowing")
    return {};
}

__attribute__((weak)) void TToolBar_SetFocus(TToolBar self) {
    DDON_STUB("TToolBar_SetFocus")
    /* stub */
}

__attribute__((weak)) void TToolBar_UpdateLabel(TToolBar self, TWnd in_button) {
    DDON_STUB("TToolBar_UpdateLabel")
    /* stub */
}


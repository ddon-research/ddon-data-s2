// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_enterurl_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "browser_urlhistory_dialog.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTEnterURLDialog = iTEnterURLDialog_;
using TEnterURLDialog = iTEnterURLDialog* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TEnterURLDialog EnterURLDialog_New(TStandardBrowser in_browser);
using iTEnterURLDialog = iTEnterURLDialog_;
using TEnterURLDialog = iTEnterURLDialog* *;
extern "C" void TEnterURLDialog_Delete(TEnterURLDialog self);
using iTEnterURLDialog = iTEnterURLDialog_;
using TEnterURLDialog = iTEnterURLDialog* *;
using slim_int = int;
extern "C" slim_int TEnterURLDialog_DoModal(TEnterURLDialog self);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool EnterURLDialog_WBP(TWnd in_wnd, TEvent* in_event) __asm__("EnterURLDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool EnterURLDialog_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("EnterURLDialog_HandleAction");
__attribute__((weak)) TEnterURLDialog EnterURLDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("EnterURLDialog_New")
    return {};
}

static __attribute__((used)) slim_bool EnterURLDialog_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("EnterURLDialog_WBP")
    return {};
}

__attribute__((weak)) void TEnterURLDialog_Delete(TEnterURLDialog self) {
    DDON_STUB("TEnterURLDialog_Delete")
    /* stub */
}

__attribute__((weak)) slim_int TEnterURLDialog_DoModal(TEnterURLDialog self) {
    DDON_STUB("TEnterURLDialog_DoModal")
    return {};
}

static __attribute__((used)) slim_bool EnterURLDialog_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("EnterURLDialog_HandleAction")
    return {};
}


// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_websearch_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTWebSearchDialog = iTWebSearchDialog_;
using TWebSearchDialog = iTWebSearchDialog* *;
extern "C" void TWebSearchDialog_Delete(TWebSearchDialog self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTWebSearchDialog = iTWebSearchDialog_;
using TWebSearchDialog = iTWebSearchDialog* *;
extern "C" TWebSearchDialog WebSearchDialog_New(TStandardBrowser in_browser);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool WebSearchDialog_WBP(TWnd in_wnd, TEvent* in_event) __asm__("WebSearchDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool WebSearchDialog_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("WebSearchDialog_HandleAction");
__attribute__((weak)) TWebSearchDialog WebSearchDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("WebSearchDialog_New")
    return {};
}

static __attribute__((used)) slim_bool WebSearchDialog_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("WebSearchDialog_WBP")
    return {};
}

__attribute__((weak)) void TWebSearchDialog_Delete(TWebSearchDialog self) {
    DDON_STUB("TWebSearchDialog_Delete")
    /* stub */
}

static __attribute__((used)) slim_bool WebSearchDialog_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("WebSearchDialog_HandleAction")
    return {};
}


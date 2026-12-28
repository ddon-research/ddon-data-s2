// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_translate_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/nf/queryfmt/queryfmt.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTTranslateDialog = iTTranslateDialog_;
using TTranslateDialog = iTTranslateDialog* *;
extern "C" void TTranslateDialog_Delete(TTranslateDialog self);
using iTTranslateDialog = iTTranslateDialog_;
using TTranslateDialog = iTTranslateDialog* *;
using slim_int = int;
extern "C" slim_int TTranslateDialog_DoModal(TTranslateDialog self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTTranslateDialog = iTTranslateDialog_;
using TTranslateDialog = iTTranslateDialog* *;
extern "C" TTranslateDialog TranslateDialog_New(TStandardBrowser in_browser);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TranslateDialog_WBP(TWnd in_wnd, TEvent* in_event) __asm__("TranslateDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TranslateDialog_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("TranslateDialog_HandleAction");
__attribute__((weak)) TTranslateDialog TranslateDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("TranslateDialog_New")
    return {};
}

static __attribute__((used)) slim_bool TranslateDialog_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TranslateDialog_WBP")
    return {};
}

__attribute__((weak)) void TTranslateDialog_Delete(TTranslateDialog self) {
    DDON_STUB("TTranslateDialog_Delete")
    /* stub */
}

__attribute__((weak)) slim_int TTranslateDialog_DoModal(TTranslateDialog self) {
    DDON_STUB("TTranslateDialog_DoModal")
    return {};
}

static __attribute__((used)) slim_bool TranslateDialog_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TranslateDialog_HandleAction")
    return {};
}


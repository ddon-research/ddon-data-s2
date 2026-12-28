// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_textsearch_dialog.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
extern "C" void TTextSearchDialog_Delete(TTextSearchDialog self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
extern "C" TTextSearchDialog TextSearchDialog_New(TStandardBrowser in_browser);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TextSearchDialogWnd_WBP(TWnd in_wnd, TEvent* in_event) __asm__("TextSearchDialogWnd_WBP");
using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
static void TTextSearchDialog_SearchPrevious(TTextSearchDialog self) __asm__("TTextSearchDialog_SearchPrevious");
using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
static void TTextSearchDialog_SearchNext(TTextSearchDialog self) __asm__("TTextSearchDialog_SearchNext");
using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
static void TTextSearchDialog_Move(TTextSearchDialog self) __asm__("TTextSearchDialog_Move");
using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
static void TTextSearchDialog_SearchText(TTextSearchDialog self) __asm__("TTextSearchDialog_SearchText");
__attribute__((weak)) TTextSearchDialog TextSearchDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("TextSearchDialog_New")
    return {};
}

static __attribute__((used)) slim_bool TextSearchDialogWnd_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TextSearchDialogWnd_WBP")
    return {};
}

__attribute__((weak)) void TTextSearchDialog_Delete(TTextSearchDialog self) {
    DDON_STUB("TTextSearchDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TTextSearchDialog_SearchPrevious(TTextSearchDialog self) {
    DDON_STUB("TTextSearchDialog_SearchPrevious")
    /* stub */
}

static __attribute__((used)) void TTextSearchDialog_SearchNext(TTextSearchDialog self) {
    DDON_STUB("TTextSearchDialog_SearchNext")
    /* stub */
}

static __attribute__((used)) void TTextSearchDialog_Move(TTextSearchDialog self) {
    DDON_STUB("TTextSearchDialog_Move")
    /* stub */
}

static __attribute__((used)) void TTextSearchDialog_SearchText(TTextSearchDialog self) {
    DDON_STUB("TTextSearchDialog_SearchText")
    /* stub */
}


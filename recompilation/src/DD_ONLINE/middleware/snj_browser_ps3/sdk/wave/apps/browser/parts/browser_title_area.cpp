// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_title_area.h"
#include "../../../../sdk/app/appmngr.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../../../../generated/shared/browser.h"
#include "../../../../../slim/slim/basis/coll.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#include "../../../../../slim/slim/www/wwwbase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_ActivateLast(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_ActivateNext(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
extern "C" void TTitleArea_ActivateNth(TTitleArea self, slim_int in_nth);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_ActivatePrev(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
extern "C" slim_int TTitleArea_ActiveTabIndex(TTitleArea self);
using TRect = TRect_;
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_BoundRect(TTitleArea self, TRect* out_rect);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_bool = unsigned int;
extern "C" slim_bool TTitleArea_CanCreateNewTab(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_ClearProgressInfo(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_Delete(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_DeleteTab(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_bool TTitleArea_NewTabWithTitle(TTitleArea self, slim_char* in_title, slim_int in_charset);
using TRect = TRect_;
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
extern "C" void TTitleArea_ReserveItemRect(TTitleArea self, slim_int in_n, TRect* out_rect);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_bool = unsigned int;
extern "C" void TTitleArea_SetSelectMode(TTitleArea self, slim_bool in_enable);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
extern "C" slim_int TTitleArea_TabNum(TTitleArea self);
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
extern "C" void TTitleArea_UpdateProgressInfo(TTitleArea self);
using TRect = TRect_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TTitleArea TitleArea_New(TWnd in_parent, TWnd in_view, TRect* in_rect, TStandardBrowser in_browser);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TitleArea_WBP(TWnd in_wnd, TEvent* in_event) __asm__("TitleArea_WBP");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static slim_bool TTitleArea_CreateTabWithTitle(TTitleArea self, slim_char* in_title, slim_int in_charset) __asm__("TTitleArea_CreateTabWithTitle");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
static void TTitleArea_DeleteTabNth(TTitleArea self, slim_int in_nth) __asm__("TTitleArea_DeleteTabNth");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
static void TTitleArea_CalcTabWidth(TTitleArea self) __asm__("TTitleArea_CalcTabWidth");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
static void TTitleArea_Update(TTitleArea self) __asm__("TTitleArea_Update");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TitleArea_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_compotype, slim_opaque in_arg, TEvent* in_event) __asm__("TitleArea_HandleAction");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TitleArea_HandleSetTitle(TWnd in_wnd, slim_int in_nth, slim_char* in_title, slim_int in_charset, slim_opaque in_userdata, TEvent* in_event) __asm__("TitleArea_HandleSetTitle");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_opaque = slim_opaque_*;
static slim_bool TitleArea_HandleNewWindow(TWnd in_wnd, slim_opaque in_userdata, TEvent* in_event) __asm__("TitleArea_HandleNewWindow");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TitleArea_HandleDeleteWindow(TWnd in_wnd, slim_int in_nth, slim_int* inout_active, slim_opaque in_userdata, TEvent* in_event) __asm__("TitleArea_HandleDeleteWindow");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TitleArea_HandleActivateWindow(TWnd in_wnd, slim_int in_nth, slim_opaque in_userdata, TEvent* in_event) __asm__("TitleArea_HandleActivateWindow");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
static void TTitleArea_ActivateTabOnlyNth(TTitleArea self, slim_int in_nth) __asm__("TTitleArea_ActivateTabOnlyNth");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_int = int;
static void TTitleArea_DeleteTabOnlyNth(TTitleArea self, slim_int in_nth) __asm__("TTitleArea_DeleteTabOnlyNth");
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static void TTitleArea_ReplaceTitleNth(TTitleArea self, slim_int in_nth, slim_char* in_title, slim_int in_charset) __asm__("TTitleArea_ReplaceTitleNth");
using slim_int = int;
using TFont = slim_int;
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using slim_bool = unsigned int;
static TFont TTitleArea_SwitchFont(TTitleArea self, slim_bool in_active) __asm__("TTitleArea_SwitchFont");
__attribute__((weak)) TTitleArea TitleArea_New(TWnd in_parent, TWnd in_view, TRect* in_rect, TStandardBrowser in_browser) {
    DDON_STUB("TitleArea_New")
    return {};
}

static __attribute__((used)) slim_bool TitleArea_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TitleArea_WBP")
    return {};
}

static __attribute__((used)) slim_bool TTitleArea_CreateTabWithTitle(TTitleArea self, slim_char* in_title, slim_int in_charset) {
    DDON_STUB("TTitleArea_CreateTabWithTitle")
    return {};
}

__attribute__((weak)) void TTitleArea_ActivateNth(TTitleArea self, slim_int in_nth) {
    DDON_STUB("TTitleArea_ActivateNth")
    /* stub */
}

__attribute__((weak)) void TTitleArea_Delete(TTitleArea self) {
    DDON_STUB("TTitleArea_Delete")
    /* stub */
}

__attribute__((weak)) slim_bool TTitleArea_CanCreateNewTab(TTitleArea self) {
    DDON_STUB("TTitleArea_CanCreateNewTab")
    return {};
}

__attribute__((weak)) slim_int TTitleArea_TabNum(TTitleArea self) {
    DDON_STUB("TTitleArea_TabNum")
    return {};
}

__attribute__((weak)) slim_bool TTitleArea_NewTabWithTitle(TTitleArea self, slim_char* in_title, slim_int in_charset) {
    DDON_STUB("TTitleArea_NewTabWithTitle")
    return {};
}

__attribute__((weak)) void TTitleArea_DeleteTab(TTitleArea self) {
    DDON_STUB("TTitleArea_DeleteTab")
    /* stub */
}

static __attribute__((used)) void TTitleArea_DeleteTabNth(TTitleArea self, slim_int in_nth) {
    DDON_STUB("TTitleArea_DeleteTabNth")
    /* stub */
}

static __attribute__((used)) void TTitleArea_CalcTabWidth(TTitleArea self) {
    DDON_STUB("TTitleArea_CalcTabWidth")
    /* stub */
}

static __attribute__((used)) void TTitleArea_Update(TTitleArea self) {
    DDON_STUB("TTitleArea_Update")
    /* stub */
}

__attribute__((weak)) void TTitleArea_ActivatePrev(TTitleArea self) {
    DDON_STUB("TTitleArea_ActivatePrev")
    /* stub */
}

__attribute__((weak)) void TTitleArea_ActivateNext(TTitleArea self) {
    DDON_STUB("TTitleArea_ActivateNext")
    /* stub */
}

__attribute__((weak)) void TTitleArea_ActivateLast(TTitleArea self) {
    DDON_STUB("TTitleArea_ActivateLast")
    /* stub */
}

slim_int TTitleArea_ActiveTabIndex(TTitleArea self) {
    return (*self)->fActiveTabIndex;
}

__attribute__((weak)) void TTitleArea_BoundRect(TTitleArea self, TRect* out_rect) {
    DDON_STUB("TTitleArea_BoundRect")
    /* stub */
}

__attribute__((weak)) void TTitleArea_ReserveItemRect(TTitleArea self, slim_int in_n, TRect* out_rect) {
    DDON_STUB("TTitleArea_ReserveItemRect")
    /* stub */
}

__attribute__((weak)) void TTitleArea_SetSelectMode(TTitleArea self, slim_bool in_enable) {
    DDON_STUB("TTitleArea_SetSelectMode")
    /* stub */
}

__attribute__((weak)) void TTitleArea_ClearProgressInfo(TTitleArea self) {
    DDON_STUB("TTitleArea_ClearProgressInfo")
    /* stub */
}

__attribute__((weak)) void TTitleArea_UpdateProgressInfo(TTitleArea self) {
    DDON_STUB("TTitleArea_UpdateProgressInfo")
    /* stub */
}

static __attribute__((used)) slim_bool TitleArea_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_compotype, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TitleArea_HandleAction")
    return {};
}

static __attribute__((used)) slim_bool TitleArea_HandleSetTitle(TWnd in_wnd, slim_int in_nth, slim_char* in_title, slim_int in_charset, slim_opaque in_userdata, TEvent* in_event) {
    DDON_STUB("TitleArea_HandleSetTitle")
    return {};
}

static __attribute__((used)) slim_bool TitleArea_HandleNewWindow(TWnd in_wnd, slim_opaque in_userdata, TEvent* in_event) {
    DDON_STUB("TitleArea_HandleNewWindow")
    return {};
}

static __attribute__((used)) slim_bool TitleArea_HandleDeleteWindow(TWnd in_wnd, slim_int in_nth, slim_int* inout_active, slim_opaque in_userdata, TEvent* in_event) {
    DDON_STUB("TitleArea_HandleDeleteWindow")
    return {};
}

static __attribute__((used)) slim_bool TitleArea_HandleActivateWindow(TWnd in_wnd, slim_int in_nth, slim_opaque in_userdata, TEvent* in_event) {
    DDON_STUB("TitleArea_HandleActivateWindow")
    return {};
}

static __attribute__((used)) void TTitleArea_ActivateTabOnlyNth(TTitleArea self, slim_int in_nth) {
    DDON_STUB("TTitleArea_ActivateTabOnlyNth")
    /* stub */
}

static __attribute__((used)) void TTitleArea_DeleteTabOnlyNth(TTitleArea self, slim_int in_nth) {
    DDON_STUB("TTitleArea_DeleteTabOnlyNth")
    /* stub */
}

static __attribute__((used)) void TTitleArea_ReplaceTitleNth(TTitleArea self, slim_int in_nth, slim_char* in_title, slim_int in_charset) {
    DDON_STUB("TTitleArea_ReplaceTitleNth")
    /* stub */
}

static __attribute__((used)) TFont TTitleArea_SwitchFont(TTitleArea self, slim_bool in_active) {
    DDON_STUB("TTitleArea_SwitchFont")
    return {};
}


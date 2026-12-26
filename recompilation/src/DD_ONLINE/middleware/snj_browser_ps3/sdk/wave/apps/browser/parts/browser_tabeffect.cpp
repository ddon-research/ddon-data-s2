// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_tabeffect.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_RolldownScreen(TStandardBrowser self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TTabMenuButtonWnd_Finalize(TWnd self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool TTabMenuButtonWnd_Initialize(TWnd self, TStandardBrowser in_browser);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TTabMenuButtonWnd_Update(TWnd self);
using TRect = TRect_;
using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TTabSelectWnd_BorderRectNth(TTabSelectWnd self, slim_int in_n, TRect* out_rect);
using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
extern "C" void TTabSelectWnd_Delete(TTabSelectWnd self);
using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TTabSelectWnd_DoModal(TTabSelectWnd self);
using slim_word = unsigned int;
using TColor = slim_word;
using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
extern "C" void TTabSelectWnd_SetBorderColor(TTabSelectWnd self, TColor in_color);
using TRect = TRect_;
using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TTabSelectWnd_SetBorderRectNth(TTabSelectWnd self, slim_int in_n, TRect* in_rect);
using TRect = TRect_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
using slim_int = int;
extern "C" TTabSelectWnd TabSelectWnd_New(TStandardBrowser in_browser, TRect* in_base_rect, slim_int* in_border_size);

using iTTabSelectWnd = iTTabSelectWnd_;
static void iTTabSelectWnd_Tidy(iTTabSelectWnd* iself) __asm__("iTTabSelectWnd_Tidy");
static __attribute__((used)) void iTTabSelectWnd_Tidy(iTTabSelectWnd* iself) {
    DDON_STUB("iTTabSelectWnd_Tidy")
    /* stub */
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TTabSelectWnd_Item_UserBehaviorProc(TWnd self, TEvent* in_event) __asm__("TTabSelectWnd_Item_UserBehaviorProc");
static __attribute__((used)) slim_bool TTabSelectWnd_Item_UserBehaviorProc(TWnd self, TEvent* in_event) {
    DDON_STUB("TTabSelectWnd_Item_UserBehaviorProc")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TTabSelectWnd_UserBehaviorProc(TWnd self, TEvent* in_event) __asm__("TTabSelectWnd_UserBehaviorProc");
static __attribute__((used)) slim_bool TTabSelectWnd_UserBehaviorProc(TWnd self, TEvent* in_event) {
    DDON_STUB("TTabSelectWnd_UserBehaviorProc")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void iTTabSelectWnd_PopupTimer(TWnd self, slim_opaque in_arg) __asm__("iTTabSelectWnd_PopupTimer");
static __attribute__((used)) void iTTabSelectWnd_PopupTimer(TWnd self, slim_opaque in_arg) {
    DDON_STUB("iTTabSelectWnd_PopupTimer")
    /* stub */
}

using slim_object = void*;
using TWnd = slim_object;
static void TTabSelectWnd_UpdateFrameStyle(TWnd self) __asm__("TTabSelectWnd_UpdateFrameStyle");
static __attribute__((used)) void TTabSelectWnd_UpdateFrameStyle(TWnd self) {
    DDON_STUB("TTabSelectWnd_UpdateFrameStyle")
    /* stub */
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TTabSelectWnd_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("TTabSelectWnd_HandlePaint");
static __attribute__((used)) slim_bool TTabSelectWnd_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("TTabSelectWnd_HandlePaint")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TTabSelectWnd_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifires, TEvent* in_event) __asm__("TTabSelectWnd_HandleKeyPress");
static __attribute__((used)) slim_bool TTabSelectWnd_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifires, TEvent* in_event) {
    DDON_STUB("TTabSelectWnd_HandleKeyPress")
    return {};
}

using slim_handle = slim_handle_*;
using TTabSelectWnd = slim_handle;
using slim_int = int;
static slim_int TTabSelectWnd_SubMenuOpen(TTabSelectWnd self) __asm__("TTabSelectWnd_SubMenuOpen");
static __attribute__((used)) slim_int TTabSelectWnd_SubMenuOpen(TTabSelectWnd self) {
    DDON_STUB("TTabSelectWnd_SubMenuOpen")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabSelectWnd_Submenu_WBP(TWnd self, TEvent* in_event) __asm__("TabSelectWnd_Submenu_WBP");
static __attribute__((used)) slim_bool TabSelectWnd_Submenu_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("TabSelectWnd_Submenu_WBP")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TabSelectWnd_Submenu_HandleAction(TWnd self, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("TabSelectWnd_Submenu_HandleAction");
static __attribute__((used)) slim_bool TabSelectWnd_Submenu_HandleAction(TWnd self, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TabSelectWnd_Submenu_HandleAction")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TabSelectWnd_Submenu_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("TabSelectWnd_Submenu_HandleKeyPress");
static __attribute__((used)) slim_bool TabSelectWnd_Submenu_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("TabSelectWnd_Submenu_HandleKeyPress")
    return {};
}

__attribute__((weak)) TTabSelectWnd TabSelectWnd_New(TStandardBrowser in_browser, TRect* in_base_rect, slim_int* in_border_size) {
    DDON_STUB("TabSelectWnd_New")
    return {};
}

__attribute__((weak)) void TTabSelectWnd_Delete(TTabSelectWnd self) {
    DDON_STUB("TTabSelectWnd_Delete")
    /* stub */
}

__attribute__((weak)) void TTabSelectWnd_SetBorderColor(TTabSelectWnd self, TColor in_color) {
    DDON_STUB("TTabSelectWnd_SetBorderColor")
    /* stub */
}

__attribute__((weak)) slim_bool TTabSelectWnd_BorderRectNth(TTabSelectWnd self, slim_int in_n, TRect* out_rect) {
    DDON_STUB("TTabSelectWnd_BorderRectNth")
    return {};
}

__attribute__((weak)) slim_bool TTabSelectWnd_SetBorderRectNth(TTabSelectWnd self, slim_int in_n, TRect* in_rect) {
    DDON_STUB("TTabSelectWnd_SetBorderRectNth")
    return {};
}

__attribute__((weak)) slim_opaque TTabSelectWnd_DoModal(TTabSelectWnd self) {
    DDON_STUB("TTabSelectWnd_DoModal")
    return {};
}

__attribute__((weak)) slim_bool TTabMenuButtonWnd_Initialize(TWnd self, TStandardBrowser in_browser) {
    DDON_STUB("TTabMenuButtonWnd_Initialize")
    return {};
}

__attribute__((weak)) void TTabMenuButtonWnd_Finalize(TWnd self) {
    DDON_STUB("TTabMenuButtonWnd_Finalize")
    /* stub */
}

__attribute__((weak)) void TTabMenuButtonWnd_Update(TWnd self) {
    DDON_STUB("TTabMenuButtonWnd_Update")
    /* stub */
}

void TStandardBrowser_RolldownScreen(TStandardBrowser self) {
}


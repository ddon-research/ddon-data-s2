// Reconstructed from the game's DWARF debug information.
#include <new>
#include "tabbed_menu_handler.h"
#include "../../../../slim/slim/basis/base.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "tbmnhndl.h"
#include "../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
extern "C" slim_int TTabbedMenuHandler_CurrentSelectedItemIndex(TTabbedMenuHandler self);
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
extern "C" void TTabbedMenuHandler_Delete(TTabbedMenuHandler self);
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" void TTabbedMenuHandler_EnableItem(TTabbedMenuHandler self, slim_int in_idx, slim_bool enable);
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
extern "C" void TTabbedMenuHandler_SetItemFlag(TTabbedMenuHandler self, slim_int in_idx, slim_int in_flag);
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
extern "C" void TTabbedMenuHandler_Update(TTabbedMenuHandler self);
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using TWave = TWave_;
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" TTabbedMenuHandler TabbedMenuHandler_New(TTabbedMenuInfo* in_menu_info, TWave* in_wave, TWnd in_wnd, slim_opaque in_user_data);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabbedMenuHandler_WBP(TWnd in_wnd, TEvent* in_event) __asm__("TabbedMenuHandler_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabbedMenuHandler_ListWBP(TWnd in_list, TEvent* in_event) __asm__("TabbedMenuHandler_ListWBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabbedMenuHandler_HelpAreaWBP(TWnd in_area, TEvent* in_event) __asm__("TabbedMenuHandler_HelpAreaWBP");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static void TTabbedMenuHandler_SetActiveTab(TTabbedMenuHandler self, slim_int in_nth, slim_bool in_set_caret_top) __asm__("TTabbedMenuHandler_SetActiveTab");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabbedMenuHandler_HelpAreaHandlePaint(TWnd in_area, TGraphics* in_g, TEvent* in_event) __asm__("TabbedMenuHandler_HelpAreaHandlePaint");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TabbedMenuHandler_ListHandleAction(TWnd in_list, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("TabbedMenuHandler_ListHandleAction");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TabbedMenuHandler_ListHandleMouseDown(TWnd in_list, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TabbedMenuHandler_ListHandleMouseDown");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TabbedMenuHandler_ListHandleMouseUp(TWnd in_list, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TabbedMenuHandler_ListHandleMouseUp");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabbedMenuHandler_ListHandleGotFocus(TWnd in_list, TWnd in_lost, TEvent* in_event) __asm__("TabbedMenuHandler_ListHandleGotFocus");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
static void TTabbedMenuHandler_ProceedListCaret(TTabbedMenuHandler self, slim_int in_page, slim_int in_idx, slim_int in_dir) __asm__("TTabbedMenuHandler_ProceedListCaret");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
static void TTabbedMenuHandler_HandleMenuActionAt(TTabbedMenuHandler self, slim_int in_page, slim_int in_idx) __asm__("TTabbedMenuHandler_HandleMenuActionAt");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
static void TTabbedMenuHandler_UpdateListImage(TTabbedMenuHandler self, slim_int in_nth) __asm__("TTabbedMenuHandler_UpdateListImage");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
static void TTabbedMenuHandler_UpdateHelpArea(TTabbedMenuHandler self, slim_int in_page, slim_int in_idx) __asm__("TTabbedMenuHandler_UpdateHelpArea");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TTabbedMenuHandler_HandleMenuAction(TTabbedMenuHandler self, slim_int in_action_id) __asm__("TTabbedMenuHandler_HandleMenuAction");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
static void TTabbedMenuHandler_ActivateNext(TTabbedMenuHandler self) __asm__("TTabbedMenuHandler_ActivateNext");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
static void TTabbedMenuHandler_ActivatePrev(TTabbedMenuHandler self) __asm__("TTabbedMenuHandler_ActivatePrev");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
static void TTabbedMenuHandler_CloseDialog(TTabbedMenuHandler self) __asm__("TTabbedMenuHandler_CloseDialog");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TabbedMenuHandler_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("TabbedMenuHandler_HandleAction");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TabbedMenuHandler_HandleBeginDialog(TWnd in_wnd, TEvent* in_event) __asm__("TabbedMenuHandler_HandleBeginDialog");
__attribute__((weak)) TTabbedMenuHandler TabbedMenuHandler_New(TTabbedMenuInfo* in_menu_info, TWave* in_wave, TWnd in_wnd, slim_opaque in_user_data) {
    DDON_STUB("TabbedMenuHandler_New")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_WBP(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_WBP")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_ListWBP(TWnd in_list, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_ListWBP")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_HelpAreaWBP(TWnd in_area, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_HelpAreaWBP")
    return {};
}

__attribute__((weak)) void TTabbedMenuHandler_Delete(TTabbedMenuHandler self) {
    DDON_STUB("TTabbedMenuHandler_Delete")
    /* stub */
}

__attribute__((weak)) void TTabbedMenuHandler_Update(TTabbedMenuHandler self) {
    DDON_STUB("TTabbedMenuHandler_Update")
    /* stub */
}

static __attribute__((used)) void TTabbedMenuHandler_SetActiveTab(TTabbedMenuHandler self, slim_int in_nth, slim_bool in_set_caret_top) {
    DDON_STUB("TTabbedMenuHandler_SetActiveTab")
    /* stub */
}

__attribute__((weak)) void TTabbedMenuHandler_EnableItem(TTabbedMenuHandler self, slim_int in_idx, slim_bool enable) {
    DDON_STUB("TTabbedMenuHandler_EnableItem")
    /* stub */
}

__attribute__((weak)) void TTabbedMenuHandler_SetItemFlag(TTabbedMenuHandler self, slim_int in_idx, slim_int in_flag) {
    DDON_STUB("TTabbedMenuHandler_SetItemFlag")
    /* stub */
}

__attribute__((weak)) slim_int TTabbedMenuHandler_CurrentSelectedItemIndex(TTabbedMenuHandler self) {
    DDON_STUB("TTabbedMenuHandler_CurrentSelectedItemIndex")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_HelpAreaHandlePaint(TWnd in_area, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_HelpAreaHandlePaint")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_ListHandleAction(TWnd in_list, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_ListHandleAction")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_ListHandleMouseDown(TWnd in_list, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_ListHandleMouseDown")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_ListHandleMouseUp(TWnd in_list, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_ListHandleMouseUp")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_ListHandleGotFocus(TWnd in_list, TWnd in_lost, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_ListHandleGotFocus")
    return {};
}

static __attribute__((used)) void TTabbedMenuHandler_ProceedListCaret(TTabbedMenuHandler self, slim_int in_page, slim_int in_idx, slim_int in_dir) {
    DDON_STUB("TTabbedMenuHandler_ProceedListCaret")
    /* stub */
}

static __attribute__((used)) void TTabbedMenuHandler_HandleMenuActionAt(TTabbedMenuHandler self, slim_int in_page, slim_int in_idx) {
    DDON_STUB("TTabbedMenuHandler_HandleMenuActionAt")
    /* stub */
}

static __attribute__((used)) void TTabbedMenuHandler_UpdateListImage(TTabbedMenuHandler self, slim_int in_nth) {
    DDON_STUB("TTabbedMenuHandler_UpdateListImage")
    /* stub */
}

static __attribute__((used)) void TTabbedMenuHandler_UpdateHelpArea(TTabbedMenuHandler self, slim_int in_page, slim_int in_idx) {
    DDON_STUB("TTabbedMenuHandler_UpdateHelpArea")
    /* stub */
}

static __attribute__((used)) slim_bool TTabbedMenuHandler_HandleMenuAction(TTabbedMenuHandler self, slim_int in_action_id) {
    DDON_STUB("TTabbedMenuHandler_HandleMenuAction")
    return {};
}

static __attribute__((used)) void TTabbedMenuHandler_ActivateNext(TTabbedMenuHandler self) {
    DDON_STUB("TTabbedMenuHandler_ActivateNext")
    /* stub */
}

static __attribute__((used)) void TTabbedMenuHandler_ActivatePrev(TTabbedMenuHandler self) {
    DDON_STUB("TTabbedMenuHandler_ActivatePrev")
    /* stub */
}

static __attribute__((used)) void TTabbedMenuHandler_CloseDialog(TTabbedMenuHandler self) {
    DDON_STUB("TTabbedMenuHandler_CloseDialog")
    /* stub */
}

static __attribute__((used)) slim_bool TabbedMenuHandler_HandleAction(TWnd in_wnd, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_HandleAction")
    return {};
}

static __attribute__((used)) slim_bool TabbedMenuHandler_HandleBeginDialog(TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TabbedMenuHandler_HandleBeginDialog")
    return {};
}


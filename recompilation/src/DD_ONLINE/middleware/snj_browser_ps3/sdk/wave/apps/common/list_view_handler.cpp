// Reconstructed from the game's DWARF debug information.
#include <new>
#include "list_view_handler.h"
#include "../../../../slim/slim/basis/base.h"
#include "../../../../slim/slim/codec/codec.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "listhndl.h"
#include "../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool ListViewHandler_DialogWBP(TWnd in_dialog, TEvent* in_event);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using TListViewInfo = TListViewInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" TListViewHandler ListViewHandler_New(TListViewInfo* in_listview_info, TWnd in_dialog, TWnd in_table, slim_opaque in_data_list, slim_opaque in_owner);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
extern "C" slim_int TListViewHandler_CurrentListCaret(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
extern "C" slim_int TListViewHandler_CurrentPage(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
extern "C" slim_int TListViewHandler_CurrentSelectedIndex(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TListViewHandler_DataList(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
extern "C" void TListViewHandler_Delete(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using TListViewInfo = TListViewInfo_;
extern "C" TListViewInfo* TListViewHandler_ListViewInfo(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
extern "C" void TListViewHandler_MoveListCaret(TListViewHandler self, slim_int in_org_idx, slim_int in_dir);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TListViewHandler_Owner(TListViewHandler self);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
extern "C" void TListViewHandler_SetListCaret(TListViewHandler self, slim_int in_idx);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_bool = unsigned int;
extern "C" void TListViewHandler_SetMenuIconToCellInfo(TListViewHandler self, TTableCompoCellInfo* out_cell_info, slim_bool in_row_is_selected);
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
extern "C" void TListViewHandler_Update(TListViewHandler self);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ListViewHandler_TableWBP(TWnd in_table, TEvent* in_event) __asm__("ListViewHandler_TableWBP");
static __attribute__((used)) slim_bool ListViewHandler_TableWBP(TWnd in_table, TEvent* in_event) {
    DDON_STUB("ListViewHandler_TableWBP")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static slim_int TListViewHandler_CurrentPageNum(TListViewHandler self) __asm__("TListViewHandler_CurrentPageNum");
static __attribute__((used)) slim_int TListViewHandler_CurrentPageNum(TListViewHandler self) {
    DDON_STUB("TListViewHandler_CurrentPageNum")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
static void TListViewHandler_CloseDialog(TListViewHandler self) __asm__("TListViewHandler_CloseDialog");
static __attribute__((used)) void TListViewHandler_CloseDialog(TListViewHandler self) {
    DDON_STUB("TListViewHandler_CloseDialog")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
static void TListViewHandler_ProcessEmptyList(TListViewHandler self) __asm__("TListViewHandler_ProcessEmptyList");
static __attribute__((used)) void TListViewHandler_ProcessEmptyList(TListViewHandler self) {
    DDON_STUB("TListViewHandler_ProcessEmptyList")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static slim_int TListViewHandler_ItemNumOf(TListViewHandler self, slim_int in_page) __asm__("TListViewHandler_ItemNumOf");
static __attribute__((used)) slim_int TListViewHandler_ItemNumOf(TListViewHandler self, slim_int in_page) {
    DDON_STUB("TListViewHandler_ItemNumOf")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static void TListViewHandler_SetActiveTab(TListViewHandler self, slim_int in_nth, slim_bool in_set_caret_top) __asm__("TListViewHandler_SetActiveTab");
static __attribute__((used)) void TListViewHandler_SetActiveTab(TListViewHandler self, slim_int in_nth, slim_bool in_set_caret_top) {
    DDON_STUB("TListViewHandler_SetActiveTab")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static void TListViewHandler_UpdateInfoAt(TListViewHandler self, slim_int in_item_idx) __asm__("TListViewHandler_UpdateInfoAt");
static __attribute__((used)) void TListViewHandler_UpdateInfoAt(TListViewHandler self, slim_int in_item_idx) {
    DDON_STUB("TListViewHandler_UpdateInfoAt")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static slim_int TListViewHandler_ItemNumOfCurrentPage(TListViewHandler self) __asm__("TListViewHandler_ItemNumOfCurrentPage");
static __attribute__((used)) slim_int TListViewHandler_ItemNumOfCurrentPage(TListViewHandler self) {
    DDON_STUB("TListViewHandler_ItemNumOfCurrentPage")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static slim_int TListViewHandler_ScrolledPosTopCaretIndex(TListViewHandler self) __asm__("TListViewHandler_ScrolledPosTopCaretIndex");
static __attribute__((used)) slim_int TListViewHandler_ScrolledPosTopCaretIndex(TListViewHandler self) {
    DDON_STUB("TListViewHandler_ScrolledPosTopCaretIndex")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool ListViewHandler_DialogHandleAction(TWnd in_dialog, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("ListViewHandler_DialogHandleAction");
static __attribute__((used)) slim_bool ListViewHandler_DialogHandleAction(TWnd in_dialog, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("ListViewHandler_DialogHandleAction")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ListViewHandler_DialogHandleBeginDialog(TWnd in_dialog, TEvent* in_event) __asm__("ListViewHandler_DialogHandleBeginDialog");
static __attribute__((used)) slim_bool ListViewHandler_DialogHandleBeginDialog(TWnd in_dialog, TEvent* in_event) {
    DDON_STUB("ListViewHandler_DialogHandleBeginDialog")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ListViewHandler_DialogHandleActivate(TWnd in_dialog, TWnd in_wnd, TEvent* in_event) __asm__("ListViewHandler_DialogHandleActivate");
static __attribute__((used)) slim_bool ListViewHandler_DialogHandleActivate(TWnd in_dialog, TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("ListViewHandler_DialogHandleActivate")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ListViewHandler_DialogHandleDeactivate(TWnd in_dialog, TWnd in_wnd, TEvent* in_event) __asm__("ListViewHandler_DialogHandleDeactivate");
static __attribute__((used)) slim_bool ListViewHandler_DialogHandleDeactivate(TWnd in_dialog, TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("ListViewHandler_DialogHandleDeactivate")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool ListViewHandler_TableHandleMouseDown(TWnd in_table, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("ListViewHandler_TableHandleMouseDown");
static __attribute__((used)) slim_bool ListViewHandler_TableHandleMouseDown(TWnd in_table, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("ListViewHandler_TableHandleMouseDown")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool ListViewHandler_TableHandleMouseUp(TWnd in_table, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("ListViewHandler_TableHandleMouseUp");
static __attribute__((used)) slim_bool ListViewHandler_TableHandleMouseUp(TWnd in_table, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("ListViewHandler_TableHandleMouseUp")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool ListViewHandler_TableHandleMouseOperation(TWnd in_table, slim_int in_x, slim_int in_y, slim_bool in_do_execution) __asm__("ListViewHandler_TableHandleMouseOperation");
static __attribute__((used)) slim_bool ListViewHandler_TableHandleMouseOperation(TWnd in_table, slim_int in_x, slim_int in_y, slim_bool in_do_execution) {
    DDON_STUB("ListViewHandler_TableHandleMouseOperation")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TListViewHandler_CanSetListCaret(TListViewHandler self, slim_int in_idx) __asm__("TListViewHandler_CanSetListCaret");
static __attribute__((used)) slim_bool TListViewHandler_CanSetListCaret(TListViewHandler self, slim_int in_idx) {
    DDON_STUB("TListViewHandler_CanSetListCaret")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static void TListViewHandler_OpenMenuAt(TListViewHandler self, slim_int in_item_idx) __asm__("TListViewHandler_OpenMenuAt");
static __attribute__((used)) void TListViewHandler_OpenMenuAt(TListViewHandler self, slim_int in_item_idx) {
    DDON_STUB("TListViewHandler_OpenMenuAt")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static void TListViewHandler_ExecuteAt(TListViewHandler self, slim_int in_item_idx) __asm__("TListViewHandler_ExecuteAt");
static __attribute__((used)) void TListViewHandler_ExecuteAt(TListViewHandler self, slim_int in_item_idx) {
    DDON_STUB("TListViewHandler_ExecuteAt")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_int = int;
static slim_int TListViewHandler_CurrentItemNum(TListViewHandler self) __asm__("TListViewHandler_CurrentItemNum");
static __attribute__((used)) slim_int TListViewHandler_CurrentItemNum(TListViewHandler self) {
    DDON_STUB("TListViewHandler_CurrentItemNum")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TListViewHandler_HandleAction(TListViewHandler self, slim_int in_action_id) __asm__("TListViewHandler_HandleAction");
static __attribute__((used)) slim_bool TListViewHandler_HandleAction(TListViewHandler self, slim_int in_action_id) {
    DDON_STUB("TListViewHandler_HandleAction")
    return {};
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
static void TListViewHandler_ActivateNext(TListViewHandler self) __asm__("TListViewHandler_ActivateNext");
static __attribute__((used)) void TListViewHandler_ActivateNext(TListViewHandler self) {
    DDON_STUB("TListViewHandler_ActivateNext")
    /* stub */
}

using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
static void TListViewHandler_ActivatePrev(TListViewHandler self) __asm__("TListViewHandler_ActivatePrev");
static __attribute__((used)) void TListViewHandler_ActivatePrev(TListViewHandler self) {
    DDON_STUB("TListViewHandler_ActivatePrev")
    /* stub */
}

__attribute__((weak)) TListViewHandler ListViewHandler_New(TListViewInfo* in_listview_info, TWnd in_dialog, TWnd in_table, slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("ListViewHandler_New")
    return {};
}

__attribute__((weak)) slim_bool ListViewHandler_DialogWBP(TWnd in_dialog, TEvent* in_event) {
    DDON_STUB("ListViewHandler_DialogWBP")
    return {};
}

__attribute__((weak)) void TListViewHandler_Delete(TListViewHandler self) {
    DDON_STUB("TListViewHandler_Delete")
    /* stub */
}

__attribute__((weak)) slim_int TListViewHandler_CurrentPage(TListViewHandler self) {
    DDON_STUB("TListViewHandler_CurrentPage")
    return {};
}

__attribute__((weak)) slim_int TListViewHandler_CurrentListCaret(TListViewHandler self) {
    DDON_STUB("TListViewHandler_CurrentListCaret")
    return {};
}

__attribute__((weak)) slim_int TListViewHandler_CurrentSelectedIndex(TListViewHandler self) {
    DDON_STUB("TListViewHandler_CurrentSelectedIndex")
    return {};
}

__attribute__((weak)) slim_opaque TListViewHandler_DataList(TListViewHandler self) {
    DDON_STUB("TListViewHandler_DataList")
    return {};
}

__attribute__((weak)) slim_opaque TListViewHandler_Owner(TListViewHandler self) {
    DDON_STUB("TListViewHandler_Owner")
    return {};
}

__attribute__((weak)) TListViewInfo* TListViewHandler_ListViewInfo(TListViewHandler self) {
    DDON_STUB("TListViewHandler_ListViewInfo")
    return nullptr;
}

__attribute__((weak)) void TListViewHandler_Update(TListViewHandler self) {
    DDON_STUB("TListViewHandler_Update")
    /* stub */
}

__attribute__((weak)) void TListViewHandler_SetListCaret(TListViewHandler self, slim_int in_idx) {
    DDON_STUB("TListViewHandler_SetListCaret")
    /* stub */
}

__attribute__((weak)) void TListViewHandler_MoveListCaret(TListViewHandler self, slim_int in_org_idx, slim_int in_dir) {
    DDON_STUB("TListViewHandler_MoveListCaret")
    /* stub */
}

void TListViewHandler_SetMenuIconToCellInfo(TListViewHandler self, TTableCompoCellInfo* out_cell_info, slim_bool in_row_is_selected) {
}


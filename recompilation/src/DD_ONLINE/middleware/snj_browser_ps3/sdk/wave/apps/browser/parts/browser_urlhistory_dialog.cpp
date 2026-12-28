// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_urlhistory_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "browser_enterurl_dialog.h"
#include "../../../../../slim/slim/codec/codec.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../../common/list_view_handler.h"
#include "../../common/listhndl.h"
#include "../stdbrwsr.h"
#include "../../common/tabbed_menu_handler.h"
#include "../../common/tbmnhndl.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
extern "C" void TURLHistoryDialog_Delete(TURLHistoryDialog self);
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
extern "C" void TURLHistoryDialog_DoModal(TURLHistoryDialog self);

using TRect = TRect_;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using TURLHistorySubmenu = TURLHistorySubmenu_;
using TWave = TWave_;
static TURLHistorySubmenu* URLHistorySubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TURLHistoryDialog in_dialog) __asm__("URLHistorySubmenu_New");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool URLHistoryDialog_WBP(TWnd self, TEvent* in_event) __asm__("URLHistoryDialog_WBP");
using TURLHistorySubmenu = TURLHistorySubmenu_;
static void TURLHistorySubmenu_Delete(TURLHistorySubmenu* self) __asm__("TURLHistorySubmenu_Delete");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
static void TURLHistoryDialog_DeleteURLStringBuffer(TURLHistoryDialog self) __asm__("TURLHistoryDialog_DeleteURLStringBuffer");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using slim_object = void*;
using TWnd = slim_object;
static TWnd TURLHistoryDialog_Wnd(TURLHistoryDialog self) __asm__("TURLHistoryDialog_Wnd");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool URLHistoryDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("URLHistoryDialog_HandlePaint");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void URLHistorySubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("URLHistorySubmenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void URLHistorySubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("URLHistorySubmenu_SetupItemProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void URLHistorySubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("URLHistorySubmenu_CloseProc");
using TURLHistorySubmenu = TURLHistorySubmenu_;
static void TURLHistorySubmenu_EndDialog(TURLHistorySubmenu* self) __asm__("TURLHistorySubmenu_EndDialog");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using slim_int = int;
static slim_int TURLHistoryDialog_DoModalDeleteHistory(TURLHistoryDialog self, slim_int in_nth) __asm__("TURLHistoryDialog_DoModalDeleteHistory");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using slim_int = int;
static slim_int TURLHistoryDialog_Items(TURLHistoryDialog self) __asm__("TURLHistoryDialog_Items");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
static void TURLHistoryDialog_EndDialog(TURLHistoryDialog self) __asm__("TURLHistoryDialog_EndDialog");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TURLHistoryDialog_DeleteURLHistory(TURLHistoryDialog self, slim_int in_nth) __asm__("TURLHistoryDialog_DeleteURLHistory");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
static void TURLHistoryDialog_EndDeleteDialog(TURLHistoryDialog self) __asm__("TURLHistoryDialog_EndDeleteDialog");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
static void TURLHistoryDialog_DeleteAllURLHistorys(TURLHistoryDialog self) __asm__("TURLHistoryDialog_DeleteAllURLHistorys");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
static void TURLHistoryDialog_Update(TURLHistoryDialog self) __asm__("TURLHistoryDialog_Update");
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool URLHistoryDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("URLHistoryDialog_TableCompoSetupProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void URLHistoryDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("URLHistoryDialog_ExecuteAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void URLHistoryDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_arg, slim_int in_item_idx) __asm__("URLHistoryDialog_OpenMenuAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void URLHistoryDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_arg, slim_int in_item_idx) __asm__("URLHistoryDialog_UpdateInfoAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int URLHistoryDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("URLHistoryDialog_ItemNumProc");
using slim_opaque = slim_opaque_*;
static void URLHistoryDialog_CloseDialogProc(slim_opaque in_owner) __asm__("URLHistoryDialog_CloseDialogProc");
using slim_opaque = slim_opaque_*;
static void URLHistoryDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("URLHistoryDialog_ProcessEmptyListProc");
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using slim_int = int;
static void TURLHistoryDialog_UpdateInfoLabelIndexNum(TURLHistoryDialog self, slim_int in_item_idx) __asm__("TURLHistoryDialog_UpdateInfoLabelIndexNum");
using TURLHistorySubmenu = TURLHistorySubmenu_;
static void TURLHistorySubmenu_DoModal(TURLHistorySubmenu* self) __asm__("TURLHistorySubmenu_DoModal");
using iTEnterURLDialog = iTEnterURLDialog_;
using TEnterURLDialog = iTEnterURLDialog* *;
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
static TEnterURLDialog TURLHistoryDialog_EnterURLDialog(TURLHistoryDialog self) __asm__("TURLHistoryDialog_EnterURLDialog");
static __attribute__((used)) TURLHistorySubmenu* URLHistorySubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TURLHistoryDialog in_dialog) {
    DDON_STUB("URLHistorySubmenu_New")
    return nullptr;
}

static __attribute__((used)) slim_bool URLHistoryDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("URLHistoryDialog_WBP")
    return {};
}

static __attribute__((used)) void TURLHistorySubmenu_Delete(TURLHistorySubmenu* self) {
    DDON_STUB("TURLHistorySubmenu_Delete")
    /* stub */
}

__attribute__((weak)) void TURLHistoryDialog_Delete(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TURLHistoryDialog_DeleteURLStringBuffer(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_DeleteURLStringBuffer")
    /* stub */
}

__attribute__((weak)) void TURLHistoryDialog_DoModal(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_DoModal")
    /* stub */
}

static __attribute__((used)) TWnd TURLHistoryDialog_Wnd(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_Wnd")
    return {};
}

static __attribute__((used)) slim_bool URLHistoryDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("URLHistoryDialog_HandlePaint")
    return {};
}

static __attribute__((used)) void URLHistorySubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("URLHistorySubmenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void URLHistorySubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
}

static __attribute__((used)) void URLHistorySubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("URLHistorySubmenu_CloseProc")
    /* stub */
}

static __attribute__((used)) void TURLHistorySubmenu_EndDialog(TURLHistorySubmenu* self) {
    DDON_STUB("TURLHistorySubmenu_EndDialog")
    /* stub */
}

static __attribute__((used)) slim_int TURLHistoryDialog_DoModalDeleteHistory(TURLHistoryDialog self, slim_int in_nth) {
    DDON_STUB("TURLHistoryDialog_DoModalDeleteHistory")
    return {};
}

static __attribute__((used)) slim_int TURLHistoryDialog_Items(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_Items")
    return {};
}

static __attribute__((used)) void TURLHistoryDialog_EndDialog(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_EndDialog")
    /* stub */
}

static __attribute__((used)) slim_bool TURLHistoryDialog_DeleteURLHistory(TURLHistoryDialog self, slim_int in_nth) {
    DDON_STUB("TURLHistoryDialog_DeleteURLHistory")
    return {};
}

static __attribute__((used)) void TURLHistoryDialog_EndDeleteDialog(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_EndDeleteDialog")
    /* stub */
}

static __attribute__((used)) void TURLHistoryDialog_DeleteAllURLHistorys(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_DeleteAllURLHistorys")
    /* stub */
}

static __attribute__((used)) void TURLHistoryDialog_Update(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_Update")
    /* stub */
}

static __attribute__((used)) slim_bool URLHistoryDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("URLHistoryDialog_TableCompoSetupProc")
    return {};
}

static __attribute__((used)) void URLHistoryDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("URLHistoryDialog_ExecuteAtProc")
    /* stub */
}

static __attribute__((used)) void URLHistoryDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_arg, slim_int in_item_idx) {
    DDON_STUB("URLHistoryDialog_OpenMenuAtProc")
    /* stub */
}

static __attribute__((used)) void URLHistoryDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_arg, slim_int in_item_idx) {
    DDON_STUB("URLHistoryDialog_UpdateInfoAtProc")
    /* stub */
}

static __attribute__((used)) slim_int URLHistoryDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("URLHistoryDialog_ItemNumProc")
    return {};
}

static __attribute__((used)) void URLHistoryDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("URLHistoryDialog_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void URLHistoryDialog_ProcessEmptyListProc(slim_opaque in_owner) {
}

static __attribute__((used)) void TURLHistoryDialog_UpdateInfoLabelIndexNum(TURLHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TURLHistoryDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

static __attribute__((used)) void TURLHistorySubmenu_DoModal(TURLHistorySubmenu* self) {
    DDON_STUB("TURLHistorySubmenu_DoModal")
    /* stub */
}

static __attribute__((used)) TEnterURLDialog TURLHistoryDialog_EnterURLDialog(TURLHistoryDialog self) {
    DDON_STUB("TURLHistoryDialog_EnterURLDialog")
    return {};
}


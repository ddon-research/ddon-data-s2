// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_pagememo_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/codec/codec.h"
#include "../../../../../slim/slim/basis/coll.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../../common/list_view_handler.h"
#include "../../common/listhndl.h"
#include "../../../../sdk/app/memolist.h"
#include "../../../../../slim/slim/www/pagesave.h"
#include "../stdbrwsr.h"
#include "../../common/tabbed_menu_handler.h"
#include "../../common/tbmnhndl.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TPageMemoDialog PageMemoDialog_New(TStandardBrowser in_browser);
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
extern "C" void TPageMemoDialog_Delete(TPageMemoDialog self);
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
extern "C" void TPageMemoDialog_DoModal(TPageMemoDialog self);
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
extern "C" void TPageMemoDialog_EndDialog(TPageMemoDialog self);
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TPageMemoDialog_Wnd(TPageMemoDialog self);

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using TPageMemoSubmenu = TPageMemoSubmenu_;
using TRect = TRect_;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using TWave = TWave_;
static TPageMemoSubmenu* PageMemoSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TPageMemoDialog in_dialog) __asm__("PageMemoSubmenu_New");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool PageMemoDialog_WBP(TWnd self, TEvent* in_event) __asm__("PageMemoDialog_WBP");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
static slim_bool TPageMemoDialog_LoadSavePageMemoFile(TPageMemoDialog self, slim_bool in_load) __asm__("TPageMemoDialog_LoadSavePageMemoFile");
using TPageMemoSubmenu = TPageMemoSubmenu_;
static void TPageMemoSubmenu_Delete(TPageMemoSubmenu* self) __asm__("TPageMemoSubmenu_Delete");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_DeleteStringBuffer(TPageMemoDialog self) __asm__("TPageMemoDialog_DeleteStringBuffer");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static slim_int TPageMemoDialog_Items(TPageMemoDialog self) __asm__("TPageMemoDialog_Items");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool PageMemoDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("PageMemoDialog_HandlePaint");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("PageMemoSubmenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("PageMemoSubmenu_SetupItemProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void PageMemoSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("PageMemoSubmenu_CloseProc");
using TPageMemoSubmenu = TPageMemoSubmenu_;
static void TPageMemoSubmenu_EndDialog(TPageMemoSubmenu* self) __asm__("TPageMemoSubmenu_EndDialog");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TPageMemoDialog_SetupEditDeleteDialog(TPageMemoDialog self, slim_int in_item_idx, slim_int in_flag) __asm__("TPageMemoDialog_SetupEditDeleteDialog");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_DeletePageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_DeletePageMemo");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_DeleteAllPageMemos(TPageMemoDialog self) __asm__("TPageMemoDialog_DeleteAllPageMemos");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TPageMemoDialog_EditPageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_EditPageMemo");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TPageMemoDialog_OpenPageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_OpenPageMemo");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_MoveUpPageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_MoveUpPageMemo");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_ToggleDisplay(TPageMemoDialog self) __asm__("TPageMemoDialog_ToggleDisplay");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_Update(TPageMemoDialog self) __asm__("TPageMemoDialog_Update");
using TPageMemoList = TPageMemoList_;
using slim_bool = unsigned int;
using slim_pix = slim_pix_*;
static void TPageMemoList_MoveItem(TPageMemoList* self, slim_pix in_after_or_before_this, slim_pix in_pix, slim_bool in_after) __asm__("TPageMemoList_MoveItem");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TPageMemoDialog_ApplyEditedData(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_ApplyEditedData");
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool PageMemoDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("PageMemoDialog_TableCompoSetupProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("PageMemoDialog_ExecuteAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("PageMemoDialog_OpenMenuAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("PageMemoDialog_UpdateInfoAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int PageMemoDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("PageMemoDialog_ItemNumProc");
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_CloseDialogProc(slim_opaque in_owner) __asm__("PageMemoDialog_CloseDialogProc");
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("PageMemoDialog_ProcessEmptyListProc");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_UpdateInfoLabel(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_UpdateInfoLabel");
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_UpdateInfoLabelIndexNum(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_UpdateInfoLabelIndexNum");
using TPageMemoSubmenu = TPageMemoSubmenu_;
static void TPageMemoSubmenu_DoModal(TPageMemoSubmenu* self) __asm__("TPageMemoSubmenu_DoModal");
__attribute__((weak)) TPageMemoDialog PageMemoDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("PageMemoDialog_New")
    return {};
}

static __attribute__((used)) TPageMemoSubmenu* PageMemoSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TPageMemoDialog in_dialog) {
    DDON_STUB("PageMemoSubmenu_New")
    return nullptr;
}

static __attribute__((used)) slim_bool PageMemoDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("PageMemoDialog_WBP")
    return {};
}

static __attribute__((used)) slim_bool TPageMemoDialog_LoadSavePageMemoFile(TPageMemoDialog self, slim_bool in_load) {
    DDON_STUB("TPageMemoDialog_LoadSavePageMemoFile")
    return {};
}

static __attribute__((used)) void TPageMemoSubmenu_Delete(TPageMemoSubmenu* self) {
    DDON_STUB("TPageMemoSubmenu_Delete")
    /* stub */
}

__attribute__((weak)) void TPageMemoDialog_Delete(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TPageMemoDialog_DeleteStringBuffer(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_DeleteStringBuffer")
    /* stub */
}

__attribute__((weak)) TWnd TPageMemoDialog_Wnd(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Wnd")
    return {};
}

__attribute__((weak)) void TPageMemoDialog_DoModal(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_DoModal")
    /* stub */
}

static __attribute__((used)) slim_int TPageMemoDialog_Items(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Items")
    return {};
}

__attribute__((weak)) void TPageMemoDialog_EndDialog(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_EndDialog")
    /* stub */
}

static __attribute__((used)) slim_bool PageMemoDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("PageMemoDialog_HandlePaint")
    return {};
}

static __attribute__((used)) void PageMemoSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("PageMemoSubmenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void PageMemoSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("PageMemoSubmenu_SetupItemProc")
    /* stub */
}

static __attribute__((used)) void PageMemoSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("PageMemoSubmenu_CloseProc")
    /* stub */
}

static __attribute__((used)) void TPageMemoSubmenu_EndDialog(TPageMemoSubmenu* self) {
    DDON_STUB("TPageMemoSubmenu_EndDialog")
    /* stub */
}

static __attribute__((used)) TWnd TPageMemoDialog_SetupEditDeleteDialog(TPageMemoDialog self, slim_int in_item_idx, slim_int in_flag) {
    DDON_STUB("TPageMemoDialog_SetupEditDeleteDialog")
    return {};
}

static __attribute__((used)) void TPageMemoDialog_DeletePageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_DeletePageMemo")
    /* stub */
}

static __attribute__((used)) void TPageMemoDialog_DeleteAllPageMemos(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_DeleteAllPageMemos")
    /* stub */
}

static __attribute__((used)) slim_bool TPageMemoDialog_EditPageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_EditPageMemo")
    return {};
}

static __attribute__((used)) slim_bool TPageMemoDialog_OpenPageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_OpenPageMemo")
    return {};
}

static __attribute__((used)) void TPageMemoDialog_MoveUpPageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_MoveUpPageMemo")
    /* stub */
}

static __attribute__((used)) void TPageMemoDialog_ToggleDisplay(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_ToggleDisplay")
    /* stub */
}

static __attribute__((used)) void TPageMemoDialog_Update(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Update")
    /* stub */
}

static __attribute__((used)) void TPageMemoList_MoveItem(TPageMemoList* self, slim_pix in_after_or_before_this, slim_pix in_pix, slim_bool in_after) {
    DDON_STUB("TPageMemoList_MoveItem")
    /* stub */
}

static __attribute__((used)) slim_bool TPageMemoDialog_ApplyEditedData(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_ApplyEditedData")
    return {};
}

static __attribute__((used)) slim_bool PageMemoDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("PageMemoDialog_TableCompoSetupProc")
    return {};
}

static __attribute__((used)) void PageMemoDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("PageMemoDialog_ExecuteAtProc")
    /* stub */
}

static __attribute__((used)) void PageMemoDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("PageMemoDialog_OpenMenuAtProc")
    /* stub */
}

static __attribute__((used)) void PageMemoDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("PageMemoDialog_UpdateInfoAtProc")
    /* stub */
}

static __attribute__((used)) slim_int PageMemoDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("PageMemoDialog_ItemNumProc")
    return {};
}

static __attribute__((used)) void PageMemoDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("PageMemoDialog_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void PageMemoDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("PageMemoDialog_ProcessEmptyListProc")
    /* stub */
}

static __attribute__((used)) void TPageMemoDialog_UpdateInfoLabel(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_UpdateInfoLabel")
    /* stub */
}

static __attribute__((used)) void TPageMemoDialog_UpdateInfoLabelIndexNum(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

static __attribute__((used)) void TPageMemoSubmenu_DoModal(TPageMemoSubmenu* self) {
    DDON_STUB("TPageMemoSubmenu_DoModal")
    /* stub */
}


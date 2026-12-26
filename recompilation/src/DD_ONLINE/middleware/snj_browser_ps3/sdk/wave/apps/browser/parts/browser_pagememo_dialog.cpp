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
static __attribute__((used)) TPageMemoSubmenu* PageMemoSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TPageMemoDialog in_dialog) {
    DDON_STUB("PageMemoSubmenu_New")
    return nullptr;
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool PageMemoDialog_WBP(TWnd self, TEvent* in_event) __asm__("PageMemoDialog_WBP");
static __attribute__((used)) slim_bool PageMemoDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("PageMemoDialog_WBP")
    return {};
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
static slim_bool TPageMemoDialog_LoadSavePageMemoFile(TPageMemoDialog self, slim_bool in_load) __asm__("TPageMemoDialog_LoadSavePageMemoFile");
static __attribute__((used)) slim_bool TPageMemoDialog_LoadSavePageMemoFile(TPageMemoDialog self, slim_bool in_load) {
    DDON_STUB("TPageMemoDialog_LoadSavePageMemoFile")
    return {};
}

using TPageMemoSubmenu = TPageMemoSubmenu_;
static void TPageMemoSubmenu_Delete(TPageMemoSubmenu* self) __asm__("TPageMemoSubmenu_Delete");
static __attribute__((used)) void TPageMemoSubmenu_Delete(TPageMemoSubmenu* self) {
    DDON_STUB("TPageMemoSubmenu_Delete")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_DeleteStringBuffer(TPageMemoDialog self) __asm__("TPageMemoDialog_DeleteStringBuffer");
static __attribute__((used)) void TPageMemoDialog_DeleteStringBuffer(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_DeleteStringBuffer")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static slim_int TPageMemoDialog_Items(TPageMemoDialog self) __asm__("TPageMemoDialog_Items");
static __attribute__((used)) slim_int TPageMemoDialog_Items(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Items")
    return {};
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool PageMemoDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("PageMemoDialog_HandlePaint");
static __attribute__((used)) slim_bool PageMemoDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("PageMemoDialog_HandlePaint")
    return {};
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("PageMemoSubmenu_HandleActionProc");
static __attribute__((used)) void PageMemoSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("PageMemoSubmenu_HandleActionProc")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("PageMemoSubmenu_SetupItemProc");
static __attribute__((used)) void PageMemoSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("PageMemoSubmenu_SetupItemProc")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void PageMemoSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("PageMemoSubmenu_CloseProc");
static __attribute__((used)) void PageMemoSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("PageMemoSubmenu_CloseProc")
    /* stub */
}

using TPageMemoSubmenu = TPageMemoSubmenu_;
static void TPageMemoSubmenu_EndDialog(TPageMemoSubmenu* self) __asm__("TPageMemoSubmenu_EndDialog");
static __attribute__((used)) void TPageMemoSubmenu_EndDialog(TPageMemoSubmenu* self) {
    DDON_STUB("TPageMemoSubmenu_EndDialog")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TPageMemoDialog_SetupEditDeleteDialog(TPageMemoDialog self, slim_int in_item_idx, slim_int in_flag) __asm__("TPageMemoDialog_SetupEditDeleteDialog");
static __attribute__((used)) TWnd TPageMemoDialog_SetupEditDeleteDialog(TPageMemoDialog self, slim_int in_item_idx, slim_int in_flag) {
    DDON_STUB("TPageMemoDialog_SetupEditDeleteDialog")
    return {};
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_DeletePageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_DeletePageMemo");
static __attribute__((used)) void TPageMemoDialog_DeletePageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_DeletePageMemo")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_DeleteAllPageMemos(TPageMemoDialog self) __asm__("TPageMemoDialog_DeleteAllPageMemos");
static __attribute__((used)) void TPageMemoDialog_DeleteAllPageMemos(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_DeleteAllPageMemos")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TPageMemoDialog_EditPageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_EditPageMemo");
static __attribute__((used)) slim_bool TPageMemoDialog_EditPageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_EditPageMemo")
    return {};
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TPageMemoDialog_OpenPageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_OpenPageMemo");
static __attribute__((used)) slim_bool TPageMemoDialog_OpenPageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_OpenPageMemo")
    return {};
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_MoveUpPageMemo(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_MoveUpPageMemo");
static __attribute__((used)) void TPageMemoDialog_MoveUpPageMemo(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_MoveUpPageMemo")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_ToggleDisplay(TPageMemoDialog self) __asm__("TPageMemoDialog_ToggleDisplay");
static __attribute__((used)) void TPageMemoDialog_ToggleDisplay(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_ToggleDisplay")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
static void TPageMemoDialog_Update(TPageMemoDialog self) __asm__("TPageMemoDialog_Update");
static __attribute__((used)) void TPageMemoDialog_Update(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Update")
    /* stub */
}

using TPageMemoList = TPageMemoList_;
using slim_bool = unsigned int;
using slim_pix = slim_pix_*;
static void TPageMemoList_MoveItem(TPageMemoList* self, slim_pix in_after_or_before_this, slim_pix in_pix, slim_bool in_after) __asm__("TPageMemoList_MoveItem");
static __attribute__((used)) void TPageMemoList_MoveItem(TPageMemoList* self, slim_pix in_after_or_before_this, slim_pix in_pix, slim_bool in_after) {
    DDON_STUB("TPageMemoList_MoveItem")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TPageMemoDialog_ApplyEditedData(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_ApplyEditedData");
static __attribute__((used)) slim_bool TPageMemoDialog_ApplyEditedData(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_ApplyEditedData")
    return {};
}

using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool PageMemoDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("PageMemoDialog_TableCompoSetupProc");
static __attribute__((used)) slim_bool PageMemoDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("PageMemoDialog_TableCompoSetupProc")
    return {};
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("PageMemoDialog_ExecuteAtProc");
static __attribute__((used)) void PageMemoDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("PageMemoDialog_ExecuteAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("PageMemoDialog_OpenMenuAtProc");
static __attribute__((used)) void PageMemoDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("PageMemoDialog_OpenMenuAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void PageMemoDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("PageMemoDialog_UpdateInfoAtProc");
static __attribute__((used)) void PageMemoDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("PageMemoDialog_UpdateInfoAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int PageMemoDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("PageMemoDialog_ItemNumProc");
static __attribute__((used)) slim_int PageMemoDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("PageMemoDialog_ItemNumProc")
    return {};
}

using slim_opaque = slim_opaque_*;
static void PageMemoDialog_CloseDialogProc(slim_opaque in_owner) __asm__("PageMemoDialog_CloseDialogProc");
static __attribute__((used)) void PageMemoDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("PageMemoDialog_CloseDialogProc")
    /* stub */
}

using slim_opaque = slim_opaque_*;
static void PageMemoDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("PageMemoDialog_ProcessEmptyListProc");
static __attribute__((used)) void PageMemoDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("PageMemoDialog_ProcessEmptyListProc")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_UpdateInfoLabel(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_UpdateInfoLabel");
static __attribute__((used)) void TPageMemoDialog_UpdateInfoLabel(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_UpdateInfoLabel")
    /* stub */
}

using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using slim_int = int;
static void TPageMemoDialog_UpdateInfoLabelIndexNum(TPageMemoDialog self, slim_int in_item_idx) __asm__("TPageMemoDialog_UpdateInfoLabelIndexNum");
static __attribute__((used)) void TPageMemoDialog_UpdateInfoLabelIndexNum(TPageMemoDialog self, slim_int in_item_idx) {
    DDON_STUB("TPageMemoDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

using TPageMemoSubmenu = TPageMemoSubmenu_;
static void TPageMemoSubmenu_DoModal(TPageMemoSubmenu* self) __asm__("TPageMemoSubmenu_DoModal");
static __attribute__((used)) void TPageMemoSubmenu_DoModal(TPageMemoSubmenu* self) {
    DDON_STUB("TPageMemoSubmenu_DoModal")
    /* stub */
}

__attribute__((weak)) TPageMemoDialog PageMemoDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("PageMemoDialog_New")
    return {};
}

__attribute__((weak)) void TPageMemoDialog_Delete(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_Delete")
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

__attribute__((weak)) void TPageMemoDialog_EndDialog(TPageMemoDialog self) {
    DDON_STUB("TPageMemoDialog_EndDialog")
    /* stub */
}


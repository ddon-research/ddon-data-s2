// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "browser_bookmark_dialog.h"
#include "../../../../sdk/app/appmngr.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../../../../generated/shared/browser.h"
#include "../../../../../slim/slim/codec/codec.h"
#include "../../../../../slim/slim/basis/coll.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../../common/list_view_handler.h"
#include "../../common/listhndl.h"
#include "../../../../../../../../generated/shared/pgthmbnl.h"
#include "../stdbrwsr.h"
#include "../../common/tabbed_menu_handler.h"
#include "../../common/tbmnhndl.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TBookmarkDialog BookmarkDialog_New(TStandardBrowser in_browser);
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
extern "C" void TBookmarkDialog_Delete(TBookmarkDialog self);
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
extern "C" void TBookmarkDialog_EndDialog(TBookmarkDialog self);
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
extern "C" slim_int TBookmarkDialog_GetVisualIndex(TBookmarkDialog self);
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
extern "C" void TBookmarkDialog_SetVisualIndex(TBookmarkDialog self, slim_int in_index);
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TBookmarkDialog_Wnd(TBookmarkDialog self);

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using TBookmarkSubmenu = TBookmarkSubmenu_;
using TRect = TRect_;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using TWave = TWave_;
static TBookmarkSubmenu* BookmarkSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TBookmarkDialog in_dialog) __asm__("BookmarkSubmenu_New");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_LoadSaveBookmarkFile(TBookmarkDialog self, slim_bool in_load) __asm__("TBookmarkDialog_LoadSaveBookmarkFile");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_ItemBoxListSetup(TBookmarkDialog self) __asm__("TBookmarkDialog_ItemBoxListSetup");
using TBookmarkSubmenu = TBookmarkSubmenu_;
static void TBookmarkSubmenu_Delete(TBookmarkSubmenu* self) __asm__("TBookmarkSubmenu_Delete");
using iTBookmarkSubWndUserItem = iTBookmarkSubWndUserItem_;
using TBookmarkSubWndUserItem = iTBookmarkSubWndUserItem* *;
static void TBookmarkItemData_Delete(TBookmarkSubWndUserItem self) __asm__("TBookmarkItemData_Delete");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static slim_int TBookmarkDialog_Items(TBookmarkDialog self) __asm__("TBookmarkDialog_Items");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_Update(TBookmarkDialog self) __asm__("TBookmarkDialog_Update");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_ItemBoxListUpdate(TBookmarkDialog self) __asm__("TBookmarkDialog_ItemBoxListUpdate");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BookmarkDialog_WBP(TWnd self, TEvent* in_event) __asm__("BookmarkDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BookmarkDialog_SubWnd_WBP(TWnd self, TEvent* in_event) __asm__("BookmarkDialog_SubWnd_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_SubWnd_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("BookmarkDialog_SubWnd_HandleKeyPress");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_SubWnd_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("BookmarkDialog_SubWnd_HandleMouseDown");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static slim_int TBookmarkDialog_ItemBoxItems(TBookmarkDialog self) __asm__("TBookmarkDialog_ItemBoxItems");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
using slim_pix = slim_pix_*;
static slim_int TBookmarkDialog_ItemBoxItemPixToPageNum(TBookmarkDialog self, slim_pix in_pix) __asm__("TBookmarkDialog_ItemBoxItemPixToPageNum");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
using slim_pix = slim_pix_*;
static slim_int TBookmarkDialog_ItemBoxItemPixToIndex(TBookmarkDialog self, slim_pix in_pix) __asm__("TBookmarkDialog_ItemBoxItemPixToIndex");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_OpenBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_OpenBookmark");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_UpdateInfoLabelIndexNum(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_UpdateInfoLabelIndexNum");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_SubMenuPositionChange(TBookmarkDialog self, slim_int in_wnd_idx) __asm__("TBookmarkDialog_SubMenuPositionChange");
using TBookmarkSubmenu = TBookmarkSubmenu_;
static void TBookmarkSubmenu_DoModal(TBookmarkSubmenu* self) __asm__("TBookmarkSubmenu_DoModal");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_IndexSearchItemBoxSetFocus(TBookmarkDialog self, slim_int in_index) __asm__("TBookmarkDialog_IndexSearchItemBoxSetFocus");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_MovePreviousPage(TBookmarkDialog self) __asm__("TBookmarkDialog_MovePreviousPage");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_MoveNextPage(TBookmarkDialog self) __asm__("TBookmarkDialog_MoveNextPage");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BookmarkDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("BookmarkDialog_HandlePaint");
using iTBookmarkSubWndUserItem = iTBookmarkSubWndUserItem_;
using TBookmarkSubWndUserItem = iTBookmarkSubWndUserItem* *;
static void TBookmarkItemData_Tidy(TBookmarkSubWndUserItem self) __asm__("TBookmarkItemData_Tidy");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("BookmarkSubmenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("BookmarkSubmenu_SetupItemProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void BookmarkSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("BookmarkSubmenu_CloseProc");
using TBookmarkSubmenu = TBookmarkSubmenu_;
static void TBookmarkSubmenu_EndDialog(TBookmarkSubmenu* self) __asm__("TBookmarkSubmenu_EndDialog");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TBookmarkDialog_SetupEditDeleteDialog(TBookmarkDialog self, slim_int in_item_idx, slim_int in_flag) __asm__("TBookmarkDialog_SetupEditDeleteDialog");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_DeleteBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_DeleteBookmark");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_DeleteAllBookmarks(TBookmarkDialog self) __asm__("TBookmarkDialog_DeleteAllBookmarks");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_EditBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_EditBookmark");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_MoveUpBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_MoveUpBookmark");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_ToggleDisplayVisualList(TBookmarkDialog self) __asm__("TBookmarkDialog_ToggleDisplayVisualList");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_AdjustFocusPos(TBookmarkDialog self, TListViewHandler in_handler, slim_int in_selected_idx, slim_bool in_is_visual) __asm__("TBookmarkDialog_AdjustFocusPos");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_SortBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("BookmarkDialog_SortBookmark");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_ToggleDisplay(TBookmarkDialog self) __asm__("TBookmarkDialog_ToggleDisplay");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_ApplyEditedData(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_ApplyEditedData");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_RemoveItembox(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_RemoveItembox");
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("BookmarkDialog_TableCompoSetupProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BookmarkDialog_ExecuteAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BookmarkDialog_OpenMenuAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BookmarkDialog_UpdateInfoAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int BookmarkDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("BookmarkDialog_ItemNumProc");
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_CloseDialogProc(slim_opaque in_owner) __asm__("BookmarkDialog_CloseDialogProc");
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("BookmarkDialog_ProcessEmptyListProc");
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_UpdateInfoLabel(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_UpdateInfoLabel");
__attribute__((weak)) TBookmarkDialog BookmarkDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("BookmarkDialog_New")
    return {};
}

static __attribute__((used)) TBookmarkSubmenu* BookmarkSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TBookmarkDialog in_dialog) {
    DDON_STUB("BookmarkSubmenu_New")
    return nullptr;
}

static __attribute__((used)) slim_bool TBookmarkDialog_LoadSaveBookmarkFile(TBookmarkDialog self, slim_bool in_load) {
    DDON_STUB("TBookmarkDialog_LoadSaveBookmarkFile")
    return {};
}

static __attribute__((used)) slim_bool TBookmarkDialog_ItemBoxListSetup(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ItemBoxListSetup")
    return {};
}

static __attribute__((used)) void TBookmarkSubmenu_Delete(TBookmarkSubmenu* self) {
    DDON_STUB("TBookmarkSubmenu_Delete")
    /* stub */
}

__attribute__((weak)) void TBookmarkDialog_Delete(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TBookmarkItemData_Delete(TBookmarkSubWndUserItem self) {
    DDON_STUB("TBookmarkItemData_Delete")
    /* stub */
}

TWnd TBookmarkDialog_Wnd(TBookmarkDialog self) {
    return (*self)->fWnd;
}

static __attribute__((used)) slim_int TBookmarkDialog_Items(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_Items")
    return {};
}

static __attribute__((used)) void TBookmarkDialog_Update(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_Update")
    /* stub */
}

__attribute__((weak)) void TBookmarkDialog_EndDialog(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_EndDialog")
    /* stub */
}

slim_int TBookmarkDialog_GetVisualIndex(TBookmarkDialog self) {
    // Approximate from the ELF
    if ((*self)->fSubmenuVisual->fVindex <= -1) {
    }
    return (*self)->fSubmenuVisual->fVindex;
}

__attribute__((weak)) void TBookmarkDialog_SetVisualIndex(TBookmarkDialog self, slim_int in_index) {
    DDON_STUB("TBookmarkDialog_SetVisualIndex")
    /* stub */
}

static __attribute__((used)) void TBookmarkDialog_ItemBoxListUpdate(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ItemBoxListUpdate")
    /* stub */
}

static __attribute__((used)) slim_bool BookmarkDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_WBP")
    return {};
}

static __attribute__((used)) slim_bool BookmarkDialog_SubWnd_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_SubWnd_WBP")
    return {};
}

static __attribute__((used)) slim_bool BookmarkDialog_SubWnd_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_SubWnd_HandleKeyPress")
    return {};
}

static __attribute__((used)) slim_bool BookmarkDialog_SubWnd_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_SubWnd_HandleMouseDown")
    return {};
}

static __attribute__((used)) slim_int TBookmarkDialog_ItemBoxItems(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ItemBoxItems")
    return {};
}

static __attribute__((used)) slim_int TBookmarkDialog_ItemBoxItemPixToPageNum(TBookmarkDialog self, slim_pix in_pix) {
    DDON_STUB("TBookmarkDialog_ItemBoxItemPixToPageNum")
    return {};
}

static __attribute__((used)) slim_int TBookmarkDialog_ItemBoxItemPixToIndex(TBookmarkDialog self, slim_pix in_pix) {
    DDON_STUB("TBookmarkDialog_ItemBoxItemPixToIndex")
    return {};
}

static __attribute__((used)) void TBookmarkDialog_OpenBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_OpenBookmark")
    /* stub */
}

static __attribute__((used)) void TBookmarkDialog_UpdateInfoLabelIndexNum(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

static __attribute__((used)) void TBookmarkDialog_SubMenuPositionChange(TBookmarkDialog self, slim_int in_wnd_idx) {
    DDON_STUB("TBookmarkDialog_SubMenuPositionChange")
    /* stub */
}

static __attribute__((used)) void TBookmarkSubmenu_DoModal(TBookmarkSubmenu* self) {
    DDON_STUB("TBookmarkSubmenu_DoModal")
    /* stub */
}

static __attribute__((used)) slim_bool TBookmarkDialog_IndexSearchItemBoxSetFocus(TBookmarkDialog self, slim_int in_index) {
    DDON_STUB("TBookmarkDialog_IndexSearchItemBoxSetFocus")
    return {};
}

static __attribute__((used)) slim_bool TBookmarkDialog_MovePreviousPage(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_MovePreviousPage")
    return {};
}

static __attribute__((used)) slim_bool TBookmarkDialog_MoveNextPage(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_MoveNextPage")
    return {};
}

static __attribute__((used)) slim_bool BookmarkDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_HandlePaint")
    return {};
}

static __attribute__((used)) void TBookmarkItemData_Tidy(TBookmarkSubWndUserItem self) {
    DDON_STUB("TBookmarkItemData_Tidy")
    /* stub */
}

static __attribute__((used)) void BookmarkSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("BookmarkSubmenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void BookmarkSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("BookmarkSubmenu_SetupItemProc")
    /* stub */
}

static __attribute__((used)) void BookmarkSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("BookmarkSubmenu_CloseProc")
    /* stub */
}

static __attribute__((used)) void TBookmarkSubmenu_EndDialog(TBookmarkSubmenu* self) {
    DDON_STUB("TBookmarkSubmenu_EndDialog")
    /* stub */
}

static __attribute__((used)) TWnd TBookmarkDialog_SetupEditDeleteDialog(TBookmarkDialog self, slim_int in_item_idx, slim_int in_flag) {
    DDON_STUB("TBookmarkDialog_SetupEditDeleteDialog")
    return {};
}

static __attribute__((used)) void TBookmarkDialog_DeleteBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_DeleteBookmark")
    /* stub */
}

static __attribute__((used)) void TBookmarkDialog_DeleteAllBookmarks(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_DeleteAllBookmarks")
    /* stub */
}

static __attribute__((used)) slim_bool TBookmarkDialog_EditBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_EditBookmark")
    return {};
}

static __attribute__((used)) slim_bool TBookmarkDialog_MoveUpBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_MoveUpBookmark")
    return {};
}

static __attribute__((used)) void TBookmarkDialog_ToggleDisplayVisualList(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ToggleDisplayVisualList")
    /* stub */
}

static __attribute__((used)) slim_bool TBookmarkDialog_AdjustFocusPos(TBookmarkDialog self, TListViewHandler in_handler, slim_int in_selected_idx, slim_bool in_is_visual) {
    DDON_STUB("TBookmarkDialog_AdjustFocusPos")
    return {};
}

static __attribute__((used)) slim_bool BookmarkDialog_SortBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_SortBookmark")
    return {};
}

static __attribute__((used)) void TBookmarkDialog_ToggleDisplay(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ToggleDisplay")
    /* stub */
}

static __attribute__((used)) slim_bool TBookmarkDialog_ApplyEditedData(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_ApplyEditedData")
    return {};
}

static __attribute__((used)) void TBookmarkDialog_RemoveItembox(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_RemoveItembox")
    /* stub */
}

static __attribute__((used)) slim_bool BookmarkDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("BookmarkDialog_TableCompoSetupProc")
    return {};
}

static __attribute__((used)) void BookmarkDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_ExecuteAtProc")
    /* stub */
}

static __attribute__((used)) void BookmarkDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_OpenMenuAtProc")
    /* stub */
}

static __attribute__((used)) void BookmarkDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_UpdateInfoAtProc")
    /* stub */
}

static __attribute__((used)) slim_int BookmarkDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("BookmarkDialog_ItemNumProc")
    return {};
}

static __attribute__((used)) void BookmarkDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("BookmarkDialog_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void BookmarkDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("BookmarkDialog_ProcessEmptyListProc")
    /* stub */
}

static __attribute__((used)) void TBookmarkDialog_UpdateInfoLabel(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_UpdateInfoLabel")
    /* stub */
}


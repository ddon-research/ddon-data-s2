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
static __attribute__((used)) TBookmarkSubmenu* BookmarkSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TBookmarkDialog in_dialog) {
    DDON_STUB("BookmarkSubmenu_New")
    return nullptr;
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_LoadSaveBookmarkFile(TBookmarkDialog self, slim_bool in_load) __asm__("TBookmarkDialog_LoadSaveBookmarkFile");
static __attribute__((used)) slim_bool TBookmarkDialog_LoadSaveBookmarkFile(TBookmarkDialog self, slim_bool in_load) {
    DDON_STUB("TBookmarkDialog_LoadSaveBookmarkFile")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_ItemBoxListSetup(TBookmarkDialog self) __asm__("TBookmarkDialog_ItemBoxListSetup");
static __attribute__((used)) slim_bool TBookmarkDialog_ItemBoxListSetup(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ItemBoxListSetup")
    return {};
}

using TBookmarkSubmenu = TBookmarkSubmenu_;
static void TBookmarkSubmenu_Delete(TBookmarkSubmenu* self) __asm__("TBookmarkSubmenu_Delete");
static __attribute__((used)) void TBookmarkSubmenu_Delete(TBookmarkSubmenu* self) {
    DDON_STUB("TBookmarkSubmenu_Delete")
    /* stub */
}

using iTBookmarkSubWndUserItem = iTBookmarkSubWndUserItem_;
using TBookmarkSubWndUserItem = iTBookmarkSubWndUserItem* *;
static void TBookmarkItemData_Delete(TBookmarkSubWndUserItem self) __asm__("TBookmarkItemData_Delete");
static __attribute__((used)) void TBookmarkItemData_Delete(TBookmarkSubWndUserItem self) {
    DDON_STUB("TBookmarkItemData_Delete")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static slim_int TBookmarkDialog_Items(TBookmarkDialog self) __asm__("TBookmarkDialog_Items");
static __attribute__((used)) slim_int TBookmarkDialog_Items(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_Items")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_Update(TBookmarkDialog self) __asm__("TBookmarkDialog_Update");
static __attribute__((used)) void TBookmarkDialog_Update(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_Update")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_ItemBoxListUpdate(TBookmarkDialog self) __asm__("TBookmarkDialog_ItemBoxListUpdate");
static __attribute__((used)) void TBookmarkDialog_ItemBoxListUpdate(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ItemBoxListUpdate")
    /* stub */
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BookmarkDialog_WBP(TWnd self, TEvent* in_event) __asm__("BookmarkDialog_WBP");
static __attribute__((used)) slim_bool BookmarkDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_WBP")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BookmarkDialog_SubWnd_WBP(TWnd self, TEvent* in_event) __asm__("BookmarkDialog_SubWnd_WBP");
static __attribute__((used)) slim_bool BookmarkDialog_SubWnd_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_SubWnd_WBP")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_SubWnd_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("BookmarkDialog_SubWnd_HandleKeyPress");
static __attribute__((used)) slim_bool BookmarkDialog_SubWnd_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_SubWnd_HandleKeyPress")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_SubWnd_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("BookmarkDialog_SubWnd_HandleMouseDown");
static __attribute__((used)) slim_bool BookmarkDialog_SubWnd_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_SubWnd_HandleMouseDown")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static slim_int TBookmarkDialog_ItemBoxItems(TBookmarkDialog self) __asm__("TBookmarkDialog_ItemBoxItems");
static __attribute__((used)) slim_int TBookmarkDialog_ItemBoxItems(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ItemBoxItems")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
using slim_pix = slim_pix_*;
static slim_int TBookmarkDialog_ItemBoxItemPixToPageNum(TBookmarkDialog self, slim_pix in_pix) __asm__("TBookmarkDialog_ItemBoxItemPixToPageNum");
static __attribute__((used)) slim_int TBookmarkDialog_ItemBoxItemPixToPageNum(TBookmarkDialog self, slim_pix in_pix) {
    DDON_STUB("TBookmarkDialog_ItemBoxItemPixToPageNum")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
using slim_pix = slim_pix_*;
static slim_int TBookmarkDialog_ItemBoxItemPixToIndex(TBookmarkDialog self, slim_pix in_pix) __asm__("TBookmarkDialog_ItemBoxItemPixToIndex");
static __attribute__((used)) slim_int TBookmarkDialog_ItemBoxItemPixToIndex(TBookmarkDialog self, slim_pix in_pix) {
    DDON_STUB("TBookmarkDialog_ItemBoxItemPixToIndex")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_OpenBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_OpenBookmark");
static __attribute__((used)) void TBookmarkDialog_OpenBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_OpenBookmark")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_UpdateInfoLabelIndexNum(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_UpdateInfoLabelIndexNum");
static __attribute__((used)) void TBookmarkDialog_UpdateInfoLabelIndexNum(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_SubMenuPositionChange(TBookmarkDialog self, slim_int in_wnd_idx) __asm__("TBookmarkDialog_SubMenuPositionChange");
static __attribute__((used)) void TBookmarkDialog_SubMenuPositionChange(TBookmarkDialog self, slim_int in_wnd_idx) {
    DDON_STUB("TBookmarkDialog_SubMenuPositionChange")
    /* stub */
}

using TBookmarkSubmenu = TBookmarkSubmenu_;
static void TBookmarkSubmenu_DoModal(TBookmarkSubmenu* self) __asm__("TBookmarkSubmenu_DoModal");
static __attribute__((used)) void TBookmarkSubmenu_DoModal(TBookmarkSubmenu* self) {
    DDON_STUB("TBookmarkSubmenu_DoModal")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_IndexSearchItemBoxSetFocus(TBookmarkDialog self, slim_int in_index) __asm__("TBookmarkDialog_IndexSearchItemBoxSetFocus");
static __attribute__((used)) slim_bool TBookmarkDialog_IndexSearchItemBoxSetFocus(TBookmarkDialog self, slim_int in_index) {
    DDON_STUB("TBookmarkDialog_IndexSearchItemBoxSetFocus")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_MovePreviousPage(TBookmarkDialog self) __asm__("TBookmarkDialog_MovePreviousPage");
static __attribute__((used)) slim_bool TBookmarkDialog_MovePreviousPage(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_MovePreviousPage")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
static slim_bool TBookmarkDialog_MoveNextPage(TBookmarkDialog self) __asm__("TBookmarkDialog_MoveNextPage");
static __attribute__((used)) slim_bool TBookmarkDialog_MoveNextPage(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_MoveNextPage")
    return {};
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BookmarkDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("BookmarkDialog_HandlePaint");
static __attribute__((used)) slim_bool BookmarkDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("BookmarkDialog_HandlePaint")
    return {};
}

using iTBookmarkSubWndUserItem = iTBookmarkSubWndUserItem_;
using TBookmarkSubWndUserItem = iTBookmarkSubWndUserItem* *;
static void TBookmarkItemData_Tidy(TBookmarkSubWndUserItem self) __asm__("TBookmarkItemData_Tidy");
static __attribute__((used)) void TBookmarkItemData_Tidy(TBookmarkSubWndUserItem self) {
    DDON_STUB("TBookmarkItemData_Tidy")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("BookmarkSubmenu_HandleActionProc");
static __attribute__((used)) void BookmarkSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("BookmarkSubmenu_HandleActionProc")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("BookmarkSubmenu_SetupItemProc");
static __attribute__((used)) void BookmarkSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("BookmarkSubmenu_SetupItemProc")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void BookmarkSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("BookmarkSubmenu_CloseProc");
static __attribute__((used)) void BookmarkSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("BookmarkSubmenu_CloseProc")
    /* stub */
}

using TBookmarkSubmenu = TBookmarkSubmenu_;
static void TBookmarkSubmenu_EndDialog(TBookmarkSubmenu* self) __asm__("TBookmarkSubmenu_EndDialog");
static __attribute__((used)) void TBookmarkSubmenu_EndDialog(TBookmarkSubmenu* self) {
    DDON_STUB("TBookmarkSubmenu_EndDialog")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TBookmarkDialog_SetupEditDeleteDialog(TBookmarkDialog self, slim_int in_item_idx, slim_int in_flag) __asm__("TBookmarkDialog_SetupEditDeleteDialog");
static __attribute__((used)) TWnd TBookmarkDialog_SetupEditDeleteDialog(TBookmarkDialog self, slim_int in_item_idx, slim_int in_flag) {
    DDON_STUB("TBookmarkDialog_SetupEditDeleteDialog")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_DeleteBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_DeleteBookmark");
static __attribute__((used)) void TBookmarkDialog_DeleteBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_DeleteBookmark")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_DeleteAllBookmarks(TBookmarkDialog self) __asm__("TBookmarkDialog_DeleteAllBookmarks");
static __attribute__((used)) void TBookmarkDialog_DeleteAllBookmarks(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_DeleteAllBookmarks")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_EditBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_EditBookmark");
static __attribute__((used)) slim_bool TBookmarkDialog_EditBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_EditBookmark")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_MoveUpBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_MoveUpBookmark");
static __attribute__((used)) slim_bool TBookmarkDialog_MoveUpBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_MoveUpBookmark")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_ToggleDisplayVisualList(TBookmarkDialog self) __asm__("TBookmarkDialog_ToggleDisplayVisualList");
static __attribute__((used)) void TBookmarkDialog_ToggleDisplayVisualList(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ToggleDisplayVisualList")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_AdjustFocusPos(TBookmarkDialog self, TListViewHandler in_handler, slim_int in_selected_idx, slim_bool in_is_visual) __asm__("TBookmarkDialog_AdjustFocusPos");
static __attribute__((used)) slim_bool TBookmarkDialog_AdjustFocusPos(TBookmarkDialog self, TListViewHandler in_handler, slim_int in_selected_idx, slim_bool in_is_visual) {
    DDON_STUB("TBookmarkDialog_AdjustFocusPos")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_SortBookmark(TBookmarkDialog self, slim_int in_item_idx) __asm__("BookmarkDialog_SortBookmark");
static __attribute__((used)) slim_bool BookmarkDialog_SortBookmark(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_SortBookmark")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
static void TBookmarkDialog_ToggleDisplay(TBookmarkDialog self) __asm__("TBookmarkDialog_ToggleDisplay");
static __attribute__((used)) void TBookmarkDialog_ToggleDisplay(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_ToggleDisplay")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBookmarkDialog_ApplyEditedData(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_ApplyEditedData");
static __attribute__((used)) slim_bool TBookmarkDialog_ApplyEditedData(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_ApplyEditedData")
    return {};
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_RemoveItembox(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_RemoveItembox");
static __attribute__((used)) void TBookmarkDialog_RemoveItembox(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_RemoveItembox")
    /* stub */
}

using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BookmarkDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("BookmarkDialog_TableCompoSetupProc");
static __attribute__((used)) slim_bool BookmarkDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("BookmarkDialog_TableCompoSetupProc")
    return {};
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BookmarkDialog_ExecuteAtProc");
static __attribute__((used)) void BookmarkDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_ExecuteAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BookmarkDialog_OpenMenuAtProc");
static __attribute__((used)) void BookmarkDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_OpenMenuAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BookmarkDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BookmarkDialog_UpdateInfoAtProc");
static __attribute__((used)) void BookmarkDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BookmarkDialog_UpdateInfoAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int BookmarkDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("BookmarkDialog_ItemNumProc");
static __attribute__((used)) slim_int BookmarkDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("BookmarkDialog_ItemNumProc")
    return {};
}

using slim_opaque = slim_opaque_*;
static void BookmarkDialog_CloseDialogProc(slim_opaque in_owner) __asm__("BookmarkDialog_CloseDialogProc");
static __attribute__((used)) void BookmarkDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("BookmarkDialog_CloseDialogProc")
    /* stub */
}

using slim_opaque = slim_opaque_*;
static void BookmarkDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("BookmarkDialog_ProcessEmptyListProc");
static __attribute__((used)) void BookmarkDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("BookmarkDialog_ProcessEmptyListProc")
    /* stub */
}

using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using slim_int = int;
static void TBookmarkDialog_UpdateInfoLabel(TBookmarkDialog self, slim_int in_item_idx) __asm__("TBookmarkDialog_UpdateInfoLabel");
static __attribute__((used)) void TBookmarkDialog_UpdateInfoLabel(TBookmarkDialog self, slim_int in_item_idx) {
    DDON_STUB("TBookmarkDialog_UpdateInfoLabel")
    /* stub */
}

__attribute__((weak)) TBookmarkDialog BookmarkDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("BookmarkDialog_New")
    return {};
}

__attribute__((weak)) void TBookmarkDialog_Delete(TBookmarkDialog self) {
    DDON_STUB("TBookmarkDialog_Delete")
    /* stub */
}

TWnd TBookmarkDialog_Wnd(TBookmarkDialog self) {
    return (*self)->fWnd;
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


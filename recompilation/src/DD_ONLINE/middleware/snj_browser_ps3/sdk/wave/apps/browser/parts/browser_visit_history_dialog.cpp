// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_visit_history_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/codec/codec.h"
#include "../../../../../slim/slim/basis/coll.h"
#include "../../../../../slim/slim/basis/guibase.h"
#include "../../common/list_view_handler.h"
#include "../../common/listhndl.h"
#include "../stdbrwsr.h"
#include "../../common/tabbed_menu_handler.h"
#include "../../common/tbmnhndl.h"
#include "../../../../../slim/slim/www/visit.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
extern "C" void TVisitHistoryDialog_Delete(TVisitHistoryDialog self);
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
extern "C" void TVisitHistoryDialog_DoModal(TVisitHistoryDialog self);
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
extern "C" void TVisitHistoryDialog_EndDialog(TVisitHistoryDialog self);
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TVisitHistoryDialog_Wnd(TVisitHistoryDialog self);
using TBrowserVisit = TBrowserVisit_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
extern "C" TVisitHistoryDialog VisitHistoryDialog_New(TBrowserVisit* in_visit_history, TStandardBrowser in_browser);

using TRect = TRect_;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using TVisitHistorySubmenu = TVisitHistorySubmenu_;
using TWave = TWave_;
static TVisitHistorySubmenu* VisitHistorySubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TVisitHistoryDialog in_dialog) __asm__("VisitHistorySubmenu_New");
static __attribute__((used)) TVisitHistorySubmenu* VisitHistorySubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TVisitHistoryDialog in_dialog) {
    DDON_STUB("VisitHistorySubmenu_New")
    return nullptr;
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool VisitHistoryDialog_WBP(TWnd self, TEvent* in_event) __asm__("VisitHistoryDialog_WBP");
static __attribute__((used)) slim_bool VisitHistoryDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("VisitHistoryDialog_WBP")
    return {};
}

using TVisitHistorySubmenu = TVisitHistorySubmenu_;
static void TVisitHistorySubmenu_Delete(TVisitHistorySubmenu* self) __asm__("TVisitHistorySubmenu_Delete");
static __attribute__((used)) void TVisitHistorySubmenu_Delete(TVisitHistorySubmenu* self) {
    DDON_STUB("TVisitHistorySubmenu_Delete")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_DeleteStringBuffer(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_DeleteStringBuffer");
static __attribute__((used)) void TVisitHistoryDialog_DeleteStringBuffer(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_DeleteStringBuffer")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_SetupIndices(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_SetupIndices");
static __attribute__((used)) void TVisitHistoryDialog_SetupIndices(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_SetupIndices")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static slim_int TVisitHistoryDialog_Items(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_Items");
static __attribute__((used)) slim_int TVisitHistoryDialog_Items(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Items")
    return {};
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool VisitHistoryDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("VisitHistoryDialog_HandlePaint");
static __attribute__((used)) slim_bool VisitHistoryDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("VisitHistoryDialog_HandlePaint")
    return {};
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistorySubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("VisitHistorySubmenu_HandleActionProc");
static __attribute__((used)) void VisitHistorySubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("VisitHistorySubmenu_HandleActionProc")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistorySubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("VisitHistorySubmenu_SetupItemProc");
static __attribute__((used)) void VisitHistorySubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("VisitHistorySubmenu_SetupItemProc")
    /* stub */
}

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void VisitHistorySubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("VisitHistorySubmenu_CloseProc");
static __attribute__((used)) void VisitHistorySubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("VisitHistorySubmenu_CloseProc")
    /* stub */
}

using TVisitHistorySubmenu = TVisitHistorySubmenu_;
static void TVisitHistorySubmenu_EndDialog(TVisitHistorySubmenu* self) __asm__("TVisitHistorySubmenu_EndDialog");
static __attribute__((used)) void TVisitHistorySubmenu_EndDialog(TVisitHistorySubmenu* self) {
    DDON_STUB("TVisitHistorySubmenu_EndDialog")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TVisitHistoryDialog_SetupDeleteDialog(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_SetupDeleteDialog");
static __attribute__((used)) TWnd TVisitHistoryDialog_SetupDeleteDialog(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_SetupDeleteDialog")
    return {};
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_DeleteVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_DeleteVisitHistory");
static __attribute__((used)) void TVisitHistoryDialog_DeleteVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_DeleteVisitHistory")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_DeleteAllVisitHistorys(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_DeleteAllVisitHistorys");
static __attribute__((used)) void TVisitHistoryDialog_DeleteAllVisitHistorys(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_DeleteAllVisitHistorys")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_OpenVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_OpenVisitHistory");
static __attribute__((used)) void TVisitHistoryDialog_OpenVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_OpenVisitHistory")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_ToggleDisplay(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_ToggleDisplay");
static __attribute__((used)) void TVisitHistoryDialog_ToggleDisplay(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_ToggleDisplay")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_Update(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_Update");
static __attribute__((used)) void TVisitHistoryDialog_Update(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Update")
    /* stub */
}

using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool VisitHistoryDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("VisitHistoryDialog_TableCompoSetupProc");
static __attribute__((used)) slim_bool VisitHistoryDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("VisitHistoryDialog_TableCompoSetupProc")
    return {};
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("VisitHistoryDialog_ExecuteAtProc");
static __attribute__((used)) void VisitHistoryDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("VisitHistoryDialog_ExecuteAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("VisitHistoryDialog_OpenMenuAtProc");
static __attribute__((used)) void VisitHistoryDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("VisitHistoryDialog_OpenMenuAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("VisitHistoryDialog_UpdateInfoAtProc");
static __attribute__((used)) void VisitHistoryDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("VisitHistoryDialog_UpdateInfoAtProc")
    /* stub */
}

using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int VisitHistoryDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("VisitHistoryDialog_ItemNumProc");
static __attribute__((used)) slim_int VisitHistoryDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("VisitHistoryDialog_ItemNumProc")
    return {};
}

using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_CloseDialogProc(slim_opaque in_owner) __asm__("VisitHistoryDialog_CloseDialogProc");
static __attribute__((used)) void VisitHistoryDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("VisitHistoryDialog_CloseDialogProc")
    /* stub */
}

using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("VisitHistoryDialog_ProcessEmptyListProc");
static __attribute__((used)) void VisitHistoryDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("VisitHistoryDialog_ProcessEmptyListProc")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_UpdateInfoLabel(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_UpdateInfoLabel");
static __attribute__((used)) void TVisitHistoryDialog_UpdateInfoLabel(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_UpdateInfoLabel")
    /* stub */
}

using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_UpdateInfoLabelIndexNum(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_UpdateInfoLabelIndexNum");
static __attribute__((used)) void TVisitHistoryDialog_UpdateInfoLabelIndexNum(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

using TVisitHistorySubmenu = TVisitHistorySubmenu_;
static void TVisitHistorySubmenu_DoModal(TVisitHistorySubmenu* self) __asm__("TVisitHistorySubmenu_DoModal");
static __attribute__((used)) void TVisitHistorySubmenu_DoModal(TVisitHistorySubmenu* self) {
    DDON_STUB("TVisitHistorySubmenu_DoModal")
    /* stub */
}

__attribute__((weak)) TVisitHistoryDialog VisitHistoryDialog_New(TBrowserVisit* in_visit_history, TStandardBrowser in_browser) {
    DDON_STUB("VisitHistoryDialog_New")
    return {};
}

__attribute__((weak)) void TVisitHistoryDialog_Delete(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Delete")
    /* stub */
}

__attribute__((weak)) TWnd TVisitHistoryDialog_Wnd(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Wnd")
    return {};
}

__attribute__((weak)) void TVisitHistoryDialog_DoModal(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_DoModal")
    /* stub */
}

__attribute__((weak)) void TVisitHistoryDialog_EndDialog(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_EndDialog")
    /* stub */
}


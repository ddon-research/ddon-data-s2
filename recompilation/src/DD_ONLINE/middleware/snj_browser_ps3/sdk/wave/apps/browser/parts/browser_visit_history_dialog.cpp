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
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool VisitHistoryDialog_WBP(TWnd self, TEvent* in_event) __asm__("VisitHistoryDialog_WBP");
using TVisitHistorySubmenu = TVisitHistorySubmenu_;
static void TVisitHistorySubmenu_Delete(TVisitHistorySubmenu* self) __asm__("TVisitHistorySubmenu_Delete");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_DeleteStringBuffer(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_DeleteStringBuffer");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_SetupIndices(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_SetupIndices");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static slim_int TVisitHistoryDialog_Items(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_Items");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool VisitHistoryDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("VisitHistoryDialog_HandlePaint");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistorySubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("VisitHistorySubmenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistorySubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("VisitHistorySubmenu_SetupItemProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void VisitHistorySubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("VisitHistorySubmenu_CloseProc");
using TVisitHistorySubmenu = TVisitHistorySubmenu_;
static void TVisitHistorySubmenu_EndDialog(TVisitHistorySubmenu* self) __asm__("TVisitHistorySubmenu_EndDialog");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TVisitHistoryDialog_SetupDeleteDialog(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_SetupDeleteDialog");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_DeleteVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_DeleteVisitHistory");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_DeleteAllVisitHistorys(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_DeleteAllVisitHistorys");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_OpenVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_OpenVisitHistory");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_ToggleDisplay(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_ToggleDisplay");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
static void TVisitHistoryDialog_Update(TVisitHistoryDialog self) __asm__("TVisitHistoryDialog_Update");
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool VisitHistoryDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("VisitHistoryDialog_TableCompoSetupProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("VisitHistoryDialog_ExecuteAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("VisitHistoryDialog_OpenMenuAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("VisitHistoryDialog_UpdateInfoAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int VisitHistoryDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("VisitHistoryDialog_ItemNumProc");
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_CloseDialogProc(slim_opaque in_owner) __asm__("VisitHistoryDialog_CloseDialogProc");
using slim_opaque = slim_opaque_*;
static void VisitHistoryDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("VisitHistoryDialog_ProcessEmptyListProc");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_UpdateInfoLabel(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_UpdateInfoLabel");
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using slim_int = int;
static void TVisitHistoryDialog_UpdateInfoLabelIndexNum(TVisitHistoryDialog self, slim_int in_item_idx) __asm__("TVisitHistoryDialog_UpdateInfoLabelIndexNum");
using TVisitHistorySubmenu = TVisitHistorySubmenu_;
static void TVisitHistorySubmenu_DoModal(TVisitHistorySubmenu* self) __asm__("TVisitHistorySubmenu_DoModal");
__attribute__((weak)) TVisitHistoryDialog VisitHistoryDialog_New(TBrowserVisit* in_visit_history, TStandardBrowser in_browser) {
    DDON_STUB("VisitHistoryDialog_New")
    return {};
}

static __attribute__((used)) TVisitHistorySubmenu* VisitHistorySubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TVisitHistoryDialog in_dialog) {
    DDON_STUB("VisitHistorySubmenu_New")
    return nullptr;
}

static __attribute__((used)) slim_bool VisitHistoryDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("VisitHistoryDialog_WBP")
    return {};
}

static __attribute__((used)) void TVisitHistorySubmenu_Delete(TVisitHistorySubmenu* self) {
    DDON_STUB("TVisitHistorySubmenu_Delete")
    /* stub */
}

__attribute__((weak)) void TVisitHistoryDialog_Delete(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_DeleteStringBuffer(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_DeleteStringBuffer")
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

static __attribute__((used)) void TVisitHistoryDialog_SetupIndices(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_SetupIndices")
    /* stub */
}

static __attribute__((used)) slim_int TVisitHistoryDialog_Items(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Items")
    return {};
}

__attribute__((weak)) void TVisitHistoryDialog_EndDialog(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_EndDialog")
    /* stub */
}

static __attribute__((used)) slim_bool VisitHistoryDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("VisitHistoryDialog_HandlePaint")
    return {};
}

static __attribute__((used)) void VisitHistorySubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("VisitHistorySubmenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void VisitHistorySubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("VisitHistorySubmenu_SetupItemProc")
    /* stub */
}

static __attribute__((used)) void VisitHistorySubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("VisitHistorySubmenu_CloseProc")
    /* stub */
}

static __attribute__((used)) void TVisitHistorySubmenu_EndDialog(TVisitHistorySubmenu* self) {
    DDON_STUB("TVisitHistorySubmenu_EndDialog")
    /* stub */
}

static __attribute__((used)) TWnd TVisitHistoryDialog_SetupDeleteDialog(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_SetupDeleteDialog")
    return {};
}

static __attribute__((used)) void TVisitHistoryDialog_DeleteVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_DeleteVisitHistory")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_DeleteAllVisitHistorys(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_DeleteAllVisitHistorys")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_OpenVisitHistory(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_OpenVisitHistory")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_ToggleDisplay(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_ToggleDisplay")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_Update(TVisitHistoryDialog self) {
    DDON_STUB("TVisitHistoryDialog_Update")
    /* stub */
}

static __attribute__((used)) slim_bool VisitHistoryDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("VisitHistoryDialog_TableCompoSetupProc")
    return {};
}

static __attribute__((used)) void VisitHistoryDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("VisitHistoryDialog_ExecuteAtProc")
    /* stub */
}

static __attribute__((used)) void VisitHistoryDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("VisitHistoryDialog_OpenMenuAtProc")
    /* stub */
}

static __attribute__((used)) void VisitHistoryDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("VisitHistoryDialog_UpdateInfoAtProc")
    /* stub */
}

static __attribute__((used)) slim_int VisitHistoryDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("VisitHistoryDialog_ItemNumProc")
    return {};
}

static __attribute__((used)) void VisitHistoryDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("VisitHistoryDialog_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void VisitHistoryDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("VisitHistoryDialog_ProcessEmptyListProc")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_UpdateInfoLabel(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_UpdateInfoLabel")
    /* stub */
}

static __attribute__((used)) void TVisitHistoryDialog_UpdateInfoLabelIndexNum(TVisitHistoryDialog self, slim_int in_item_idx) {
    DDON_STUB("TVisitHistoryDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

static __attribute__((used)) void TVisitHistorySubmenu_DoModal(TVisitHistorySubmenu* self) {
    DDON_STUB("TVisitHistorySubmenu_DoModal")
    /* stub */
}


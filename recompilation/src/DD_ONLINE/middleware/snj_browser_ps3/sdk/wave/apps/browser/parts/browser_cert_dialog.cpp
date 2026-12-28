// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_cert_dialog.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/ssl/cert.h"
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

using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TBrowserCertDialog BrowserCertDialog_New(TStandardBrowser in_browser);
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
extern "C" void TBrowserCertDialog_Delete(TBrowserCertDialog self);
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using TCertList = iTCertList_* *;
using slim_int = int;
extern "C" void TBrowserCertDialog_DoModal(TBrowserCertDialog self, TCertList in_cert_list, slim_int in_id);
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
extern "C" void TBrowserCertDialog_EndDialog(TBrowserCertDialog self);
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using TCertList = iTCertList_* *;
using slim_bool = unsigned int;
extern "C" slim_bool TBrowserCertDialog_LoadCertList(TBrowserCertDialog self, TCertList in_list);
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TBrowserCertDialog_Wnd(TBrowserCertDialog self);

using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using TBrowserCertSubmenu = TBrowserCertSubmenu_;
using TRect = TRect_;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using TWave = TWave_;
static TBrowserCertSubmenu* BrowserCertSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TBrowserCertDialog in_dialog) __asm__("BrowserCertSubmenu_New");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BrowserCertDialog_WBP(TWnd self, TEvent* in_event) __asm__("BrowserCertDialog_WBP");
using TBrowserCertSubmenu = TBrowserCertSubmenu_;
static void TBrowserCertSubmenu_Delete(TBrowserCertSubmenu* self) __asm__("TBrowserCertSubmenu_Delete");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
static void TBrowserCertDialog_DeleteStringBuffer(TBrowserCertDialog self) __asm__("TBrowserCertDialog_DeleteStringBuffer");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using slim_int = int;
static slim_int TBrowserCertDialog_Items(TBrowserCertDialog self) __asm__("TBrowserCertDialog_Items");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool BrowserCertDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("BrowserCertDialog_HandlePaint");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserCertSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("BrowserCertSubmenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserCertSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("BrowserCertSubmenu_SetupItemProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void BrowserCertSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("BrowserCertSubmenu_CloseProc");
using TBrowserCertSubmenu = TBrowserCertSubmenu_;
static void TBrowserCertSubmenu_EndDialog(TBrowserCertSubmenu* self) __asm__("TBrowserCertSubmenu_EndDialog");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TBrowserCertDialog_IsValid(TBrowserCertDialog self, slim_int in_item_idx) __asm__("TBrowserCertDialog_IsValid");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using slim_bool = unsigned int;
using slim_int = int;
static void TBrowserCertDialog_SetValid(TBrowserCertDialog self, slim_int in_item_idx, slim_bool in_valid) __asm__("TBrowserCertDialog_SetValid");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
static void TBrowserCertDialog_Update(TBrowserCertDialog self) __asm__("TBrowserCertDialog_Update");
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool BrowserCertDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("BrowserCertDialog_TableCompoSetupProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserCertDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BrowserCertDialog_ExecuteAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserCertDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BrowserCertDialog_OpenMenuAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserCertDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("BrowserCertDialog_UpdateInfoAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int BrowserCertDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("BrowserCertDialog_ItemNumProc");
using slim_opaque = slim_opaque_*;
static void BrowserCertDialog_CloseDialogProc(slim_opaque in_owner) __asm__("BrowserCertDialog_CloseDialogProc");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using slim_int = int;
static void TBrowserCertDialog_UpdateInfoLabelIndexNum(TBrowserCertDialog self, slim_int in_item_idx) __asm__("TBrowserCertDialog_UpdateInfoLabelIndexNum");
using TBrowserCertSubmenu = TBrowserCertSubmenu_;
static void TBrowserCertSubmenu_DoModal(TBrowserCertSubmenu* self) __asm__("TBrowserCertSubmenu_DoModal");
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using slim_int = int;
static void TBrowserCertDialog_ShowInformation(TBrowserCertDialog self, slim_int in_item_idx) __asm__("TBrowserCertDialog_ShowInformation");
__attribute__((weak)) TBrowserCertDialog BrowserCertDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("BrowserCertDialog_New")
    return {};
}

static __attribute__((used)) TBrowserCertSubmenu* BrowserCertSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TBrowserCertDialog in_dialog) {
    DDON_STUB("BrowserCertSubmenu_New")
    return nullptr;
}

static __attribute__((used)) slim_bool BrowserCertDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("BrowserCertDialog_WBP")
    return {};
}

static __attribute__((used)) void TBrowserCertSubmenu_Delete(TBrowserCertSubmenu* self) {
    DDON_STUB("TBrowserCertSubmenu_Delete")
    /* stub */
}

__attribute__((weak)) void TBrowserCertDialog_Delete(TBrowserCertDialog self) {
    DDON_STUB("TBrowserCertDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TBrowserCertDialog_DeleteStringBuffer(TBrowserCertDialog self) {
    DDON_STUB("TBrowserCertDialog_DeleteStringBuffer")
    /* stub */
}

__attribute__((weak)) TWnd TBrowserCertDialog_Wnd(TBrowserCertDialog self) {
    DDON_STUB("TBrowserCertDialog_Wnd")
    return {};
}

__attribute__((weak)) void TBrowserCertDialog_DoModal(TBrowserCertDialog self, TCertList in_cert_list, slim_int in_id) {
    DDON_STUB("TBrowserCertDialog_DoModal")
    /* stub */
}

static __attribute__((used)) slim_int TBrowserCertDialog_Items(TBrowserCertDialog self) {
    DDON_STUB("TBrowserCertDialog_Items")
    return {};
}

__attribute__((weak)) void TBrowserCertDialog_EndDialog(TBrowserCertDialog self) {
    DDON_STUB("TBrowserCertDialog_EndDialog")
    /* stub */
}

__attribute__((weak)) slim_bool TBrowserCertDialog_LoadCertList(TBrowserCertDialog self, TCertList in_list) {
    DDON_STUB("TBrowserCertDialog_LoadCertList")
    return {};
}

static __attribute__((used)) slim_bool BrowserCertDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("BrowserCertDialog_HandlePaint")
    return {};
}

static __attribute__((used)) void BrowserCertSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("BrowserCertSubmenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void BrowserCertSubmenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("BrowserCertSubmenu_SetupItemProc")
    /* stub */
}

static __attribute__((used)) void BrowserCertSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("BrowserCertSubmenu_CloseProc")
    /* stub */
}

static __attribute__((used)) void TBrowserCertSubmenu_EndDialog(TBrowserCertSubmenu* self) {
    DDON_STUB("TBrowserCertSubmenu_EndDialog")
    /* stub */
}

static __attribute__((used)) slim_bool TBrowserCertDialog_IsValid(TBrowserCertDialog self, slim_int in_item_idx) {
    DDON_STUB("TBrowserCertDialog_IsValid")
    return {};
}

static __attribute__((used)) void TBrowserCertDialog_SetValid(TBrowserCertDialog self, slim_int in_item_idx, slim_bool in_valid) {
    DDON_STUB("TBrowserCertDialog_SetValid")
    /* stub */
}

static __attribute__((used)) void TBrowserCertDialog_Update(TBrowserCertDialog self) {
    DDON_STUB("TBrowserCertDialog_Update")
    /* stub */
}

static __attribute__((used)) slim_bool BrowserCertDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("BrowserCertDialog_TableCompoSetupProc")
    return {};
}

static __attribute__((used)) void BrowserCertDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BrowserCertDialog_ExecuteAtProc")
    /* stub */
}

static __attribute__((used)) void BrowserCertDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BrowserCertDialog_OpenMenuAtProc")
    /* stub */
}

static __attribute__((used)) void BrowserCertDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("BrowserCertDialog_UpdateInfoAtProc")
    /* stub */
}

static __attribute__((used)) slim_int BrowserCertDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("BrowserCertDialog_ItemNumProc")
    return {};
}

static __attribute__((used)) void BrowserCertDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("BrowserCertDialog_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void TBrowserCertDialog_UpdateInfoLabelIndexNum(TBrowserCertDialog self, slim_int in_item_idx) {
    DDON_STUB("TBrowserCertDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

static __attribute__((used)) void TBrowserCertSubmenu_DoModal(TBrowserCertSubmenu* self) {
    DDON_STUB("TBrowserCertSubmenu_DoModal")
    /* stub */
}

static __attribute__((used)) void TBrowserCertDialog_ShowInformation(TBrowserCertDialog self, slim_int in_item_idx) {
    DDON_STUB("TBrowserCertDialog_ShowInformation")
    /* stub */
}


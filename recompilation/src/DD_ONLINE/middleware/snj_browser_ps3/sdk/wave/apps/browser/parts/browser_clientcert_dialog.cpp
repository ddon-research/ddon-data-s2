// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_clientcert_dialog.h"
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

using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TClientCertDialog ClientCertDialog_New(TStandardBrowser in_browser);
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
extern "C" void TClientCertDialog_Delete(TClientCertDialog self);
using TCertList = iTCertList_* *;
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
extern "C" void TClientCertDialog_DoModal(TClientCertDialog self, TCertList in_cert_list);
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
extern "C" void TClientCertDialog_EndDialog(TClientCertDialog self);
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TClientCertDialog_Wnd(TClientCertDialog self);

using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using TClientCertSubmenu = TClientCertSubmenu_;
using TRect = TRect_;
using TTabbedMenuInfo = TTabbedMenuInfo_;
using TWave = TWave_;
static TClientCertSubmenu* ClientCertSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TClientCertDialog in_dialog) __asm__("ClientCertSubmenu_New");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ClientCertDialog_WBP(TWnd self, TEvent* in_event) __asm__("ClientCertDialog_WBP");
using TClientCertSubmenu = TClientCertSubmenu_;
static void TClientCertSubmenu_Delete(TClientCertSubmenu* self) __asm__("TClientCertSubmenu_Delete");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
static void TClientCertDialog_DeleteStringBuffer(TClientCertDialog self) __asm__("TClientCertDialog_DeleteStringBuffer");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using slim_int = int;
static slim_int TClientCertDialog_Items(TClientCertDialog self) __asm__("TClientCertDialog_Items");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
static void TClientCertDialog_TidyStringBuffer(TClientCertDialog self) __asm__("TClientCertDialog_TidyStringBuffer");
using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ClientCertDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("ClientCertDialog_HandlePaint");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void ClientCertSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("ClientCertSubmenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void ClientCertSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("ClientCertSubmenu_CloseProc");
using TClientCertSubmenu = TClientCertSubmenu_;
static void TClientCertSubmenu_EndDialog(TClientCertSubmenu* self) __asm__("TClientCertSubmenu_EndDialog");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
static void TClientCertDialog_Update(TClientCertDialog self) __asm__("TClientCertDialog_Update");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using slim_int = int;
static slim_int TClientCertDialog_DoModalDeleteDialog(TClientCertDialog self, slim_int in_selected_idx) __asm__("TClientCertDialog_DoModalDeleteDialog");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using slim_int = int;
static void TClientCertDialog_DeleteClientCert(TClientCertDialog self, slim_int in_item_idx) __asm__("TClientCertDialog_DeleteClientCert");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
static void TClientCertDialog_DeleteAllClientCerts(TClientCertDialog self) __asm__("TClientCertDialog_DeleteAllClientCerts");
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool ClientCertDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) __asm__("ClientCertDialog_TableCompoSetupProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void ClientCertDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("ClientCertDialog_ExecuteAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void ClientCertDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("ClientCertDialog_OpenMenuAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void ClientCertDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) __asm__("ClientCertDialog_UpdateInfoAtProc");
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int ClientCertDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) __asm__("ClientCertDialog_ItemNumProc");
using slim_opaque = slim_opaque_*;
static void ClientCertDialog_CloseDialogProc(slim_opaque in_owner) __asm__("ClientCertDialog_CloseDialogProc");
using slim_opaque = slim_opaque_*;
static void ClientCertDialog_ProcessEmptyListProc(slim_opaque in_owner) __asm__("ClientCertDialog_ProcessEmptyListProc");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using slim_int = int;
static void TClientCertDialog_UpdateInfoLabelIndexNum(TClientCertDialog self, slim_int in_item_idx) __asm__("TClientCertDialog_UpdateInfoLabelIndexNum");
using TClientCertSubmenu = TClientCertSubmenu_;
static void TClientCertSubmenu_DoModal(TClientCertSubmenu* self) __asm__("TClientCertSubmenu_DoModal");
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using slim_int = int;
static void TClientCertDialog_ShowInformation(TClientCertDialog self, slim_int in_item_idx) __asm__("TClientCertDialog_ShowInformation");
__attribute__((weak)) TClientCertDialog ClientCertDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("ClientCertDialog_New")
    return {};
}

static __attribute__((used)) TClientCertSubmenu* ClientCertSubmenu_New(TTabbedMenuInfo* in_menu_info, TRect* in_table_rect, TWave* in_wave, TClientCertDialog in_dialog) {
    DDON_STUB("ClientCertSubmenu_New")
    return nullptr;
}

static __attribute__((used)) slim_bool ClientCertDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("ClientCertDialog_WBP")
    return {};
}

static __attribute__((used)) void TClientCertSubmenu_Delete(TClientCertSubmenu* self) {
    DDON_STUB("TClientCertSubmenu_Delete")
    /* stub */
}

__attribute__((weak)) void TClientCertDialog_Delete(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_Delete")
    /* stub */
}

static __attribute__((used)) void TClientCertDialog_DeleteStringBuffer(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_DeleteStringBuffer")
    /* stub */
}

__attribute__((weak)) TWnd TClientCertDialog_Wnd(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_Wnd")
    return {};
}

__attribute__((weak)) void TClientCertDialog_DoModal(TClientCertDialog self, TCertList in_cert_list) {
    DDON_STUB("TClientCertDialog_DoModal")
    /* stub */
}

static __attribute__((used)) slim_int TClientCertDialog_Items(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_Items")
    return {};
}

__attribute__((weak)) void TClientCertDialog_EndDialog(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_EndDialog")
    /* stub */
}

static __attribute__((used)) void TClientCertDialog_TidyStringBuffer(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_TidyStringBuffer")
    /* stub */
}

static __attribute__((used)) slim_bool ClientCertDialog_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("ClientCertDialog_HandlePaint")
    return {};
}

static __attribute__((used)) void ClientCertSubmenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("ClientCertSubmenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void ClientCertSubmenu_CloseProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("ClientCertSubmenu_CloseProc")
    /* stub */
}

static __attribute__((used)) void TClientCertSubmenu_EndDialog(TClientCertSubmenu* self) {
    DDON_STUB("TClientCertSubmenu_EndDialog")
    /* stub */
}

static __attribute__((used)) void TClientCertDialog_Update(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_Update")
    /* stub */
}

static __attribute__((used)) slim_int TClientCertDialog_DoModalDeleteDialog(TClientCertDialog self, slim_int in_selected_idx) {
    DDON_STUB("TClientCertDialog_DoModalDeleteDialog")
    return {};
}

static __attribute__((used)) void TClientCertDialog_DeleteClientCert(TClientCertDialog self, slim_int in_item_idx) {
    DDON_STUB("TClientCertDialog_DeleteClientCert")
    /* stub */
}

static __attribute__((used)) void TClientCertDialog_DeleteAllClientCerts(TClientCertDialog self) {
    DDON_STUB("TClientCertDialog_DeleteAllClientCerts")
    /* stub */
}

static __attribute__((used)) slim_bool ClientCertDialog_TableCompoSetupProc(TWnd in_table, slim_int in_column, slim_int in_row, TTableCompoCellInfo* out_cell_info) {
    DDON_STUB("ClientCertDialog_TableCompoSetupProc")
    return {};
}

static __attribute__((used)) void ClientCertDialog_ExecuteAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("ClientCertDialog_ExecuteAtProc")
    /* stub */
}

static __attribute__((used)) void ClientCertDialog_OpenMenuAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("ClientCertDialog_OpenMenuAtProc")
    /* stub */
}

static __attribute__((used)) void ClientCertDialog_UpdateInfoAtProc(slim_opaque in_data_list, slim_opaque in_owner, slim_int in_item_idx) {
    DDON_STUB("ClientCertDialog_UpdateInfoAtProc")
    /* stub */
}

static __attribute__((used)) slim_int ClientCertDialog_ItemNumProc(slim_opaque in_data_list, slim_opaque in_owner) {
    DDON_STUB("ClientCertDialog_ItemNumProc")
    return {};
}

static __attribute__((used)) void ClientCertDialog_CloseDialogProc(slim_opaque in_owner) {
    DDON_STUB("ClientCertDialog_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void ClientCertDialog_ProcessEmptyListProc(slim_opaque in_owner) {
    DDON_STUB("ClientCertDialog_ProcessEmptyListProc")
    /* stub */
}

static __attribute__((used)) void TClientCertDialog_UpdateInfoLabelIndexNum(TClientCertDialog self, slim_int in_item_idx) {
    DDON_STUB("TClientCertDialog_UpdateInfoLabelIndexNum")
    /* stub */
}

static __attribute__((used)) void TClientCertSubmenu_DoModal(TClientCertSubmenu* self) {
    DDON_STUB("TClientCertSubmenu_DoModal")
    /* stub */
}

static __attribute__((used)) void TClientCertDialog_ShowInformation(TClientCertDialog self, slim_int in_item_idx) {
    DDON_STUB("TClientCertDialog_ShowInformation")
    /* stub */
}


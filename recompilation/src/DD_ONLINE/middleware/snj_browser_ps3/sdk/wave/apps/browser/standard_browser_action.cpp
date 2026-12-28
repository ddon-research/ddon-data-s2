// Reconstructed from the game's DWARF debug information.
#include <new>
#include "standard_browser_action.h"
#include "../../../sdk/app/appmngr.h"
#include "../../../../slim/slim/basis/base.h"
#include "../../../../../../../generated/shared/browser.h"
#include "parts/browser_cert_dialog.h"
#include "parts/browser_clientcert_dialog.h"
#include "parts/browser_clientcert_import_dialog.h"
#include "parts/browser_menu.h"
#include "parts/browser_pagememo_dialog.h"
#include "parts/browser_title_area.h"
#include "parts/browser_toolbar.h"
#include "parts/browser_visit_history_dialog.h"
#include "../../../sdk/libbrow/brwlib.h"
#include "../../../../slim/slim/ssl/cert.h"
#include "../../../../slim/slim/basis/clib.h"
#include "../../../../slim/slim/codec/codec.h"
#include "../../../../slim/slim/inet/content.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "../../../sdk/app/netmngr.h"
#include "../../../../slim/slim/www/pagesave.h"
#include "../common/prefdlg.h"
#include "../../../sdk/app/repository.h"
#include "stdbrwsr.h"
#include "../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_CloseMenu(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_CloseTab(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_CloseToolBar(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TStandardBrowser_CommonSettingDialog(TStandardBrowser self, slim_int in_id, TWnd in_parent);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_DeleteCookie(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_EnableVP(TStandardBrowser self, slim_bool in_enable);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Exit(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_GoHome(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_GoStart(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TStandardBrowser_HandleAction(TStandardBrowser self, slim_int in_id);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_int = int;
extern "C" void TStandardBrowser_HistoryBackForward(TStandardBrowser self, slim_int in_move);
using TCertList = iTCertList_* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_ImportClientCert(TStandardBrowser self, TCertList in_list);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
extern "C" void TStandardBrowser_NotificationDialogWithStopScript(TStandardBrowser self, slim_char* in_msg, slim_bool* out_stop);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenBrowserInfoDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenCACertDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenCacheDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenClientCertDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_OpenMenu(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_OpenNewTab(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenPageInfoDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenPageMemo(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenProxyDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenRootCertDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenSecurityDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenServerCertDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenTranslateDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenURLInputDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenViewDetailDialog(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_OpenVisitHistory(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_int = int;
extern "C" void TStandardBrowser_OpeningMoreTab(TStandardBrowser self, slim_int in_tabcnt);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_PageLoad(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_SaveCurrentPageAsPageMemo(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_int = int;
extern "C" slim_int TStandardBrowser_SaveLinkTarget(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" void TStandardBrowser_SetConnectionState(TStandardBrowser self, slim_bool in_connecting);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_SetCurrentPageToHomePage(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_SetCurrentPageToLastPage(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" void TStandardBrowser_SetDocState(TStandardBrowser self, slim_bool in_start);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_SwitchLineConnection(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_UpdateBackForwardButton(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_UpdateScrollIndicator(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_UpdateTabMenuButton(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_UpdateToolBar(TStandardBrowser self);

using TSaveLinkTargetInfo = TSaveLinkTargetInfo_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TSaveLinkTargetInfo_Initialize(TSaveLinkTargetInfo* self, TStandardBrowser stdbrowser) __asm__("TSaveLinkTargetInfo_Initialize");
using TSaveLinkTargetInfo = TSaveLinkTargetInfo_;
static void TSaveLinkTargetInfo_Finalize(TSaveLinkTargetInfo* self) __asm__("TSaveLinkTargetInfo_Finalize");
using TSaveLinkTargetInfo = TSaveLinkTargetInfo_;
using slim_int = int;
static slim_int TSaveLinkTarget_AutoCrawl_SaveLinkTarget(TSaveLinkTargetInfo* in_info) __asm__("TSaveLinkTarget_AutoCrawl_SaveLinkTarget");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TStandardBrowser_CommonSettingGetItemInfo(TStandardBrowser self, slim_int in_id, slim_int* out_items, slim_opaque* out_item, slim_int* out_dialog_id) __asm__("TStandardBrowser_CommonSettingGetItemInfo");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool CommonSettingDialog_WBP(TWnd self, TEvent* in_event) __asm__("CommonSettingDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool CommonSettingDialog_List_WBP(TWnd self, TEvent* in_event) __asm__("CommonSettingDialog_List_WBP");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_int = int;
static slim_int TStandardBrowser_AdjustDefaultFocus(TStandardBrowser self, slim_int in_id) __asm__("TStandardBrowser_AdjustDefaultFocus");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TStandardBrowser_AdjustListDialogStyle(TStandardBrowser self, TWnd in_dialog_wnd, TWnd in_list_wnd, TWnd in_parent, slim_int in_item_count, slim_int in_text_len, slim_int in_item_image_width) __asm__("TStandardBrowser_AdjustListDialogStyle");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TStandardBrowser_SetChangedConfiguration(TStandardBrowser self, TWnd in_wnd, slim_int in_index, slim_int in_id) __asm__("TStandardBrowser_SetChangedConfiguration");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool SecurityDialog_WBP(TWnd self, TEvent* in_event) __asm__("SecurityDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool CacheDialog_WBP(TWnd self, TEvent* in_event) __asm__("CacheDialog_WBP");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool ProxyDialog_WBP(TWnd self, TEvent* in_event) __asm__("ProxyDialog_WBP");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TStandardBrowser_OpenCertDialog(TStandardBrowser self, slim_int in_id) __asm__("TStandardBrowser_OpenCertDialog");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TStandardBrowser_RestoreCurrentTab(TStandardBrowser self) __asm__("TStandardBrowser_RestoreCurrentTab");
using slim_object = void*;
using TWnd = slim_object;
static void ProxyDialog_SetupItems(TWnd self) __asm__("ProxyDialog_SetupItems");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool CommonSettingDialog_List_HandleAction(TWnd self, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("CommonSettingDialog_List_HandleAction");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool CommonSettingDialog_List_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("CommonSettingDialog_List_HandleKeyPress");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool CommonSettingDialog_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("CommonSettingDialog_HandleKeyPress");
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static slim_bool SaveLinkTargetDialog_ReplaceLabel(TWnd in_dialog, slim_int in_id, slim_int in_argc, slim_char* * in_argv) __asm__("SaveLinkTargetDialog_ReplaceLabel");
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void SaveLinkTargetcallback(TWnd dialog, slim_opaque in_arg) __asm__("SaveLinkTargetcallback");
__attribute__((weak)) slim_bool TStandardBrowser_EnableVP(TStandardBrowser self, slim_bool in_enable) {
    DDON_STUB("TStandardBrowser_EnableVP")
    return {};
}

__attribute__((weak)) void TStandardBrowser_UpdateTabMenuButton(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_UpdateTabMenuButton")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_CloseToolBar(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_CloseToolBar")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_CloseMenu(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_CloseMenu")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_UpdateToolBar(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_UpdateToolBar")
    /* stub */
}

__attribute__((weak)) slim_bool TStandardBrowser_Exit(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_Exit")
    return {};
}

__attribute__((weak)) void TStandardBrowser_GoStart(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_GoStart")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_GoHome(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_GoHome")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_OpeningMoreTab(TStandardBrowser self, slim_int in_tabcnt) {
    DDON_STUB("TStandardBrowser_OpeningMoreTab")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_UpdateBackForwardButton(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_UpdateBackForwardButton")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_HistoryBackForward(TStandardBrowser self, slim_int in_move) {
    DDON_STUB("TStandardBrowser_HistoryBackForward")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_SetDocState(TStandardBrowser self, slim_bool in_start) {
    DDON_STUB("TStandardBrowser_SetDocState")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_SetConnectionState(TStandardBrowser self, slim_bool in_connecting) {
    DDON_STUB("TStandardBrowser_SetConnectionState")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_PageLoad(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_PageLoad")
    /* stub */
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenURLInputDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenURLInputDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenVisitHistory(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenVisitHistory")
    return {};
}

__attribute__((weak)) void TStandardBrowser_OpenMenu(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenMenu")
    /* stub */
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenPageMemo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenPageMemo")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_SetCurrentPageToHomePage(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SetCurrentPageToHomePage")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_SetCurrentPageToLastPage(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SetCurrentPageToLastPage")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_SaveCurrentPageAsPageMemo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SaveCurrentPageAsPageMemo")
    return {};
}

__attribute__((weak)) slim_int TStandardBrowser_SaveLinkTarget(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SaveLinkTarget")
    return {};
}

static __attribute__((used)) void TSaveLinkTargetInfo_Initialize(TSaveLinkTargetInfo* self, TStandardBrowser stdbrowser) {
    DDON_STUB("TSaveLinkTargetInfo_Initialize")
    /* stub */
}

static __attribute__((used)) void TSaveLinkTargetInfo_Finalize(TSaveLinkTargetInfo* self) {
    DDON_STUB("TSaveLinkTargetInfo_Finalize")
    /* stub */
}

static __attribute__((used)) slim_int TSaveLinkTarget_AutoCrawl_SaveLinkTarget(TSaveLinkTargetInfo* in_info) {
    DDON_STUB("TSaveLinkTarget_AutoCrawl_SaveLinkTarget")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_CommonSettingDialog(TStandardBrowser self, slim_int in_id, TWnd in_parent) {
    DDON_STUB("TStandardBrowser_CommonSettingDialog")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_CommonSettingGetItemInfo(TStandardBrowser self, slim_int in_id, slim_int* out_items, slim_opaque* out_item, slim_int* out_dialog_id) {
    DDON_STUB("TStandardBrowser_CommonSettingGetItemInfo")
    return {};
}

static __attribute__((used)) slim_bool CommonSettingDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("CommonSettingDialog_WBP")
    return {};
}

static __attribute__((used)) slim_bool CommonSettingDialog_List_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("CommonSettingDialog_List_WBP")
    return {};
}

static __attribute__((used)) slim_int TStandardBrowser_AdjustDefaultFocus(TStandardBrowser self, slim_int in_id) {
    DDON_STUB("TStandardBrowser_AdjustDefaultFocus")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_AdjustListDialogStyle(TStandardBrowser self, TWnd in_dialog_wnd, TWnd in_list_wnd, TWnd in_parent, slim_int in_item_count, slim_int in_text_len, slim_int in_item_image_width) {
    DDON_STUB("TStandardBrowser_AdjustListDialogStyle")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_SetChangedConfiguration(TStandardBrowser self, TWnd in_wnd, slim_int in_index, slim_int in_id) {
    DDON_STUB("TStandardBrowser_SetChangedConfiguration")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenViewDetailDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenViewDetailDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenSecurityDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenSecurityDialog")
    return {};
}

static __attribute__((used)) slim_bool SecurityDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("SecurityDialog_WBP")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_DeleteCookie(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_DeleteCookie")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenCacheDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenCacheDialog")
    return {};
}

static __attribute__((used)) slim_bool CacheDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("CacheDialog_WBP")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenProxyDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenProxyDialog")
    return {};
}

static __attribute__((used)) slim_bool ProxyDialog_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("ProxyDialog_WBP")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenPageInfoDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenPageInfoDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenServerCertDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenServerCertDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenRootCertDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenRootCertDialog")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_OpenCertDialog(TStandardBrowser self, slim_int in_id) {
    DDON_STUB("TStandardBrowser_OpenCertDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenCACertDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenCACertDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenClientCertDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenClientCertDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_ImportClientCert(TStandardBrowser self, TCertList in_list) {
    DDON_STUB("TStandardBrowser_ImportClientCert")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenTranslateDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenTranslateDialog")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_SwitchLineConnection(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SwitchLineConnection")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_OpenBrowserInfoDialog(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenBrowserInfoDialog")
    return {};
}

__attribute__((weak)) void TStandardBrowser_OpenNewTab(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_OpenNewTab")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_CloseTab(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_CloseTab")
    /* stub */
}

static __attribute__((used)) void TStandardBrowser_RestoreCurrentTab(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_RestoreCurrentTab")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_NotificationDialogWithStopScript(TStandardBrowser self, slim_char* in_msg, slim_bool* out_stop) {
    DDON_STUB("TStandardBrowser_NotificationDialogWithStopScript")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_UpdateScrollIndicator(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_UpdateScrollIndicator")
    /* stub */
}

__attribute__((weak)) slim_bool TStandardBrowser_HandleAction(TStandardBrowser self, slim_int in_id) {
    DDON_STUB("TStandardBrowser_HandleAction")
    return {};
}

static __attribute__((used)) void ProxyDialog_SetupItems(TWnd self) {
    DDON_STUB("ProxyDialog_SetupItems")
    /* stub */
}

static __attribute__((used)) slim_bool CommonSettingDialog_List_HandleAction(TWnd self, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("CommonSettingDialog_List_HandleAction")
    return {};
}

static __attribute__((used)) slim_bool CommonSettingDialog_List_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("CommonSettingDialog_List_HandleKeyPress")
    return {};
}

static __attribute__((used)) slim_bool CommonSettingDialog_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("CommonSettingDialog_HandleKeyPress")
    return {};
}

static __attribute__((used)) slim_bool SaveLinkTargetDialog_ReplaceLabel(TWnd in_dialog, slim_int in_id, slim_int in_argc, slim_char* * in_argv) {
    DDON_STUB("SaveLinkTargetDialog_ReplaceLabel")
    return {};
}

static __attribute__((used)) void SaveLinkTargetcallback(TWnd dialog, slim_opaque in_arg) {
    DDON_STUB("SaveLinkTargetcallback")
    /* stub */
}


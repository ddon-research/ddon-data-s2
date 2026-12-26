// Reconstructed from the game's DWARF debug information.
#include <new>
#include "appmngr.h"
#include "apppeer.h"
#include "../../../slim/slim/basis/base.h"
#include "../../../../../../generated/shared/browser.h"
#include "../../wave/apps/browser/parts/browser_cert_dialog.h"
#include "../../wave/apps/browser/parts/browser_title_area.h"
#include "../../../slim/slim/nf/browser/bruievnt.h"
#include "../../../slim/slim/nf/browser/brwfocus.h"
#include "../libbrow/brwlib.h"
#include "../../../slim/slim/ssl/cert.h"
#include "../../../slim/slim/inet/content.h"
#include "../sup/focushdl.h"
#include "../../../slim/slim/basis/guibase.h"
#include "../../../slim/slim/inet/mime.h"
#include "repository.h"
#include "../../wave/apps/browser/stdbrwsr.h"
#include "../../../slim/slim/www/visit.h"
#include "../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using TBrowserLibCallBacks = TBrowserLibCallBacks_;
extern "C" void StandardBrowser_BrowserlibSetCallBacks(TBrowserLibCallBacks* callbacks);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
extern "C" void StandardBrowser_ExtendJSDialogEnd(TAppBrowser self);
using TAppBrowserClass = TAppBrowserClass_;
using TApplicationManager = TApplicationManager_;
using TBrowser = TBrowser_;
using TRepository = TRepository_;
extern "C" void StandardBrowser_Finalize(TAppBrowserClass* in_class, TApplicationManager* in_appmngr, TBrowser* in_browser, TRepository* in_repository);
using TAppBrowserClass = TAppBrowserClass_;
using TApplicationManager = TApplicationManager_;
using TBrowser = TBrowser_;
using TBrowserLib = TBrowserLib_;
using TRepository = TRepository_;
using slim_bool = unsigned int;
extern "C" slim_bool StandardBrowser_Initialize(TAppBrowserClass* in_class, TApplicationManager* in_appmngr, TBrowser* in_browser, TRepository* in_repository, TBrowserLib* in_brwlib);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TStandardBrowser StandardBrowser_New(TAppBrowser in_app);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TAppBrowser TStandardBrowser_AppBrowser(TStandardBrowser self);
using TRect = TRect_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_ContentAreaRect(TStandardBrowser self, TRect* out_rect);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_Delete(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Finalize(TStandardBrowser self);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Initialize(TStandardBrowser self, TAppBrowser in_app);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_SetFocusToBrowser(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_SetFocusToBrowserPane(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Start(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Stop(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_Tidy(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" void TStandardBrowser_UpdatePorgressInfo(TStandardBrowser self);
using slim_int = int;
extern "C" void slimFileClosePeer(slim_int in_desc);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int slimFileOpenPeer(slim_char* in_fname, slim_int in_flag);
using slim_int = int;
extern "C" slim_int slimFileWritePeer(slim_int in_desc, void* in_buf, slim_int in_len);
extern "C" void snj_browser_standard_abort(void* stdbrw);

using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static slim_bool StandardBrowser_SubstituteUnicodeProc(slim_int in_code, slim_int in_dest_charset, slim_char* * out_s, slim_int* out_len) __asm__("StandardBrowser_SubstituteUnicodeProc");
static __attribute__((used)) slim_bool StandardBrowser_SubstituteUnicodeProc(slim_int in_code, slim_int in_dest_charset, slim_char* * out_s, slim_int* out_len) {
    DDON_STUB("StandardBrowser_SubstituteUnicodeProc")
    return {};
}

using TBrowserLib = TBrowserLib_;
static void StandardBrowser_SetupCertificates(TBrowserLib* in_brwlib) __asm__("StandardBrowser_SetupCertificates");
static __attribute__((used)) void StandardBrowser_SetupCertificates(TBrowserLib* in_brwlib) {
    DDON_STUB("StandardBrowser_SetupCertificates")
    /* stub */
}

using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static void StandardBrowser_HandlePaneEmergencyPaint(TWnd in_frame, TGraphics* in_g, slim_bool in_nocontent) __asm__("StandardBrowser_HandlePaneEmergencyPaint");
static __attribute__((used)) void StandardBrowser_HandlePaneEmergencyPaint(TWnd in_frame, TGraphics* in_g, slim_bool in_nocontent) {
    DDON_STUB("StandardBrowser_HandlePaneEmergencyPaint")
    /* stub */
}

using TUIEvent = TUIEvent_;
using TUIEventHandler = TUIEventHandler_;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_UIEventFilterPaneKeyPress(TUIEventHandler* in_handler, TUIEvent* in_event) __asm__("StandardBrowser_UIEventFilterPaneKeyPress");
static __attribute__((used)) slim_bool StandardBrowser_UIEventFilterPaneKeyPress(TUIEventHandler* in_handler, TUIEvent* in_event) {
    DDON_STUB("StandardBrowser_UIEventFilterPaneKeyPress")
    return {};
}

using TUIEvent = TUIEvent_;
using TUIEventHandler = TUIEventHandler_;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_UIEventHandlePaneKeyPress(TUIEventHandler* in_handler, TUIEvent* in_event) __asm__("StandardBrowser_UIEventHandlePaneKeyPress");
static __attribute__((used)) slim_bool StandardBrowser_UIEventHandlePaneKeyPress(TUIEventHandler* in_handler, TUIEvent* in_event) {
    DDON_STUB("StandardBrowser_UIEventHandlePaneKeyPress")
    return {};
}

using TUIEvent = TUIEvent_;
using TUIEventHandler = TUIEventHandler_;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_UIEventFilterPaneKeyRelease(TUIEventHandler* in_handler, TUIEvent* in_event) __asm__("StandardBrowser_UIEventFilterPaneKeyRelease");
static __attribute__((used)) slim_bool StandardBrowser_UIEventFilterPaneKeyRelease(TUIEventHandler* in_handler, TUIEvent* in_event) {
    DDON_STUB("StandardBrowser_UIEventFilterPaneKeyRelease")
    return {};
}

using TUIEvent = TUIEvent_;
using TUIEventHandler = TUIEventHandler_;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_UIEventHandlePaneKeyRelease(TUIEventHandler* in_handler, TUIEvent* in_event) __asm__("StandardBrowser_UIEventHandlePaneKeyRelease");
static __attribute__((used)) slim_bool StandardBrowser_UIEventHandlePaneKeyRelease(TUIEventHandler* in_handler, TUIEvent* in_event) {
    DDON_STUB("StandardBrowser_UIEventHandlePaneKeyRelease")
    return {};
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TStandardBrowser_DesirializeQueryFormatterInfo(TStandardBrowser self) __asm__("TStandardBrowser_DesirializeQueryFormatterInfo");
static __attribute__((used)) void TStandardBrowser_DesirializeQueryFormatterInfo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_DesirializeQueryFormatterInfo")
    /* stub */
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TStandardBrowser_DesirializeWebDataManagerInfo(TStandardBrowser self) __asm__("TStandardBrowser_DesirializeWebDataManagerInfo");
static __attribute__((used)) void TStandardBrowser_DesirializeWebDataManagerInfo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_DesirializeWebDataManagerInfo")
    /* stub */
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_FrameWBP(TWnd in_frame, TEvent* in_event) __asm__("StandardBrowser_FrameWBP");
static __attribute__((used)) slim_bool StandardBrowser_FrameWBP(TWnd in_frame, TEvent* in_event) {
    DDON_STUB("StandardBrowser_FrameWBP")
    return {};
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_InitializeParts(TStandardBrowser self, TWnd in_frame) __asm__("TStandardBrowser_InitializeParts");
static __attribute__((used)) slim_bool TStandardBrowser_InitializeParts(TStandardBrowser self, TWnd in_frame) {
    DDON_STUB("TStandardBrowser_InitializeParts")
    return {};
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_LoadRomCertInfo(TStandardBrowser self) __asm__("TStandardBrowser_LoadRomCertInfo");
static __attribute__((used)) slim_bool TStandardBrowser_LoadRomCertInfo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_LoadRomCertInfo")
    return {};
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TStandardBrowser_SerializeWebDataManagerInfo(TStandardBrowser self) __asm__("TStandardBrowser_SerializeWebDataManagerInfo");
static __attribute__((used)) void TStandardBrowser_SerializeWebDataManagerInfo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SerializeWebDataManagerInfo")
    /* stub */
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TStandardBrowser_FinalizeParts(TStandardBrowser self) __asm__("TStandardBrowser_FinalizeParts");
static __attribute__((used)) void TStandardBrowser_FinalizeParts(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_FinalizeParts")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyError = TBrowserLibNotifyError_;
static void StandardBrowser_BrowserlibNotifyError(TBrowserLib* brlib, TBrowserLibNotifyError* in_notify) __asm__("StandardBrowser_BrowserlibNotifyError");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyError(TBrowserLib* brlib, TBrowserLibNotifyError* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyError")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyContentError = TBrowserLibNotifyContentError_;
static void StandardBrowser_BrowserlibNotifyContentError(TBrowserLib* brlib, TBrowserLibNotifyContentError* in_notify) __asm__("StandardBrowser_BrowserlibNotifyContentError");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyContentError(TBrowserLib* brlib, TBrowserLibNotifyContentError* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyContentError")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestConnection = TBrowserLibRequestConnection_;
static void StandardBrowser_BrowserlibRequestConnection(TBrowserLib* brlib, TBrowserLibRequestConnection* in_request) __asm__("StandardBrowser_BrowserlibRequestConnection");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestConnection(TBrowserLib* brlib, TBrowserLibRequestConnection* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestConnection")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestExScheme = TBrowserLibRequestExScheme_;
static void StandardBrowser_BrowserlibRequestExSchemeRequest(TBrowserLib* brlib, TBrowserLibRequestExScheme* in_request) __asm__("StandardBrowser_BrowserlibRequestExSchemeRequest");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestExSchemeRequest(TBrowserLib* brlib, TBrowserLibRequestExScheme* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestExSchemeRequest")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestAuth = TBrowserLibRequestAuth_;
static void StandardBrowser_BrowserlibRequestAuth(TBrowserLib* brlib, TBrowserLibRequestAuth* in_request) __asm__("StandardBrowser_BrowserlibRequestAuth");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestAuth(TBrowserLib* brlib, TBrowserLibRequestAuth* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestAuth")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestRedirectConfirm = TBrowserLibRequestRedirectConfirm_;
static void StandardBrowser_BrowserlibRequestRedirectConfirm(TBrowserLib* brlib, TBrowserLibRequestRedirectConfirm* in_request) __asm__("StandardBrowser_BrowserlibRequestRedirectConfirm");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestRedirectConfirm(TBrowserLib* brlib, TBrowserLibRequestRedirectConfirm* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestRedirectConfirm")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestCookieConfirm = TBrowserLibRequestCookieConfirm_;
static void StandardBrowser_BrowserlibRequestCookieConfirm(TBrowserLib* brlib, TBrowserLibRequestCookieConfirm* in_request) __asm__("StandardBrowser_BrowserlibRequestCookieConfirm");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestCookieConfirm(TBrowserLib* brlib, TBrowserLibRequestCookieConfirm* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestCookieConfirm")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestHistoryBackForwConfirm = TBrowserLibRequestHistoryBackForwConfirm_;
static void StandardBrowser_BrowserlibRequestHistoryBackForwConfirm(TBrowserLib* brlib, TBrowserLibRequestHistoryBackForwConfirm* in_request) __asm__("StandardBrowser_BrowserlibRequestHistoryBackForwConfirm");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestHistoryBackForwConfirm(TBrowserLib* brlib, TBrowserLibRequestHistoryBackForwConfirm* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestHistoryBackForwConfirm")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestServerCertConfirm = TBrowserLibRequestServerCertConfirm_;
static void StandardBrowser_BrowserlibRequestServerCertConfirm(TBrowserLib* brlib, TBrowserLibRequestServerCertConfirm* in_request) __asm__("StandardBrowser_BrowserlibRequestServerCertConfirm");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestServerCertConfirm(TBrowserLib* brlib, TBrowserLibRequestServerCertConfirm* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestServerCertConfirm")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestClientCertSelect = TBrowserLibRequestClientCertSelect_;
static void StandardBrowser_BrowserlibRequestClientCertSelect(TBrowserLib* brlib, TBrowserLibRequestClientCertSelect* in_request) __asm__("StandardBrowser_BrowserlibRequestClientCertSelect");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestClientCertSelect(TBrowserLib* brlib, TBrowserLibRequestClientCertSelect* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestClientCertSelect")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestStartScript = TBrowserLibRequestStartScript_;
static void StandardBrowser_BrowserlibRequestStartScript(TBrowserLib* brlib, TBrowserLibRequestStartScript* in_request) __asm__("StandardBrowser_BrowserlibRequestStartScript");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestStartScript(TBrowserLib* brlib, TBrowserLibRequestStartScript* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestStartScript")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibHelper = TBrowserLibHelper_;
static void StandardBrowser_BrowserlibHelper(TBrowserLib* brlib, TBrowserLibHelper* in_helper) __asm__("StandardBrowser_BrowserlibHelper");
static __attribute__((used)) void StandardBrowser_BrowserlibHelper(TBrowserLib* brlib, TBrowserLibHelper* in_helper) {
    DDON_STUB("StandardBrowser_BrowserlibHelper")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibHelperData = TBrowserLibHelperData_;
static void StandardBrowser_BrowserlibHelperData(TBrowserLib* brlib, TBrowserLibHelperData* in_helper) __asm__("StandardBrowser_BrowserlibHelperData");
static __attribute__((used)) void StandardBrowser_BrowserlibHelperData(TBrowserLib* brlib, TBrowserLibHelperData* in_helper) {
    DDON_STUB("StandardBrowser_BrowserlibHelperData")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibHelperDone = TBrowserLibHelperDone_;
static void StandardBrowser_BrowserlibHelperDone(TBrowserLib* brlib, TBrowserLibHelperDone* in_helper) __asm__("StandardBrowser_BrowserlibHelperDone");
static __attribute__((used)) void StandardBrowser_BrowserlibHelperDone(TBrowserLib* brlib, TBrowserLibHelperDone* in_helper) {
    DDON_STUB("StandardBrowser_BrowserlibHelperDone")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestJSAlert = TBrowserLibRequestJSAlert_;
static void StandardBrowser_BrowserlibRequestJSAlertStart(TBrowserLib* brlib, TBrowserLibRequestJSAlert* in_request) __asm__("StandardBrowser_BrowserlibRequestJSAlertStart");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestJSAlertStart(TBrowserLib* brlib, TBrowserLibRequestJSAlert* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestJSAlertStart")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestJSConfirm = TBrowserLibRequestJSConfirm_;
static void StandardBrowser_BrowserlibRequestJSConfirmStart(TBrowserLib* brlib, TBrowserLibRequestJSConfirm* in_request) __asm__("StandardBrowser_BrowserlibRequestJSConfirmStart");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestJSConfirmStart(TBrowserLib* brlib, TBrowserLibRequestJSConfirm* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestJSConfirmStart")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestJSPrompt = TBrowserLibRequestJSPrompt_;
static void StandardBrowser_BrowserlibRequestJSPromptStart(TBrowserLib* brlib, TBrowserLibRequestJSPrompt* in_request) __asm__("StandardBrowser_BrowserlibRequestJSPromptStart");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestJSPromptStart(TBrowserLib* brlib, TBrowserLibRequestJSPrompt* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestJSPromptStart")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestOpenWindow = TBrowserLibRequestOpenWindow_;
static void StandardBrowser_BrowserlibRequestOpenWindow(TBrowserLib* brlib, TBrowserLibRequestOpenWindow* in_request) __asm__("StandardBrowser_BrowserlibRequestOpenWindow");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestOpenWindow(TBrowserLib* brlib, TBrowserLibRequestOpenWindow* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestOpenWindow")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestCloseWindow = TBrowserLibRequestCloseWindow_;
static void StandardBrowser_BrowserlibRequestCloseWindow(TBrowserLib* brlib, TBrowserLibRequestCloseWindow* in_request) __asm__("StandardBrowser_BrowserlibRequestCloseWindow");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestCloseWindow(TBrowserLib* brlib, TBrowserLibRequestCloseWindow* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestCloseWindow")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestDeleteWindow = TBrowserLibRequestDeleteWindow_;
static void StandardBrowser_BrowserlibRequestDeleteWindow(TBrowserLib* brlib, TBrowserLibRequestDeleteWindow* in_request) __asm__("StandardBrowser_BrowserlibRequestDeleteWindow");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestDeleteWindow(TBrowserLib* brlib, TBrowserLibRequestDeleteWindow* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestDeleteWindow")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyInputFormatError = TBrowserLibNotifyInputFormatError_;
static void StandardBrowser_BrowserlibNotifyInputFormatError(TBrowserLib* brlib, TBrowserLibNotifyInputFormatError* in_notify) __asm__("StandardBrowser_BrowserlibNotifyInputFormatError");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyInputFormatError(TBrowserLib* brlib, TBrowserLibNotifyInputFormatError* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyInputFormatError")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyXMLSAXError = TBrowserLibNotifyXMLSAXError_;
static void StandardBrowser_BrowserlibNotifyXMLSAXError(TBrowserLib* brlib, TBrowserLibNotifyXMLSAXError* in_notify) __asm__("StandardBrowser_BrowserlibNotifyXMLSAXError");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyXMLSAXError(TBrowserLib* brlib, TBrowserLibNotifyXMLSAXError* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyXMLSAXError")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestRequestPost = TBrowserLibRequestRequestPost_;
static void StandardBrowser_BrowserlibRequestPost(TBrowserLib* brlib, TBrowserLibRequestRequestPost* in_request) __asm__("StandardBrowser_BrowserlibRequestPost");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestPost(TBrowserLib* brlib, TBrowserLibRequestRequestPost* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestPost")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyPaneState = TBrowserLibNotifyPaneState_;
static void StandardBrowser_BrowserlibNotifyPaneState(TBrowserLib* brlib, TBrowserLibNotifyPaneState* in_request) __asm__("StandardBrowser_BrowserlibNotifyPaneState");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyPaneState(TBrowserLib* brlib, TBrowserLibNotifyPaneState* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyPaneState")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyWindowState = TBrowserLibNotifyWindowState_;
static void StandardBrowser_BrowserlibNotifyWindowState(TBrowserLib* brlib, TBrowserLibNotifyWindowState* in_notify) __asm__("StandardBrowser_BrowserlibNotifyWindowState");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyWindowState(TBrowserLib* brlib, TBrowserLibNotifyWindowState* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyWindowState")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyFrameSetState = TBrowserLibNotifyFrameSetState_;
static void StandardBrowser_BrowserlibNotifyFrameSetState(TBrowserLib* brlib, TBrowserLibNotifyFrameSetState* in_request) __asm__("StandardBrowser_BrowserlibNotifyFrameSetState");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyFrameSetState(TBrowserLib* brlib, TBrowserLibNotifyFrameSetState* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyFrameSetState")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibRequestSendHTTPRequest = TBrowserLibRequestSendHTTPRequest_;
static void StandardBrowser_BrowserlibRequestSendHTTPRequest(TBrowserLib* brlib, TBrowserLibRequestSendHTTPRequest* in_request) __asm__("StandardBrowser_BrowserlibRequestSendHTTPRequest");
static __attribute__((used)) void StandardBrowser_BrowserlibRequestSendHTTPRequest(TBrowserLib* brlib, TBrowserLibRequestSendHTTPRequest* in_request) {
    DDON_STUB("StandardBrowser_BrowserlibRequestSendHTTPRequest")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyContentState = TBrowserLibNotifyContentState_;
static void StandardBrowser_BrowserlibNotifyContentState(TBrowserLib* self, TBrowserLibNotifyContentState* in_notify) __asm__("StandardBrowser_BrowserlibNotifyContentState");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyContentState(TBrowserLib* self, TBrowserLibNotifyContentState* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyContentState")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyStreamState = TBrowserLibNotifyStreamState_;
static void StandardBrowser_BrowserlibNotifyStreamState(TBrowserLib* self, TBrowserLibNotifyStreamState* in_notify) __asm__("StandardBrowser_BrowserlibNotifyStreamState");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyStreamState(TBrowserLib* self, TBrowserLibNotifyStreamState* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyStreamState")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyChangeBrowsingMode = TBrowserLibNotifyChangeBrowsingMode_;
static void StandardBrowser_BrowserlibNotifyChangeBrowsingMode(TBrowserLib* self, TBrowserLibNotifyChangeBrowsingMode* in_notify) __asm__("StandardBrowser_BrowserlibNotifyChangeBrowsingMode");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyChangeBrowsingMode(TBrowserLib* self, TBrowserLibNotifyChangeBrowsingMode* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyChangeBrowsingMode")
    /* stub */
}

using slim_opaque = slim_opaque_*;
using TAWSPane = slim_opaque;
using TRect = TRect_;
static void StandardBrowser_GetPaneRect(TAWSPane in_pane, TRect* out_r) __asm__("StandardBrowser_GetPaneRect");
static __attribute__((used)) void StandardBrowser_GetPaneRect(TAWSPane in_pane, TRect* out_r) {
    DDON_STUB("StandardBrowser_GetPaneRect")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyStateChange = TBrowserLibNotifyStateChange_;
static void StandardBrowser_BrowserlibNotifyStateChangeProc(TBrowserLib* brlib, TBrowserLibNotifyStateChange* in_notify) __asm__("StandardBrowser_BrowserlibNotifyStateChangeProc");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyStateChangeProc(TBrowserLib* brlib, TBrowserLibNotifyStateChange* in_notify) {
    DDON_STUB("StandardBrowser_BrowserlibNotifyStateChangeProc")
    /* stub */
}

using TBrowserLib = TBrowserLib_;
using TBrowserLibNotifyUIGuidance = TBrowserLibNotifyUIGuidance_;
static void StandardBrowser_BrowserlibNotifyUiGuidanceProc(TBrowserLib* brlib, TBrowserLibNotifyUIGuidance* in_notify) __asm__("StandardBrowser_BrowserlibNotifyUiGuidanceProc");
static __attribute__((used)) void StandardBrowser_BrowserlibNotifyUiGuidanceProc(TBrowserLib* brlib, TBrowserLibNotifyUIGuidance* in_notify) {
}

using TBrowserLib = TBrowserLib_;
static void StandardBrowser_BrowserlibWakeUpCallBackProc(TBrowserLib* brlib) __asm__("StandardBrowser_BrowserlibWakeUpCallBackProc");
static __attribute__((used)) void StandardBrowser_BrowserlibWakeUpCallBackProc(TBrowserLib* brlib) {
}

using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static slim_bool StandardBrowser_WriteBufferToFile(slim_char* in_filename, slim_byte* in_buf, slim_int in_length) __asm__("StandardBrowser_WriteBufferToFile");
static __attribute__((used)) slim_bool StandardBrowser_WriteBufferToFile(slim_char* in_filename, slim_byte* in_buf, slim_int in_length) {
    // Approximate from the ELF
    slim_int desc = slimFileOpenPeer(in_filename, 14);
    if (desc != -1) {
        slim_int remain = in_length;
        for (slim_int offset = 0;;) {
            slim_int t0 = slimFileWritePeer(desc, static_cast<void*>(&in_buf[offset]), remain);
            if (t0 == 0) {
                slimFileClosePeer(desc);
                return 1;
            } else {
                if (t0 == -1) {
                    break;
                } else {
                    remain = remain - t0;
                    offset = offset + t0;
                }
            }
        }
    }
    slimFileClosePeer(desc);
    return 0;
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
static void TStandardBrowser_LookUpParts(TStandardBrowser self, TWnd in_bar) __asm__("TStandardBrowser_LookUpParts");
static __attribute__((used)) void TStandardBrowser_LookUpParts(TStandardBrowser self, TWnd in_bar) {
    DDON_STUB("TStandardBrowser_LookUpParts")
    /* stub */
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_HandleFramePaint(TWnd in_frame, TGraphics* in_g, TEvent* in_event) __asm__("StandardBrowser_HandleFramePaint");
static __attribute__((used)) slim_bool StandardBrowser_HandleFramePaint(TWnd in_frame, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("StandardBrowser_HandleFramePaint")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool StandardBrowser_HandleFrameAction(TWnd in_frame, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("StandardBrowser_HandleFrameAction");
static __attribute__((used)) slim_bool StandardBrowser_HandleFrameAction(TWnd in_frame, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("StandardBrowser_HandleFrameAction")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool StandardBrowser_HandleFrameKeyPress(TWnd in_frame, slim_int in_keycode, slim_int in_keychar, slim_int in_modifires, TEvent* in_event) __asm__("StandardBrowser_HandleFrameKeyPress");
static __attribute__((used)) slim_bool StandardBrowser_HandleFrameKeyPress(TWnd in_frame, slim_int in_keycode, slim_int in_keychar, slim_int in_modifires, TEvent* in_event) {
    DDON_STUB("StandardBrowser_HandleFrameKeyPress")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool StandardBrowser_HandleFrameActivate(TWnd in_frame, TWnd in_wnd, TEvent* in_event) __asm__("StandardBrowser_HandleFrameActivate");
static __attribute__((used)) slim_bool StandardBrowser_HandleFrameActivate(TWnd in_frame, TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("StandardBrowser_HandleFrameActivate")
    return {};
}

using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_int = int;
static void snj_browser_edit_repository(TStandardBrowser self, slim_int in_item_id, slim_int param) __asm__("snj_browser_edit_repository");
static __attribute__((used)) void snj_browser_edit_repository(TStandardBrowser self, slim_int in_item_id, slim_int param) {
    DDON_STUB("snj_browser_edit_repository")
    /* stub */
}

using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
static slim_int StandardBrowser_MakeBufferAndRead(slim_char* in_filename, slim_byte* * out_content, slim_int* out_content_len) __asm__("StandardBrowser_MakeBufferAndRead");
static __attribute__((used)) slim_int StandardBrowser_MakeBufferAndRead(slim_char* in_filename, slim_byte* * out_content, slim_int* out_content_len) {
    DDON_STUB("StandardBrowser_MakeBufferAndRead")
    return {};
}

using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool StandardBrowser_HandlePaneKeyRelease(TBrowser* in_browser, TBrowserPane* in_pane, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers) __asm__("StandardBrowser_HandlePaneKeyRelease");
static __attribute__((used)) slim_bool StandardBrowser_HandlePaneKeyRelease(TBrowser* in_browser, TBrowserPane* in_pane, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers) {
    return 0;
}

using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool StandardBrowser_HandlePaneKeyPress(TBrowser* in_browser, TBrowserPane* in_pane, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers) __asm__("StandardBrowser_HandlePaneKeyPress");
static __attribute__((used)) slim_bool StandardBrowser_HandlePaneKeyPress(TBrowser* in_browser, TBrowserPane* in_pane, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers) {
    DDON_STUB("StandardBrowser_HandlePaneKeyPress")
    return {};
}

__attribute__((weak)) void snj_browser_standard_abort(void* stdbrw) {
    DDON_STUB("snj_browser_standard_abort")
    /* stub */
}

__attribute__((weak)) TAppBrowser TStandardBrowser_AppBrowser(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_AppBrowser")
    return {};
}

__attribute__((weak)) void TStandardBrowser_ContentAreaRect(TStandardBrowser self, TRect* out_rect) {
    DDON_STUB("TStandardBrowser_ContentAreaRect")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_SetFocusToBrowserPane(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SetFocusToBrowserPane")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_SetFocusToBrowser(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_SetFocusToBrowser")
    /* stub */
}

__attribute__((weak)) TStandardBrowser StandardBrowser_New(TAppBrowser in_app) {
    DDON_STUB("StandardBrowser_New")
    return {};
}

__attribute__((weak)) slim_bool StandardBrowser_Initialize(TAppBrowserClass* in_class, TApplicationManager* in_appmngr, TBrowser* in_browser, TRepository* in_repository, TBrowserLib* in_brwlib) {
    DDON_STUB("StandardBrowser_Initialize")
    return {};
}

__attribute__((weak)) void StandardBrowser_Finalize(TAppBrowserClass* in_class, TApplicationManager* in_appmngr, TBrowser* in_browser, TRepository* in_repository) {
    DDON_STUB("StandardBrowser_Finalize")
    /* stub */
}

__attribute__((weak)) slim_bool TStandardBrowser_Start(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_Start")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_Stop(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_Stop")
    return {};
}

__attribute__((weak)) slim_bool TStandardBrowser_Finalize(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_Finalize")
    return {};
}

__attribute__((weak)) void TStandardBrowser_Tidy(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_Tidy")
    /* stub */
}

__attribute__((weak)) void TStandardBrowser_Delete(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_Delete")
    /* stub */
}

__attribute__((weak)) void StandardBrowser_ExtendJSDialogEnd(TAppBrowser self) {
    DDON_STUB("StandardBrowser_ExtendJSDialogEnd")
    /* stub */
}

__attribute__((weak)) void StandardBrowser_BrowserlibSetCallBacks(TBrowserLibCallBacks* callbacks) {
    DDON_STUB("StandardBrowser_BrowserlibSetCallBacks")
    /* stub */
}

__attribute__((weak)) slim_bool TStandardBrowser_Initialize(TStandardBrowser self, TAppBrowser in_app) {
    DDON_STUB("TStandardBrowser_Initialize")
    return {};
}

__attribute__((weak)) void TStandardBrowser_UpdatePorgressInfo(TStandardBrowser self) {
    DDON_STUB("TStandardBrowser_UpdatePorgressInfo")
    /* stub */
}


#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/nf/browser/browsaux.h"
#include "../../../../../../generated/shared/browser.h"
#include "../../../slim/slim/nf/browser/brwfocus.h"
#include "../../../slim/slim/www/command.h"
#include "../../../slim/slim/inet/content.h"
#include "../../../slim/slim/www/pagesave.h"
#include "../../../slim/slim/www/wwwbase.h"

// Forward declarations
struct TBrowserCommandHandler_;
struct TBrowserCommand_;
struct TBrowserHistory_;
struct TBrowserLibBrCmdHandler_;
struct TBrowserLibDownloadInfo_;
struct TBrowserLibPageThumbnail_;
struct TBrowserLibRequestConnectionPaneList_;
struct TBrowserLibWindow_;
struct TBrowserMain_;
struct TBrowserPane_;
union TBrowserReply_;
struct TBrowserTimerImpl_;
struct TBrowserWindowClass_;
struct TBrowserWindow_;
struct TBrowser_;
struct TContentRequest_;
struct TDOMBind_;
struct TFocusHandler_;
struct THTTPCookies_;
struct TInvokerInfo_;
struct TSAXParseException_;
struct TSavedPageDataFeeder_;
struct TUIEventHandler_;
struct TUIEvent_;
struct iTCertList_;
struct iTClientCertList_;
struct iTContent_;
struct iTFixedString_;
struct iTHTTPChannel_;
struct iTPageThumbnailCache_;
struct iTPageThumbnailMaker_;
struct iTPostData_;
struct iTString_;
struct slim_opaque_;

// Declarations
struct TBrowserLibCallBacks_;
struct TBrowserLibDownloadParamInfo_;
struct TBrowserLibHelperData_;
struct TBrowserLibHelperDone_;
struct TBrowserLibHelper_;
struct TBrowserLibNotifyChangeBrowsingMode_;
struct TBrowserLibNotifyContentError_;
struct TBrowserLibNotifyContentState_;
struct TBrowserLibNotifyError_;
struct TBrowserLibNotifyFrameSetState_;
struct TBrowserLibNotifyInputFormatError_;
struct TBrowserLibNotifyPaneState_;
struct TBrowserLibNotifyStateChange_;
struct TBrowserLibNotifyStreamState_;
struct TBrowserLibNotifyUIGuidance_;
struct TBrowserLibNotifyWindowState_;
struct TBrowserLibNotifyXMLSAXError_;
struct TBrowserLibProperty_;
struct TBrowserLibReplyRequestAuth_;
struct TBrowserLibReplyRequestConnection_;
struct TBrowserLibReplyRequestHistoryBackForw_;
struct TBrowserLibReplyRequestJSPrompt_;
struct TBrowserLibReplyRequestOpenWindow_;
struct TBrowserLibReplyRequestRedirect_;
struct TBrowserLibReply_;
struct TBrowserLibRequestAuth_;
struct TBrowserLibRequestClientCertSelect_;
struct TBrowserLibRequestCloseWindow_;
struct TBrowserLibRequestConnection_;
struct TBrowserLibRequestCookieConfirm_;
struct TBrowserLibRequestDeleteWindow_;
struct TBrowserLibRequestExScheme_;
struct TBrowserLibRequestHistoryBackForwConfirm_;
struct TBrowserLibRequestJSAlert_;
struct TBrowserLibRequestJSConfirm_;
struct TBrowserLibRequestJSPrompt_;
struct TBrowserLibRequestOpenWindow_;
struct TBrowserLibRequestRedirectConfirm_;
struct TBrowserLibRequestRequestPost_;
struct TBrowserLibRequestSendHTTPRequest_;
struct TBrowserLibRequestServerCertConfirm_;
struct TBrowserLibRequestStartScript_;
struct TBrowserLibTimer_;
struct TBrowserLib_;
struct TBrowserLib_VisitList_;

// Type aliases from DWARF
using TBrowserHistory = TBrowserHistory_;
using TBrowserPane = TBrowserPane_;
using TContentRequest = TContentRequest_;
using BrowserHistory_UpdateProc = void(*)(TBrowserHistory*, TBrowserPane*, TContentRequest*);
using slim_opaque = slim_opaque_*;
using BrowserTimer_TimerProc = void(*)(slim_opaque);
using slim_bool = unsigned int;
using TBrowserWindow = TBrowserWindow_;
using TBrowserWindowClass = TBrowserWindowClass_;
using TBrowser = TBrowser_;
using TAWSWindow = slim_opaque;
using TAWSSplitter = slim_opaque;
using TAWSPane = slim_opaque;
using slim_int = int;
using BrowserWindow_InitProc = slim_bool(*)(TBrowserWindow*, TBrowserWindowClass*, TBrowser*, TAWSWindow, TAWSSplitter, TAWSPane, TBrowserWindow*, slim_int);
using BrowserWindow_TidyProc = void(*)(TBrowserWindow*);
using TBrowserCommand = TBrowserCommand_;
using TBrowserCommandHandler = TBrowserCommandHandler_;
using TBrowserLib = TBrowserLib_;
using TBrowserLibBrCmdHandler = TBrowserLibBrCmdHandler_;
using TBrowserLibCallBacks = TBrowserLibCallBacks_;
using TBrowserLibDownloadInfo = TBrowserLibDownloadInfo_;
using TBrowserLibDownloadParamInfo = TBrowserLibDownloadParamInfo_;
using TBrowserLibHelper = TBrowserLibHelper_;
using TBrowserLibHelperData = TBrowserLibHelperData_;
using TBrowserLibHelperDone = TBrowserLibHelperDone_;
using TBrowserLibNotifyChangeBrowsingMode = TBrowserLibNotifyChangeBrowsingMode_;
using TBrowserLibNotifyContentError = TBrowserLibNotifyContentError_;
using TBrowserLibNotifyContentState = TBrowserLibNotifyContentState_;
using TBrowserLibNotifyError = TBrowserLibNotifyError_;
using TBrowserLibNotifyFrameSetState = TBrowserLibNotifyFrameSetState_;
using TBrowserLibNotifyInputFormatError = TBrowserLibNotifyInputFormatError_;
using TBrowserLibNotifyPaneState = TBrowserLibNotifyPaneState_;
using TBrowserLibNotifyStateChange = TBrowserLibNotifyStateChange_;
using TBrowserLibNotifyStreamState = TBrowserLibNotifyStreamState_;
using TBrowserLibNotifyUIGuidance = TBrowserLibNotifyUIGuidance_;
using TBrowserLibNotifyWindowState = TBrowserLibNotifyWindowState_;
using TBrowserLibNotifyXMLSAXError = TBrowserLibNotifyXMLSAXError_;
using TBrowserLibPageThumbnail = TBrowserLibPageThumbnail_;
using TBrowserLibProperty = TBrowserLibProperty_;
using TBrowserLibReply = TBrowserLibReply_;
using TBrowserLibReplyRequestAuth = TBrowserLibReplyRequestAuth_;
using TBrowserLibReplyRequestConnection = TBrowserLibReplyRequestConnection_;
using TBrowserLibReplyRequestHistoryBackForw = TBrowserLibReplyRequestHistoryBackForw_;
using TBrowserLibReplyRequestJSPrompt = TBrowserLibReplyRequestJSPrompt_;
using TBrowserLibReplyRequestOpenWindow = TBrowserLibReplyRequestOpenWindow_;
using TBrowserLibReplyRequestRedirect = TBrowserLibReplyRequestRedirect_;
using TBrowserLibRequestAuth = TBrowserLibRequestAuth_;
using TBrowserLibRequestClientCertSelect = TBrowserLibRequestClientCertSelect_;
using TBrowserLibRequestCloseWindow = TBrowserLibRequestCloseWindow_;
using TBrowserLibRequestConnection = TBrowserLibRequestConnection_;
using TBrowserLibRequestConnectionPaneList = TBrowserLibRequestConnectionPaneList_;
using TBrowserLibRequestCookieConfirm = TBrowserLibRequestCookieConfirm_;
using TBrowserLibRequestDeleteWindow = TBrowserLibRequestDeleteWindow_;
using TBrowserLibRequestExScheme = TBrowserLibRequestExScheme_;
using TBrowserLibRequestHistoryBackForwConfirm = TBrowserLibRequestHistoryBackForwConfirm_;
using TBrowserLibRequestJSAlert = TBrowserLibRequestJSAlert_;
using TBrowserLibRequestJSConfirm = TBrowserLibRequestJSConfirm_;
using TBrowserLibRequestJSPrompt = TBrowserLibRequestJSPrompt_;
using TBrowserLibRequestOpenWindow = TBrowserLibRequestOpenWindow_;
using TBrowserLibRequestRedirectConfirm = TBrowserLibRequestRedirectConfirm_;
using TBrowserLibRequestRequestPost = TBrowserLibRequestRequestPost_;
using TBrowserLibRequestSendHTTPRequest = TBrowserLibRequestSendHTTPRequest_;
using TBrowserLibRequestServerCertConfirm = TBrowserLibRequestServerCertConfirm_;
using TBrowserLibRequestStartScript = TBrowserLibRequestStartScript_;
using TBrowserLibWindow = TBrowserLibWindow_;
using TBrowserMain = TBrowserMain_;
using TBrowserTimerImpl = TBrowserTimerImpl_;
using TBrowserLib_Main_InitializeProc = slim_bool(*)(TBrowserMain*, TBrowser*, TBrowserTimerImpl*, slim_opaque);
using TBrowserLib_NotifyStateChangeProc = void(*)(TBrowserLib*, TBrowserLibNotifyStateChange*);
using TBrowserLib_NotifyUIGuidanceProc = void(*)(TBrowserLib*, TBrowserLibNotifyUIGuidance*);
using TBrowserLib_PageSaveFeedEndProc = void(*)(TBrowserLib*, slim_opaque, slim_int);
using slim_byte = unsigned char;
using TBrowserLib_PageSaveFeedProc = slim_int(*)(TBrowserLib*, slim_opaque, slim_int, slim_byte* *, slim_int*);
using TBrowserLib_VisitList = TBrowserLib_VisitList_;
using TBrowserLib_WakeUpCallBackProc = void(*)(TBrowserLib*);
using TBrowserReply = TBrowserReply_;
using TCertList = iTCertList_* *;
using iTClientCertList = iTClientCertList_;
using TClientCertList = iTClientCertList* *;
using TContent = iTContent_* *;
using TDOMBind = TDOMBind_;
using TFixedString = iTFixedString_* *;
using TFocusHandler = TFocusHandler_;
using iTHTTPChannel = iTHTTPChannel_;
using THTTPChannel_HeaderReceivedCallback = slim_int(*)(iTHTTPChannel*, slim_int, slim_opaque);
using THTTPCookies = THTTPCookies_;
using TInvokerInfo = TInvokerInfo_;
using TPageThumbnailCache = iTPageThumbnailCache_* *;
using TPageThumbnailMaker = iTPageThumbnailMaker_* *;
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using TSAXParseException = TSAXParseException_;
using TSavedPageDataFeeder = TSavedPageDataFeeder_;
using TString = iTString_* *;
using TUIEventHandler = TUIEventHandler_;
using TURLString = TFixedString;
using UIEventHandler_FilterProc = slim_bool(*)(TUIEventHandler_*, TUIEvent_*);
using UIEventHandler_HandleProc = slim_bool(*)(TUIEventHandler_*, TUIEvent_*);
using slim_char = slim_byte;

struct TBrowserLibCallBacks_
{
public:
    void(*fNotifyErrorProc)(TBrowserLib*, TBrowserLibNotifyError*);  // offset: 0x0
    void(*fNotifyContentErrorProc)(TBrowserLib*, TBrowserLibNotifyContentError*);  // offset: 0x8
    void(*fRequestConnectionProc)(TBrowserLib*, TBrowserLibRequestConnection*);  // offset: 0x10
    void(*fRequestExSchemeRequestProc)(TBrowserLib*, TBrowserLibRequestExScheme*);  // offset: 0x18
    void(*fRequestAuthProc)(TBrowserLib*, TBrowserLibRequestAuth*);  // offset: 0x20
    void(*fRequestRedirectConfirmProc)(TBrowserLib*, TBrowserLibRequestRedirectConfirm*);  // offset: 0x28
    void(*fRequestCookieConfirmProc)(TBrowserLib*, TBrowserLibRequestCookieConfirm*);  // offset: 0x30
    void(*fRequestHistoryBackForwConfirmProc)(TBrowserLib*, TBrowserLibRequestHistoryBackForwConfirm*);  // offset: 0x38
    void(*fRequestServerCertConfirmProc)(TBrowserLib*, TBrowserLibRequestServerCertConfirm*);  // offset: 0x40
    void(*fRequestClientCertSelectProc)(TBrowserLib*, TBrowserLibRequestClientCertSelect*);  // offset: 0x48
    void(*fRequestStartScriptProc)(TBrowserLib*, TBrowserLibRequestStartScript*);  // offset: 0x50
    void(*fHelperProc)(TBrowserLib*, TBrowserLibHelper*);  // offset: 0x58
    void(*fHelperDataProc)(TBrowserLib*, TBrowserLibHelperData*);  // offset: 0x60
    void(*fHelperDoneProc)(TBrowserLib*, TBrowserLibHelperDone*);  // offset: 0x68
    void(*fRequestJSAlertProc)(TBrowserLib*, TBrowserLibRequestJSAlert*);  // offset: 0x70
    void(*fRequestJSConfirmProc)(TBrowserLib*, TBrowserLibRequestJSConfirm*);  // offset: 0x78
    void(*fRequestJSPromptProc)(TBrowserLib*, TBrowserLibRequestJSPrompt*);  // offset: 0x80
    void(*fRequestOpenWindowProc)(TBrowserLib*, TBrowserLibRequestOpenWindow*);  // offset: 0x88
    void(*fRequestCloseWindowProc)(TBrowserLib*, TBrowserLibRequestCloseWindow*);  // offset: 0x90
    void(*fRequestDeleteWindowProc)(TBrowserLib*, TBrowserLibRequestDeleteWindow*);  // offset: 0x98
    void(*fNotifyInputFormatErrorProc)(TBrowserLib*, TBrowserLibNotifyInputFormatError*);  // offset: 0xa0
    void(*fNotifyXMLSAXErrorProc)(TBrowserLib*, TBrowserLibNotifyXMLSAXError*);  // offset: 0xa8
    void(*fRequestPostProc)(TBrowserLib*, TBrowserLibRequestRequestPost*);  // offset: 0xb0
    void(*fNotifyPaneStateProc)(TBrowserLib*, TBrowserLibNotifyPaneState*);  // offset: 0xb8
    void(*fNotifyWindowStateProc)(TBrowserLib*, TBrowserLibNotifyWindowState*);  // offset: 0xc0
    void(*fNotifyFrameSetStateProc)(TBrowserLib*, TBrowserLibNotifyFrameSetState*);  // offset: 0xc8
    void(*fRequestSendHTTPRequestProc)(TBrowserLib*, TBrowserLibRequestSendHTTPRequest*);  // offset: 0xd0
    void(*fNotifyContentStateProc)(TBrowserLib*, TBrowserLibNotifyContentState*);  // offset: 0xd8
    void(*fNotifyStreamStateProc)(TBrowserLib*, TBrowserLibNotifyStreamState*);  // offset: 0xe0
    void(*fNotifyChangeBrowsingModeProc)(TBrowserLib*, TBrowserLibNotifyChangeBrowsingMode*);  // offset: 0xe8
};

struct TBrowserLibDownloadParamInfo_
{
public:
    slim_int fType;  // offset: 0x0
    slim_char* fHTTPHeader;  // offset: 0x8
    slim_char* fURL;  // offset: 0x10
    slim_bool fIsChunk;  // offset: 0x18
    slim_int fStatusCode;  // offset: 0x1c
    slim_int fMethod;  // offset: 0x20
};

struct TBrowserLibHelperData_
{
public:
    slim_int fId;  // offset: 0x0
    slim_int fLen;  // offset: 0x4
    slim_byte* fData;  // offset: 0x8
    slim_int fReceivedLength;  // offset: 0x10
};

struct TBrowserLibHelperDone_
{
public:
    slim_int fId;  // offset: 0x0
    slim_bool fCompleted;  // offset: 0x4
    slim_int fCode;  // offset: 0x8
};

struct TBrowserLibHelper_
{
public:
    TBrowserLibDownloadParamInfo fDownloadInfo;  // offset: 0x0
};

struct TBrowserLibNotifyChangeBrowsingMode_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
};

struct TBrowserLibNotifyContentError_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fCode;  // offset: 0x10
    slim_int fStatus;  // offset: 0x14
    slim_int fBy;  // offset: 0x18
    slim_char* fURL;  // offset: 0x20
    slim_int fMethod;  // offset: 0x28
    slim_bool fInclusion;  // offset: 0x2c
};

struct TBrowserLibNotifyContentState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_char* fURL;  // offset: 0x10
    slim_int fState;  // offset: 0x18
};

struct TBrowserLibNotifyError_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fType;  // offset: 0x10
    slim_int fCode;  // offset: 0x14
    slim_char* fURL;  // offset: 0x18
};

struct TBrowserLibNotifyFrameSetState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fState;  // offset: 0x10
};

struct TBrowserLibNotifyInputFormatError_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_char* fFormat;  // offset: 0x10
    slim_char* fValue;  // offset: 0x18
};

struct TBrowserLibNotifyPaneState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fState;  // offset: 0x10
};

struct TBrowserLibNotifyStateChange_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_int fType;  // offset: 0x8
    slim_bool fValue;  // offset: 0xc
};

struct TBrowserLibNotifyStreamState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_char* fURL;  // offset: 0x8
    slim_int fState;  // offset: 0x10
};

struct TBrowserLibNotifyUIGuidance_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_int fValue;  // offset: 0x8
};

struct TBrowserLibNotifyWindowState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_int fState;  // offset: 0x8
};

struct TBrowserLibNotifyXMLSAXError_
{
public:
    TSAXParseException* fException;  // offset: 0x0
};

struct TBrowserLibReplyRequestAuth_
{
public:
    TString fPass;  // offset: 0x0
    TString fUser;  // offset: 0x8
};

struct TBrowserLibReplyRequestConnection_
{
public:
    TContent* fContent;  // offset: 0x0
    TBrowserWindow* fWindow;  // offset: 0x8
    slim_int fPreferedContentType;  // offset: 0x10
};

struct TBrowserLibReplyRequestHistoryBackForw_
{
public:
    TBrowserLibRequestConnectionPaneList* fPaneList;  // offset: 0x0
    slim_int fPaneListLength;  // offset: 0x8
};

struct TBrowserLibReplyRequestJSPrompt_
{
public:
    TString fValue;  // offset: 0x0
};

struct TBrowserLibReplyRequestOpenWindow_
{
public:
    TFixedString fTargetname;  // offset: 0x0
    TFixedString fFeature;  // offset: 0x8
};

struct TBrowserLibReplyRequestRedirect_
{
public:
    TURLString fNewURL;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
};

struct TBrowserLibReply_
{
public:
    union
    {
    public:
        TBrowserLibReplyRequestAuth RequestAuth;  // offset: 0x0
        TBrowserLibReplyRequestJSPrompt RequestJSPrompt;  // offset: 0x0
        TBrowserLibReplyRequestConnection RequestConnection;  // offset: 0x0
        TBrowserLibReplyRequestRedirect RequestRedirect;  // offset: 0x0
        TBrowserLibReplyRequestHistoryBackForw RequestHistoryBackForw;  // offset: 0x0
        TBrowserLibReplyRequestOpenWindow RequestOpenWindow;  // offset: 0x0
    } u;  // offset: 0x0
};

struct TBrowserLibRequestAuth_
{
public:
    slim_char* fRealm;  // offset: 0x0
    slim_char* fURL;  // offset: 0x8
    slim_char* fUser;  // offset: 0x10
    slim_char* fPass;  // offset: 0x18
    slim_int fTarget;  // offset: 0x20
    slim_int fType;  // offset: 0x24
    slim_char* fChallenge;  // offset: 0x28
};

struct TBrowserLibRequestClientCertSelect_
{
public:
    TClientCertList fCertList;  // offset: 0x0
};

struct TBrowserLibRequestCloseWindow_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fSrcpane;  // offset: 0x8
    slim_int fBy;  // offset: 0x10
    TInvokerInfo fInvokerinfo;  // offset: 0x18
};

struct TBrowserLibRequestConnection_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fBy;  // offset: 0x10
    slim_char* fURL;  // offset: 0x18
    slim_bool fConnect;  // offset: 0x20
    slim_int fMethod;  // offset: 0x24
    slim_int fEventType;  // offset: 0x28
    slim_int fPaneListLength;  // offset: 0x2c
    TBrowserLibRequestConnectionPaneList* fPaneList;  // offset: 0x30
};

struct TBrowserLibRequestCookieConfirm_
{
public:
    THTTPCookies* fCookies;  // offset: 0x0
    slim_char* fURL;  // offset: 0x8
    slim_char* fCookieString;  // offset: 0x10
};

struct TBrowserLibRequestDeleteWindow_
{
public:
    TAWSWindow fAwswindow;  // offset: 0x0
    TBrowserWindow* fWindow;  // offset: 0x8
};

struct TBrowserLibRequestExScheme_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_char* fURL;  // offset: 0x10
    slim_int fSubtype;  // offset: 0x18
};

struct TBrowserLibRequestHistoryBackForwConfirm_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_char* fURL;  // offset: 0x8
};

struct TBrowserLibRequestJSAlert_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TDOMBind* fBind;  // offset: 0x10
    slim_char* fMessage;  // offset: 0x18
    TInvokerInfo fInvokerinfo;  // offset: 0x20
};

struct TBrowserLibRequestJSConfirm_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TDOMBind* fBind;  // offset: 0x10
    slim_char* fMessage;  // offset: 0x18
    TInvokerInfo fInvokerinfo;  // offset: 0x20
};

struct TBrowserLibRequestJSPrompt_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TDOMBind* fBind;  // offset: 0x10
    slim_char* fMessage;  // offset: 0x18
    slim_char* fValue;  // offset: 0x20
    TInvokerInfo fInvokerinfo;  // offset: 0x28
};

struct TBrowserLibRequestOpenWindow_
{
public:
    TBrowserPane* fSrcpane;  // offset: 0x0
    slim_char* fTargetname;  // offset: 0x8
    slim_char* fFeature;  // offset: 0x10
    slim_int fBy;  // offset: 0x18
    slim_bool fWithrequest;  // offset: 0x1c
    TContentRequest fContentrequest;  // offset: 0x20
    TInvokerInfo fInvokerinfo;  // offset: 0xd0
    TDOMBind* fBind;  // offset: 0xf0
    slim_bool fIsUnwantedPopup;  // offset: 0xf8
};

struct TBrowserLibRequestRedirectConfirm_
{
public:
    slim_char* fURL;  // offset: 0x0
    slim_char* fNewURL;  // offset: 0x8
    slim_int fStatus;  // offset: 0x10
    slim_bool fInclusion;  // offset: 0x14
    slim_int fMethod;  // offset: 0x18
};

struct TBrowserLibRequestRequestPost_
{
public:
    slim_char* fURL;  // offset: 0x0
    TPostData fPostdata;  // offset: 0x8
};

struct TBrowserLibRequestSendHTTPRequest_
{
public:
    slim_char* fURL;  // offset: 0x0
    slim_int fMethod;  // offset: 0x8
    slim_bool fRePost;  // offset: 0xc
    TPostData fPostData;  // offset: 0x10
};

struct TBrowserLibRequestServerCertConfirm_
{
public:
    slim_int fVerifyResult;  // offset: 0x0
    TCertList fCertList;  // offset: 0x8
};

struct TBrowserLibRequestStartScript_
{
public:
    TBrowserPane* fPane;  // offset: 0x0
};

struct TBrowserLibTimer_
{
public:
    BrowserTimer_TimerProc fProc;  // offset: 0x0
    slim_opaque fArg;  // offset: 0x8
    slim_int fTimeout;  // offset: 0x10
    slim_int fLast;  // offset: 0x14
};

struct TBrowserLib_VisitList_
{
public:
    TString fVisitListName;  // offset: 0x0
    slim_int fVisitListChecksum;  // offset: 0x8
    slim_bool fAutoSave;  // offset: 0xc
};

struct TBrowserLibProperty_
{
public:
    TString fUserAgent;  // offset: 0x0
    TString fFileSchemePrefix;  // offset: 0x8
    TBrowserLib_VisitList fVisitList;  // offset: 0x10
    TString fAuthFileName;  // offset: 0x20
    TString fCookieFileName;  // offset: 0x28
    slim_int fMovePageHScroll;  // offset: 0x30
    slim_int fMoveHScroll;  // offset: 0x34
    slim_int fMovePageWScroll;  // offset: 0x38
    slim_int fMoveWScroll;  // offset: 0x3c
    slim_bool fHelperDownloadConsume;  // offset: 0x40
};

struct TBrowserLib_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    TBrowserMain fBrowserMain;  // offset: 0x8
    TBrowserCommandHandler fBrowserCommandHandler;  // offset: 0x58
    TBrowserTimerImpl fTimerImpl;  // offset: 0x70
    TBrowserLibTimer_ fTimers[34];  // offset: 0x88
    TBrowserLibCallBacks* fCallBacks;  // offset: 0x3b8
    TBrowserLibBrCmdHandler* fBrCmdHandlers;  // offset: 0x3c0
    THTTPChannel_HeaderReceivedCallback fHTTPHeaderReceivedCallback;  // offset: 0x3c8
    slim_opaque fHTTPHeaderReceivedCallbackAux;  // offset: 0x3d0
    TBrowserLibProperty fProperty;  // offset: 0x3d8
    slim_int fState;  // offset: 0x420
    slim_int fSuspend;  // offset: 0x424
    TBrowserCommand* fCmd;  // offset: 0x428
    TBrowserReply fCmdReply;  // offset: 0x430
    TContentRequest* fContentRequest;  // offset: 0x450
    TURLString fRequestedURL;  // offset: 0x458
    slim_int fReplyCheck;  // offset: 0x460
    slim_int fReplyStatus;  // offset: 0x464
    TBrowserLibReply fReply;  // offset: 0x468
    TBrowserLibWindow* fLibWindow;  // offset: 0x480
    TBrowserLibDownloadInfo* fDownloadInfo;  // offset: 0x488
    slim_opaque fCarrier;  // offset: 0x490
    TFocusHandler fDefaultFocusHandler;  // offset: 0x498
    TFocusHandler* fFocusHandler;  // offset: 0x4d8
    TBrowserLib_NotifyUIGuidanceProc fNotifyUIGuidanceProc;  // offset: 0x4e0
    TBrowserLib_WakeUpCallBackProc fWakeUpCallBackProc;  // offset: 0x4e8
    TBrowserLib_Main_InitializeProc fMainInitializeProc;  // offset: 0x4f0
    TBrowserLib_NotifyStateChangeProc fStateChangeProc;  // offset: 0x4f8
    slim_opaque fEnhancingFunc;  // offset: 0x500
    slim_int fMaxRefresh;  // offset: 0x508
    slim_int fCacheType;  // offset: 0x50c
    TUIEventHandler* fUIEventHandler;  // offset: 0x510
    UIEventHandler_FilterProc fAppEventFilterProc[10];  // offset: 0x518
    UIEventHandler_HandleProc fAppEventHandleProc[10];  // offset: 0x568
    TBrowserLibPageThumbnail* fPageThumbnail;  // offset: 0x5b8
    BrowserWindow_InitProc fWindowDefaultInitProc;  // offset: 0x5c0
    BrowserWindow_TidyProc fWindowDefaultTidyProc;  // offset: 0x5c8
    BrowserWindow_InitProc fViewerWindowDefaultInitProc;  // offset: 0x5d0
    BrowserWindow_TidyProc fViewerWindowDefaultTidyProc;  // offset: 0x5d8
    TSavedPageDataFeeder fSavedPageDataFeeder;  // offset: 0x5e0
    TBrowserLib_PageSaveFeedProc fFeedProc;  // offset: 0x5f8
    TBrowserLib_PageSaveFeedEndProc fFeedEndProc;  // offset: 0x600
    BrowserHistory_UpdateProc fDefaultHistoryUpdateProc;  // offset: 0x608
    slim_bool fVstPageThumbnailEnable;  // offset: 0x610
    slim_opaque fVstPageThumbnailTaskID;  // offset: 0x618
    TPageThumbnailCache fVstPageThumbnailCache;  // offset: 0x620
    TPageThumbnailMaker fVstPageThumbnailMaker;  // offset: 0x628
    slim_opaque fUserData;  // offset: 0x630
};

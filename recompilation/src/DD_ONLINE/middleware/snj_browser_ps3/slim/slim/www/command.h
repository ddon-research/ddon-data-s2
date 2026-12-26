#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../inet/content.h"
#include "wwwbase.h"
#include "../xml/xmlread.h"

// Forward declarations
struct TBRCmdMatchParam_;
struct TBrowserPane_;
struct TBrowserWindowProgressInfo_;
struct TBrowserWindow_;
struct TBrowser_;
struct TContentRequest_;
struct TDOMBind_;
struct TDataArena_;
struct THTTPCookies_;
struct TInvokerInfo_;
struct TJSClass_;
struct TNSPlugin_;
struct TSAXParseException_;
struct iTCertList_;
struct iTClientCertList_;
struct iTFixedString_;
struct iTHTTPChannel_;
struct iTJSObject_;
struct iTJSThread_;
struct iTPostData_;
struct iTSSL_;
struct iTString_;
struct slim_handle_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TBRFetchedCommandHolder_;
struct TBRFetchedCommandList_;
struct TBrowserCommandHandler_;
struct TBrowserCommandQueue_;
struct TBrowserCommand_;
struct TBrowserCommand_AuthDialog_;
struct TBrowserCommand_BrowsingMode_;
struct TBrowserCommand_ClientCertSelectDialog_;
struct TBrowserCommand_CloseWindow_;
struct TBrowserCommand_ConnectDialog_;
struct TBrowserCommand_ContentError_;
struct TBrowserCommand_ContentState_;
struct TBrowserCommand_CookieDialog_;
struct TBrowserCommand_DeleteWindow_;
struct TBrowserCommand_Error_;
struct TBrowserCommand_FrameSetState_;
struct TBrowserCommand_HelperDone_;
struct TBrowserCommand_HelperProgressInfo_;
struct TBrowserCommand_HelperTypeAvail_;
struct TBrowserCommand_HistoryBackForw_;
struct TBrowserCommand_InputFormatError_;
struct TBrowserCommand_JSAlertDialog_;
struct TBrowserCommand_JSConfirmDialog_;
struct TBrowserCommand_JSHttpRequest_;
struct TBrowserCommand_JSPromptDialog_;
struct TBrowserCommand_JSTimeoutDialog_;
struct TBrowserCommand_OEM_;
struct TBrowserCommand_OpenWindow_;
struct TBrowserCommand_PaneState_;
struct TBrowserCommand_PostDialog_;
struct TBrowserCommand_RedirectDialog_;
struct TBrowserCommand_RequestInclusion_;
struct TBrowserCommand_RequestRenovate_;
struct TBrowserCommand_ServerCertConfirmDialog_;
struct TBrowserCommand_SetLocation_;
struct TBrowserCommand_StartPlugin_;
struct TBrowserCommand_StartScript_;
struct TBrowserCommand_StreamState_;
struct TBrowserCommand_User_;
struct TBrowserCommand_ViewerWindowRequestInclusion_;
struct TBrowserCommand_ViewerWindowSetLocation_;
struct TBrowserCommand_WindowProgressInfo_;
struct TBrowserCommand_WindowState_;
struct TBrowserCommand_XMLSAXError_;
union TBrowserReply_;
struct TBrowserReply_AuthDialog_;
struct TBrowserReply_ClientCertSelectDialog_;
struct TBrowserReply_CloseWindow_;
struct TBrowserReply_ConnectDialog_;
struct TBrowserReply_CookieDialog_;
struct TBrowserReply_HistoryBackForw_;
struct TBrowserReply_JSConfirmDialog_;
struct TBrowserReply_JSHttpRequest_;
struct TBrowserReply_JSPromptDialog_;
struct TBrowserReply_JSTimeoutDialog_;
struct TBrowserReply_OpenWindow_;
struct TBrowserReply_PostDialog_;
struct TBrowserReply_RedirectDialog_;
struct TBrowserReply_RequestInclusion_;
struct TBrowserReply_ServerCertConfirmDialog_;
struct TBrowserReply_SetLocation_;
struct TBrowserReply_StartPlugin_;
struct TBrowserReply_StartScript_;
struct TRenovateInfo_;

// Type aliases from DWARF
using slim_int = int;
using TBrowserCommandHandler = TBrowserCommandHandler_;
using TBrowserCommand = TBrowserCommand_;
using TBrowserReply = TBrowserReply_;
using BrowserCommandHandler_HandleCommandProc = slim_int(*)(TBrowserCommandHandler*, TBrowserCommand*, TBrowserReply*);
using BrowserCommand_AbortProc = void(*)(TBrowserCommand*);
using slim_bool = unsigned int;
using TBRCmdMatchParam = TBRCmdMatchParam_;
using BrowserCommand_OEM_IsMatchedProc = slim_bool(*)(TBrowserCommand*, TBRCmdMatchParam*);
using TBrowser = TBrowser_;
using BrowserCommand_OEM_ReplyProc = slim_bool(*)(TBrowser*, TBrowserCommand*, TBrowserReply*);
using BrowserCommand_OEM_TidyProc = void(*)(TBrowserCommand*);
using BrowserCommand_User_IsMatchedProc = slim_bool(*)(TBrowserCommand*, TBRCmdMatchParam*);
using BrowserCommand_User_ReplyProc = slim_bool(*)(TBrowser*, TBrowserCommand*, TBrowserReply*);
using BrowserCommand_User_TidyProc = void(*)(TBrowserCommand*);
using TBRFetchedCommandHolder = TBRFetchedCommandHolder_;
using TBRFetchedCommandList = TBRFetchedCommandList_;
using TBrowserCommand_AuthDialog = TBrowserCommand_AuthDialog_;
using TBrowserCommand_BrowsingMode = TBrowserCommand_BrowsingMode_;
using TBrowserCommand_ClientCertSelectDialog = TBrowserCommand_ClientCertSelectDialog_;
using TBrowserCommand_CloseWindow = TBrowserCommand_CloseWindow_;
using TBrowserCommand_ConnectDialog = TBrowserCommand_ConnectDialog_;
using TBrowserCommand_ContentError = TBrowserCommand_ContentError_;
using TBrowserCommand_ContentState = TBrowserCommand_ContentState_;
using TBrowserCommand_CookieDialog = TBrowserCommand_CookieDialog_;
using TBrowserCommand_DeleteWindow = TBrowserCommand_DeleteWindow_;
using TBrowserCommand_Error = TBrowserCommand_Error_;
using TBrowserCommand_FrameSetState = TBrowserCommand_FrameSetState_;
using TBrowserCommand_HelperDone = TBrowserCommand_HelperDone_;
using TBrowserCommand_HelperProgressInfo = TBrowserCommand_HelperProgressInfo_;
using TBrowserCommand_HelperTypeAvail = TBrowserCommand_HelperTypeAvail_;
using TBrowserCommand_HistoryBackForw = TBrowserCommand_HistoryBackForw_;
using TBrowserCommand_InputFormatError = TBrowserCommand_InputFormatError_;
using TBrowserCommand_JSAlertDialog = TBrowserCommand_JSAlertDialog_;
using TBrowserCommand_JSConfirmDialog = TBrowserCommand_JSConfirmDialog_;
using TBrowserCommand_JSHttpRequest = TBrowserCommand_JSHttpRequest_;
using TBrowserCommand_JSPromptDialog = TBrowserCommand_JSPromptDialog_;
using TBrowserCommand_JSTimeoutDialog = TBrowserCommand_JSTimeoutDialog_;
using TBrowserCommand_OEM = TBrowserCommand_OEM_;
using TBrowserCommand_OpenWindow = TBrowserCommand_OpenWindow_;
using TBrowserCommand_PaneState = TBrowserCommand_PaneState_;
using TBrowserCommand_PostDialog = TBrowserCommand_PostDialog_;
using TBrowserCommand_RedirectDialog = TBrowserCommand_RedirectDialog_;
using TBrowserCommand_RequestInclusion = TBrowserCommand_RequestInclusion_;
using TBrowserCommand_RequestRenovate = TBrowserCommand_RequestRenovate_;
using TBrowserCommand_ServerCertConfirmDialog = TBrowserCommand_ServerCertConfirmDialog_;
using TBrowserCommand_SetLocation = TBrowserCommand_SetLocation_;
using TBrowserCommand_StartPlugin = TBrowserCommand_StartPlugin_;
using TBrowserCommand_StartScript = TBrowserCommand_StartScript_;
using TBrowserCommand_StreamState = TBrowserCommand_StreamState_;
using TBrowserCommand_User = TBrowserCommand_User_;
using TBrowserCommand_ViewerWindowRequestInclusion = TBrowserCommand_ViewerWindowRequestInclusion_;
using TBrowserCommand_ViewerWindowSetLocation = TBrowserCommand_ViewerWindowSetLocation_;
using TBrowserCommand_WindowProgressInfo = TBrowserCommand_WindowProgressInfo_;
using TBrowserCommand_WindowState = TBrowserCommand_WindowState_;
using TBrowserCommand_XMLSAXError = TBrowserCommand_XMLSAXError_;
using TBrowserPane = TBrowserPane_;
using TBrowserReply_AuthDialog = TBrowserReply_AuthDialog_;
using TBrowserReply_ClientCertSelectDialog = TBrowserReply_ClientCertSelectDialog_;
using TBrowserReply_CloseWindow = TBrowserReply_CloseWindow_;
using TBrowserReply_ConnectDialog = TBrowserReply_ConnectDialog_;
using TBrowserReply_CookieDialog = TBrowserReply_CookieDialog_;
using TBrowserReply_HistoryBackForw = TBrowserReply_HistoryBackForw_;
using TBrowserReply_JSConfirmDialog = TBrowserReply_JSConfirmDialog_;
using TBrowserReply_JSHttpRequest = TBrowserReply_JSHttpRequest_;
using TBrowserReply_JSPromptDialog = TBrowserReply_JSPromptDialog_;
using TBrowserReply_JSTimeoutDialog = TBrowserReply_JSTimeoutDialog_;
using TBrowserReply_OpenWindow = TBrowserReply_OpenWindow_;
using TBrowserReply_PostDialog = TBrowserReply_PostDialog_;
using TBrowserReply_RedirectDialog = TBrowserReply_RedirectDialog_;
using TBrowserReply_RequestInclusion = TBrowserReply_RequestInclusion_;
using TBrowserReply_ServerCertConfirmDialog = TBrowserReply_ServerCertConfirmDialog_;
using TBrowserReply_SetLocation = TBrowserReply_SetLocation_;
using TBrowserReply_StartPlugin = TBrowserReply_StartPlugin_;
using TBrowserReply_StartScript = TBrowserReply_StartScript_;
using TBrowserWindow = TBrowserWindow_;
using TBrowserWindowProgressInfo = TBrowserWindowProgressInfo_;
using TCertList = iTCertList_* *;
using iTClientCertList = iTClientCertList_;
using TClientCertList = iTClientCertList* *;
using TContentRequest = TContentRequest_;
using TDOMBind = TDOMBind_;
using TDataArena = TDataArena_;
using TFixedString = iTFixedString_* *;
using iTHTTPChannel = iTHTTPChannel_;
using THTTPChannel = iTHTTPChannel* *;
using THTTPCookies = THTTPCookies_;
using TInvokerInfo = TInvokerInfo_;
using TJSClass = TJSClass_;
using TJSObject = iTJSObject_* *;
using TJSThread = iTJSThread_* *;
using TNSPlugin = TNSPlugin_;
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using TRenovateInfo = TRenovateInfo_;
using TSAXParseException = TSAXParseException_;
using TSSL = iTSSL_* *;
using TString = iTString_* *;
using TURLString = TFixedString;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_handle = slim_handle_*;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;
using slim_short = short;

struct TBrowserCommandHandler_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    BrowserCommandHandler_HandleCommandProc fHandleCommand;  // offset: 0x8
    slim_opaque fUserData;  // offset: 0x10
};

struct TBrowserCommand_AuthDialog_
{
public:
    THTTPChannel fHTTPChannel;  // offset: 0x0
    slim_int fTarget;  // offset: 0x8
    slim_int fType;  // offset: 0xc
    TString fChallenge;  // offset: 0x10
    TString fRealm;  // offset: 0x18
    TString fUserName;  // offset: 0x20
    TString fPassword;  // offset: 0x28
    TURLString fURL;  // offset: 0x30
    TFixedString fProxyHost;  // offset: 0x38
    slim_int fProxyPort;  // offset: 0x40
    slim_bool fKeepUserName;  // offset: 0x44
    slim_bool fKeepPassword;  // offset: 0x48
};

struct TBrowserCommand_BrowsingMode_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_int fBrowsingMode;  // offset: 0x8
};

struct TBrowserCommand_ClientCertSelectDialog_
{
public:
    TSSL fSSL;  // offset: 0x0
    TClientCertList fList;  // offset: 0x8
};

struct TBrowserCommand_CloseWindow_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fSrcPane;  // offset: 0x8
    slim_int fBy;  // offset: 0x10
    TInvokerInfo fInvokerInfo;  // offset: 0x18
};

struct TBrowserCommand_ConnectDialog_
{
public:
    THTTPChannel fHTTPChannel;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
    slim_int fMethod;  // offset: 0x10
    TPostData fPostData;  // offset: 0x18
};

struct TBrowserCommand_ContentError_
{
public:
    slim_int fErrorCode;  // offset: 0x0
    slim_int fStatusCode;  // offset: 0x4
    TBrowserWindow* fWindow;  // offset: 0x8
    TBrowserPane* fPane;  // offset: 0x10
    TURLString fURL;  // offset: 0x18
    slim_int fBy;  // offset: 0x20
    slim_bool fInclusion;  // offset: 0x24
    slim_bool fNeedHistoryRecover;  // offset: 0x28
};

struct TBrowserCommand_ContentState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TURLString fURL;  // offset: 0x10
    slim_int fState;  // offset: 0x18
};

struct TBrowserCommand_CookieDialog_
{
public:
    THTTPCookies* fCookies;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
    TString fCookieString;  // offset: 0x10
};

struct TBrowserCommand_DeleteWindow_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
};

struct TBrowserCommand_Error_
{
public:
    slim_int fErrorType;  // offset: 0x0
    slim_int fErrorCode;  // offset: 0x4
    TBrowserWindow* fWindow;  // offset: 0x8
    TBrowserPane* fPane;  // offset: 0x10
    TURLString fURL;  // offset: 0x18
    slim_int fErrorParam;  // offset: 0x20
};

struct TBrowserCommand_FrameSetState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fState;  // offset: 0x10
    TInvokerInfo fInvokerInfo;  // offset: 0x18
};

struct TBrowserCommand_HelperDone_
{
public:
    slim_pix fStreamPix;  // offset: 0x0
};

struct TBrowserCommand_HelperProgressInfo_
{
public:
    slim_pix fStreamPix;  // offset: 0x0
    slim_int fCurrentLength;  // offset: 0x8
    slim_int fContentLength;  // offset: 0xc
};

struct TBrowserCommand_HelperTypeAvail_
{
public:
    slim_pix fStreamPix;  // offset: 0x0
};

struct TBrowserCommand_HistoryBackForw_
{
public:
    TBrowserWindow* fBrowserWindow;  // offset: 0x0
    slim_int fStep;  // offset: 0x8
    slim_int fBy;  // offset: 0xc
    slim_int fCacheMode;  // offset: 0x10
    TInvokerInfo fInvokerInfo;  // offset: 0x18
    slim_int fRequests;  // offset: 0x38
    TBrowser* fBrowser;  // offset: 0x40
    slim_handle fReqInfoList;  // offset: 0x48
    slim_pix fCachePix;  // offset: 0x50
    TURLString fBeforeURL;  // offset: 0x58
    TURLString fAfterURL;  // offset: 0x60
};

struct TBrowserCommand_InputFormatError_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TString fFormat;  // offset: 0x10
    TString fValue;  // offset: 0x18
};

struct TBrowserCommand_JSAlertDialog_
{
public:
    TDOMBind* fBind;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TString fMessage;  // offset: 0x10
    TInvokerInfo fInvokerInfo;  // offset: 0x18
};

struct TBrowserCommand_JSConfirmDialog_
{
public:
    TDOMBind* fBind;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TString fMessage;  // offset: 0x10
    TString fPositiveLabel;  // offset: 0x18
    TString fNegativeLabel;  // offset: 0x20
    TInvokerInfo fInvokerInfo;  // offset: 0x28
};

struct TBrowserCommand_JSHttpRequest_
{
public:
    TJSClass* fEngineClass;  // offset: 0x0
    TJSObject fObject;  // offset: 0x8
    TBrowserPane* fSrcPane;  // offset: 0x10
    TContentRequest fContentRequest;  // offset: 0x18
    TInvokerInfo fInvokerInfo;  // offset: 0xc8
};

struct TBrowserCommand_JSPromptDialog_
{
public:
    TDOMBind* fBind;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    TString fMessage;  // offset: 0x10
    TString fValue;  // offset: 0x18
    TInvokerInfo fInvokerInfo;  // offset: 0x20
};

struct TBrowserCommand_JSTimeoutDialog_
{
public:
    TJSThread fThread;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
};

struct TBrowserCommand_OEM_
{
public:
    void* fCommand;  // offset: 0x0
    BrowserCommand_OEM_ReplyProc fReplyProc;  // offset: 0x8
    BrowserCommand_OEM_TidyProc fTidyProc;  // offset: 0x10
    BrowserCommand_OEM_IsMatchedProc fIsMatchedProc;  // offset: 0x18
};

struct TBrowserCommand_OpenWindow_
{
public:
    TBrowserPane* fSrcPane;  // offset: 0x0
    TFixedString fTargetName;  // offset: 0x8
    TFixedString fFeature;  // offset: 0x10
    slim_int fBy;  // offset: 0x18
    slim_bool fWithRequest;  // offset: 0x1c
    TContentRequest fContentRequest;  // offset: 0x20
    TBrowser* fBrowser;  // offset: 0xd0
    slim_pix fFormPix;  // offset: 0xd8
    slim_pix fCachePix;  // offset: 0xe0
    TInvokerInfo fInvokerInfo;  // offset: 0xe8
    TDOMBind* fBind;  // offset: 0x108
};

struct TBrowserCommand_PaneState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserPane* fPane;  // offset: 0x8
    slim_int fState;  // offset: 0x10
};

struct TBrowserCommand_PostDialog_
{
public:
    THTTPChannel fHTTPChannel;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
    TPostData fPostData;  // offset: 0x10
};

struct TBrowserCommand_RedirectDialog_
{
public:
    THTTPChannel fHTTPChannel;  // offset: 0x0
    slim_int fStatusCode;  // offset: 0x8
    slim_int fContentBy;  // offset: 0xc
    slim_int fMethod;  // offset: 0x10
    TURLString fURL;  // offset: 0x18
    TURLString fNewURL;  // offset: 0x20
};

struct TBrowserCommand_RequestInclusion_
{
public:
    TBrowserPane* fBrowserPane;  // offset: 0x0
    TContentRequest fContentRequest;  // offset: 0x8
    slim_pix fInclusionPix;  // offset: 0xb8
    slim_int fSpecifiedMIMEType;  // offset: 0xc0
    TBrowser* fBrowser;  // offset: 0xc8
    slim_pix fCachePix;  // offset: 0xd0
    TInvokerInfo fInvokerInfo;  // offset: 0xd8
};

struct TBrowserCommand_ServerCertConfirmDialog_
{
public:
    TSSL fSSL;  // offset: 0x0
    slim_int fVerifyResult;  // offset: 0x8
    TCertList fCertList;  // offset: 0x10
};

struct TBrowserCommand_SetLocation_
{
public:
    TBrowserPane* fBrowserPane;  // offset: 0x0
    TBrowserPane* fSrcPane;  // offset: 0x8
    TContentRequest fContentRequest;  // offset: 0x10
    TBrowser* fBrowser;  // offset: 0xc0
    slim_pix fFormPix;  // offset: 0xc8
    slim_pix fHistoryEntryPix;  // offset: 0xd0
    slim_pix fCachePix;  // offset: 0xd8
    TInvokerInfo fInvokerInfo;  // offset: 0xe0
};

struct TBrowserCommand_StartPlugin_
{
public:
    TNSPlugin* fNSPlugin;  // offset: 0x0
    slim_pix fClassPix;  // offset: 0x8
    slim_pix fInstancePix;  // offset: 0x10
    TBrowserPane* fPane;  // offset: 0x18
    slim_int fMIMEType;  // offset: 0x20
    TString fClassID;  // offset: 0x28
    TString fName;  // offset: 0x30
    TString fDescription;  // offset: 0x38
    TURLString fURL;  // offset: 0x40
};

struct TBrowserCommand_StartScript_
{
public:
    TBrowserPane* fPane;  // offset: 0x0
};

struct TBrowserCommand_StreamState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
    slim_int fState;  // offset: 0x10
};

struct TBrowserCommand_User_
{
public:
    slim_opaque fUserData;  // offset: 0x0
    BrowserCommand_User_ReplyProc fReplyProc;  // offset: 0x8
    BrowserCommand_User_TidyProc fTidyProc;  // offset: 0x10
    BrowserCommand_User_IsMatchedProc fIsMatchedProc;  // offset: 0x18
};

struct TBrowserCommand_ViewerWindowRequestInclusion_
{
public:
    TBrowserPane* fPane;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
};

struct TBrowserCommand_ViewerWindowSetLocation_
{
public:
    TBrowserPane* fSrcPane;  // offset: 0x0
    TURLString fURL;  // offset: 0x8
    TFixedString fTarget;  // offset: 0x10
    slim_pix fOutlinePix;  // offset: 0x18
    TPostData fPostData;  // offset: 0x20
    slim_int fMethod;  // offset: 0x28
    slim_bool fFromSystem;  // offset: 0x2c
};

struct TBrowserCommand_WindowProgressInfo_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    TBrowserWindowProgressInfo fInfo;  // offset: 0x8
};

struct TBrowserCommand_WindowState_
{
public:
    TBrowserWindow* fWindow;  // offset: 0x0
    slim_int fState;  // offset: 0x8
};

struct TBrowserCommand_XMLSAXError_
{
public:
    TSAXParseException fException;  // offset: 0x0
};

struct TBrowserReply_AuthDialog_
{
public:
    slim_bool fConfirmed;  // offset: 0x0
    slim_char* fUserName;  // offset: 0x8
    slim_char* fPassword;  // offset: 0x10
    slim_bool fKeepUserName;  // offset: 0x18
    slim_bool fKeepPassword;  // offset: 0x1c
};

struct TBrowserReply_ClientCertSelectDialog_
{
public:
    slim_int fIndex;  // offset: 0x0
};

struct TBrowserReply_CloseWindow_
{
public:
    slim_bool fClose;  // offset: 0x0
};

struct TBrowserReply_ConnectDialog_
{
public:
    slim_bool fDoConnect;  // offset: 0x0
};

struct TBrowserReply_CookieDialog_
{
public:
    slim_bool fAcceptCookie;  // offset: 0x0
};

struct TBrowserReply_HistoryBackForw_
{
public:
    slim_bool fDoHistoryBackForw;  // offset: 0x0
};

struct TBrowserReply_JSConfirmDialog_
{
public:
    slim_bool fConfirmed;  // offset: 0x0
};

struct TBrowserReply_JSHttpRequest_
{
public:
    slim_bool fDoRequestContent;  // offset: 0x0
};

struct TBrowserReply_JSPromptDialog_
{
public:
    slim_bool fConfirmed;  // offset: 0x0
    slim_char* fValue;  // offset: 0x8
};

struct TBrowserReply_JSTimeoutDialog_
{
public:
    slim_int fAction;  // offset: 0x0
};

struct TBrowserReply_OpenWindow_
{
public:
    TBrowserPane* fTargetPane;  // offset: 0x0
    slim_bool fDoRequestContent;  // offset: 0x8
};

struct TBrowserReply_PostDialog_
{
public:
    slim_bool fDoPost;  // offset: 0x0
};

struct TBrowserReply_RedirectDialog_
{
public:
    slim_bool fDoRedirect;  // offset: 0x0
    slim_int fMethod;  // offset: 0x4
};

struct TBrowserReply_RequestInclusion_
{
public:
    slim_bool fDoRequestContent;  // offset: 0x0
};

struct TBrowserReply_ServerCertConfirmDialog_
{
public:
    slim_bool fConfirmed;  // offset: 0x0
};

struct TBrowserReply_SetLocation_
{
public:
    slim_bool fDoRequestContent;  // offset: 0x0
};

struct TBrowserReply_StartPlugin_
{
public:
    slim_bool fAllowStart;  // offset: 0x0
};

struct TBrowserReply_StartScript_
{
public:
    slim_bool fAllowStart;  // offset: 0x0
};

struct TRenovateInfo_
{
public:
    slim_int fReason;  // offset: 0x0
    slim_int fFlag;  // offset: 0x4
    slim_int fRequestCharset;  // offset: 0x8
    slim_int fAutoDetectLangset;  // offset: 0xc
};

struct TBrowserCommand_RequestRenovate_
{
public:
    TBrowserPane* fPane;  // offset: 0x0
    TRenovateInfo fRenovateInfo;  // offset: 0x8
};

union TBrowserReply_
{
public:
    TBrowserReply_SetLocation uSetLocation;  // offset: 0x0
    TBrowserReply_RequestInclusion uRequestInclusion;  // offset: 0x0
    TBrowserReply_HistoryBackForw uHistoryBackForw;  // offset: 0x0
    TBrowserReply_CookieDialog uCookieDialog;  // offset: 0x0
    TBrowserReply_ConnectDialog uConnectDialog;  // offset: 0x0
    TBrowserReply_RedirectDialog uRedirectDialog;  // offset: 0x0
    TBrowserReply_PostDialog uPostDialog;  // offset: 0x0
    TBrowserReply_AuthDialog uAuthDialog;  // offset: 0x0
    TBrowserReply_ServerCertConfirmDialog uServerCertConfirmDialog;  // offset: 0x0
    TBrowserReply_ClientCertSelectDialog uClientCertSelectDialog;  // offset: 0x0
    TBrowserReply_StartScript uStartScript;  // offset: 0x0
    TBrowserReply_JSConfirmDialog uJSConfirmDialog;  // offset: 0x0
    TBrowserReply_JSPromptDialog uJSPromptDialog;  // offset: 0x0
    TBrowserReply_JSHttpRequest uJSHttpRequest;  // offset: 0x0
    TBrowserReply_JSTimeoutDialog uJSTimeoutDialog;  // offset: 0x0
    TBrowserReply_OpenWindow uOpenWindow;  // offset: 0x0
    TBrowserReply_CloseWindow uCloseWindow;  // offset: 0x0
    TBrowserReply_StartPlugin uStartPlugin;  // offset: 0x0
};

struct TBrowserCommand_
{
public:
    slim_int fCommandID;  // offset: 0x0
    slim_int fSubType;  // offset: 0x4
    slim_int fFlag;  // offset: 0x8
    BrowserCommand_AbortProc fAbortProc;  // offset: 0x10
    union
    {
    public:
        TBrowserCommand_SetLocation SetLocation;  // offset: 0x0
        TBrowserCommand_RequestInclusion RequestInclusion;  // offset: 0x0
        TBrowserCommand_HistoryBackForw HistoryBackForw;  // offset: 0x0
        TBrowserCommand_CookieDialog CookieDialog;  // offset: 0x0
        TBrowserCommand_ConnectDialog ConnectDialog;  // offset: 0x0
        TBrowserCommand_RedirectDialog RedirectDialog;  // offset: 0x0
        TBrowserCommand_PostDialog PostDialog;  // offset: 0x0
        TBrowserCommand_AuthDialog AuthDialog;  // offset: 0x0
        TBrowserCommand_ServerCertConfirmDialog ServerCertConfirmDialog;  // offset: 0x0
        TBrowserCommand_ClientCertSelectDialog ClientCertSelectDialog;  // offset: 0x0
        TBrowserCommand_StartScript StartScript;  // offset: 0x0
        TBrowserCommand_JSAlertDialog JSAlertDialog;  // offset: 0x0
        TBrowserCommand_JSConfirmDialog JSConfirmDialog;  // offset: 0x0
        TBrowserCommand_JSPromptDialog JSPromptDialog;  // offset: 0x0
        TBrowserCommand_JSHttpRequest JSHttpRequest;  // offset: 0x0
        TBrowserCommand_JSTimeoutDialog JSTimeoutDialog;  // offset: 0x0
        TBrowserCommand_OpenWindow OpenWindow;  // offset: 0x0
        TBrowserCommand_CloseWindow CloseWindow;  // offset: 0x0
        TBrowserCommand_StartPlugin StartPlugin;  // offset: 0x0
        TBrowserCommand_RequestRenovate RequestRenovate;  // offset: 0x0
        TBrowserCommand_HelperTypeAvail HelperTypeAvail;  // offset: 0x0
        TBrowserCommand_HelperDone HelperDone;  // offset: 0x0
        TBrowserCommand_HelperProgressInfo HelperProgressInfo;  // offset: 0x0
        TBrowserCommand_DeleteWindow DeleteWindow;  // offset: 0x0
        TBrowserCommand_StreamState StreamState;  // offset: 0x0
        TBrowserCommand_ContentState ContentState;  // offset: 0x0
        TBrowserCommand_PaneState PaneState;  // offset: 0x0
        TBrowserCommand_WindowState WindowState;  // offset: 0x0
        TBrowserCommand_FrameSetState FrameSetState;  // offset: 0x0
        TBrowserCommand_WindowProgressInfo WindowProgressInfo;  // offset: 0x0
        TBrowserCommand_ContentError ContentError;  // offset: 0x0
        TBrowserCommand_XMLSAXError XMLSAXError;  // offset: 0x0
        TBrowserCommand_Error Error;  // offset: 0x0
        TBrowserCommand_InputFormatError InputFormatError;  // offset: 0x0
        TBrowserCommand_ViewerWindowSetLocation ViewerWinSetLocation;  // offset: 0x0
        TBrowserCommand_ViewerWindowRequestInclusion ViewerWinRequestInclusion;  // offset: 0x0
        TBrowserCommand_BrowsingMode BrowsingMode;  // offset: 0x0
        TBrowserCommand_OEM OEM;  // offset: 0x0
        TBrowserCommand_User User;  // offset: 0x0
    } u;  // offset: 0x18
};

struct TBRFetchedCommandHolder_
{
public:
    TBRFetchedCommandHolder* fNext;  // offset: 0x0
    TBrowserCommand fCommand;  // offset: 0x8
};

struct TBRFetchedCommandList_
{
public:
    TBRFetchedCommandHolder* fFirst;  // offset: 0x0
    TBRFetchedCommandHolder* fLast;  // offset: 0x8
    TBRFetchedCommandHolder fFixedHolder[3];  // offset: 0x10
};

struct TBrowserCommandQueue_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    TDataArena* fArena;  // offset: 0x8
    slim_short fFlag;  // offset: 0x10
    slim_short fLockCount;  // offset: 0x12
    slim_pix fQueueRoot;  // offset: 0x18
    slim_pix fPendingRoot;  // offset: 0x20
    slim_pix fFreeRoot;  // offset: 0x28
    slim_pix fReservedPix[2];  // offset: 0x30
    TBRFetchedCommandList fHolderList;  // offset: 0x40
};

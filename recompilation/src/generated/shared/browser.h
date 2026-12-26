#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/aboutch.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/sdk/sdk/app/appmngr.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/basis/arena.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/ml/feed/atom.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/codec/bmp.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/nf/browser/bruievnt.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/basis/cdatafmt.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/command.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/contdtmn.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/content.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/conthndl.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/datap.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/depot.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/editor.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/filep.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/codec/gif.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/helpapp.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/history.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/html.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/http.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/basis/i18n.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/codec/ijgjpeg.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/js/jsclass.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/layout.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/codec/libpng.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/ml/feed/metapmak.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/mime.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/codec/mng.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/mulcont.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/netdoc.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/nsplugin.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/outline.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/pagemake.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/pagesave.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/pictp.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/pref0.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/psvcache.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/ptext.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/ml/feed/rdf.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/ml/feed/rss.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/ssl/ssl.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/txtparse.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/inet/url.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/usrscr.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/viewer.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/visit.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/vwrparse.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/vwrpmake.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/xml/wbxmlrdr.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/xml/wbxmltkz.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/wwwbase.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/xml/xmlread.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/www/xxmlscma.h"
#include "../../DD_ONLINE/middleware/snj_browser_ps3/slim/slim/basis/xxmltknz.h"

// Forward declarations
struct TAWSEmbedInterface_;
struct TAWSInterface_;
struct TAboutChannelClass_;
struct TAnonymousPageMaker_;
struct TApplicationClass_;
struct TAtomParserClass_;
struct TAtomTransformerClass_;
struct TBMPDecoderClass_;
struct TBinaryXMLReaderClass_;
struct TBrowserCommandQueue_;
struct TBrowserCommand_;
struct TBrowserHistoryClass_;
struct TBrowserHistory_;
struct TBrowserLib_;
struct TBrowserPageSaveInfoClass_;
struct TBrowserPref_;
struct TBrowserVisitClass_;
struct TBrowserVisit_;
struct TBrowserWindowProgressInfo_;
struct TCDATAFormatterClass_;
struct TContentClass_;
struct TContentDeterminerClass_;
struct TContentHandlerClass_;
struct TContentRequest_;
struct TContentSpecFactory_;
struct TDataArena_;
struct TDatapChannelClass_;
struct TDummyAWSInstance_;
struct TFilepChannelClass_;
struct TGIFDecoderClass_;
struct THTMLPageMakerClass_;
struct THTMLPageMaker_;
struct THTMLTokenizerClass_;
struct THTTPChannelClass_;
struct THelperApp_;
struct TI18NConverterClass_;
struct TIJGJPEGDecoderClass_;
struct TInvokerInfo_;
struct TJSClass_;
struct TLIBPNGDecoderClass_;
struct TMIMEInfoClass_;
struct TMIMEMPContentClass_;
struct TMNGDecoderClass_;
struct TMetaPageMakerClass_;
struct TMetaPageMaker_;
struct TMultiContentChannelClass_;
struct TNSPlugin_;
struct TNetDocChainClass_;
struct TNetDocChain_;
struct TNetDocClass_;
struct TNetDocEvaluator_;
struct TNetDocProcessorClass_;
struct TNetDoc_;
struct TObjectAnyParserClass_;
struct TPTextPageMakerClass_;
struct TPTextParserClass_;
struct TPWSContext_;
struct TPWSGlobalContext_;
struct TPageDepotClass_;
struct TPageDepotScriptEngineClass_;
struct TPageDepot_;
struct TPageEditorClass_;
struct TPageLayoutClass_;
struct TPageLayout_;
struct TPageMaker_;
struct TPageOutlineClass_;
struct TPageSaveCache_;
struct TPageSaveContentClass_;
struct TPanePrefAdjuster_;
struct TPictpChannelClass_;
struct TPlasticTextParserClass_;
struct TRDFParserClass_;
struct TRSSParserClass_;
struct TRSSTransformerClass_;
struct TRect_;
struct TRepository_;
struct TSSLClass_;
struct TSavedPageDataFeeder_;
struct TTextHTMLParserClass_;
struct TTextXMLReaderClass_;
struct TUIEventHandler_;
struct TURLSchemeInfoClass_;
struct TUserContentClass_;
struct TUserScriptManager_;
struct TViewerContentClass_;
struct TViewerContentPageMakerClass_;
struct TViewerContentPageMaker_;
struct TViewerContentParserClass_;
struct TWBXMLTokenizerClass_;
struct TXMLTokenizerClass_;
struct TxxMLSchemaStore_;
struct iTApplication_;
struct iTContent_;
struct iTFixedString_;
struct iTHTTPChannel_;
struct iTPostData_;
struct iTString_;
struct slim_handle_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TAppBrowserClass_;
struct TBrowserPaneClass_;
struct TBrowserPane_;
struct TBrowserTimerImpl_;
struct TBrowserWindowClass_;
struct TBrowserWindow_;
struct TBrowser_;
union TPageMakerStore_;
struct TPagePref_;
struct TViewerWindowClass_;

// Type aliases from DWARF
using TBrowserPane = TBrowserPane_;
using slim_int = int;
using BrowserPane_NotifyRePageMakeStateProc = void(*)(TBrowserPane*, slim_int);
using BrowserPane_SetPagePrefProc = void(*)(TBrowserPane*);
using BrowserPane_SetPreferredMediaTypePagePrefProc = void(*)(TBrowserPane*);
using BrowserPane_SetRequestPagePrefProc = void(*)(TBrowserPane*);
using slim_bool = unsigned int;
using TBrowserTimerImpl = TBrowserTimerImpl_;
using slim_opaque = slim_opaque_*;
using TBrowserTimer = slim_opaque;
using BrowserTimerImpl_KillTimerProc = slim_bool(*)(TBrowserTimerImpl*, TBrowserTimer);
using BrowserTimer_TimerProc = void(*)(slim_opaque);
using BrowserTimerImpl_SetTimerProc = TBrowserTimer(*)(TBrowserTimerImpl*, slim_int, BrowserTimer_TimerProc, slim_opaque);
using TBrowserWindow = TBrowserWindow_;
using slim_pix = slim_pix_*;
using BrowserWindow_AWSNotifyFocusProc = void(*)(TBrowserWindow*, TBrowserPane*, slim_pix, TBrowserPane*, slim_pix);
using TBrowserWindowProgressInfo = TBrowserWindowProgressInfo_;
using BrowserWindow_CalcProgressInfoProc = void(*)(TBrowserWindow*, TBrowserWindowProgressInfo*);
using BrowserWindow_CheckTotalSizeProc = slim_bool(*)(TBrowserWindow*);
using TBrowserWindowClass = TBrowserWindowClass_;
using TBrowser = TBrowser_;
using TAWSWindow = slim_opaque;
using TAWSSplitter = slim_opaque;
using TAWSPane = slim_opaque;
using BrowserWindow_InitProc = slim_bool(*)(TBrowserWindow*, TBrowserWindowClass*, TBrowser*, TAWSWindow, TAWSSplitter, TAWSPane, TBrowserWindow*, slim_int);
using BrowserWindow_TidyProc = void(*)(TBrowserWindow*);
using Browser_PaneHandleNextContentProc = slim_int(*)(TBrowser*, TBrowserPane*);
using TAWSEmbedInterface = TAWSEmbedInterface_;
using TAWSInterface = TAWSInterface_;
using TAboutChannelClass = TAboutChannelClass_;
using TAnonymousPageMaker = TAnonymousPageMaker_;
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TAppBrowserFrame = slim_opaque;
using TAppBrowserView = slim_opaque;
using TApplicationClass = TApplicationClass_;
using TAtomParserClass = TAtomParserClass_;
using TAtomTransformerClass = TAtomTransformerClass_;
using TBMPDecoderClass = TBMPDecoderClass_;
using TBinaryXMLReaderClass = TBinaryXMLReaderClass_;
using TBrowserCommand = TBrowserCommand_;
using TBrowserCommandQueue = TBrowserCommandQueue_;
using TBrowserHistory = TBrowserHistory_;
using TBrowserHistoryClass = TBrowserHistoryClass_;
using TBrowserLib = TBrowserLib_;
using TBrowserPageSaveInfoClass = TBrowserPageSaveInfoClass_;
using TBrowserPaneClass = TBrowserPaneClass_;
using TBrowserPref = TBrowserPref_;
using TBrowserVisit = TBrowserVisit_;
using TBrowserVisitClass = TBrowserVisitClass_;
using iTHTTPChannel = iTHTTPChannel_;
using THTTPChannel = iTHTTPChannel* *;
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using TBrowser_ConnectCallback = slim_bool(*)(TBrowser*, THTTPChannel, TURLString, slim_int, TPostData, slim_opaque);
using TCDATAFormatterClass = TCDATAFormatterClass_;
using TContent = iTContent_* *;
using TContentClass = TContentClass_;
using TContentDeterminerClass = TContentDeterminerClass_;
using TContentHandlerClass = TContentHandlerClass_;
using TContentRequest = TContentRequest_;
using TContentSpecFactory = TContentSpecFactory_;
using TDataArena = TDataArena_;
using TDatapChannelClass = TDatapChannelClass_;
using TDummyAWSInstance = TDummyAWSInstance_;
using TFilepChannelClass = TFilepChannelClass_;
using TGIFDecoderClass = TGIFDecoderClass_;
using THTMLPageMaker = THTMLPageMaker_;
using THTMLPageMakerClass = THTMLPageMakerClass_;
using THTMLTokenizerClass = THTMLTokenizerClass_;
using THTTPChannelClass = THTTPChannelClass_;
using THelperApp = THelperApp_;
using TI18NConverterClass = TI18NConverterClass_;
using TIJGJPEGDecoderClass = TIJGJPEGDecoderClass_;
using TInvokerInfo = TInvokerInfo_;
using TJSClass = TJSClass_;
using TLIBPNGDecoderClass = TLIBPNGDecoderClass_;
using TMIMEInfoClass = TMIMEInfoClass_;
using TMIMEMPContentClass = TMIMEMPContentClass_;
using TMNGDecoderClass = TMNGDecoderClass_;
using TMetaPageMaker = TMetaPageMaker_;
using TMetaPageMakerClass = TMetaPageMakerClass_;
using TMultiContentChannelClass = TMultiContentChannelClass_;
using TNSPlugin = TNSPlugin_;
using TNetDoc = TNetDoc_;
using TNetDocChain = TNetDocChain_;
using TNetDocChainClass = TNetDocChainClass_;
using TNetDocClass = TNetDocClass_;
using TNetDocEvaluator = TNetDocEvaluator_;
using TNetDocProcessorClass = TNetDocProcessorClass_;
using TObjectAnyParserClass = TObjectAnyParserClass_;
using TPTextPageMakerClass = TPTextPageMakerClass_;
using TPTextParserClass = TPTextParserClass_;
using TPWSContext = TPWSContext_;
using TPWSGlobalContext = TPWSGlobalContext_;
using TPageDepot = TPageDepot_;
using TPageDepotClass = TPageDepotClass_;
using TPageDepotScriptEngineClass = TPageDepotScriptEngineClass_;
using TPageEditorClass = TPageEditorClass_;
using TPageLayout = TPageLayout_;
using TPageLayoutClass = TPageLayoutClass_;
using TPageMaker = TPageMaker_;
using TPageMakerStore = TPageMakerStore_;
using TPageOutlineClass = TPageOutlineClass_;
using TPagePref = TPagePref_;
using TPageSaveCache = TPageSaveCache_;
using TPageSaveContentClass = TPageSaveContentClass_;
using TPanePrefAdjuster = TPanePrefAdjuster_;
using TPictpChannelClass = TPictpChannelClass_;
using TPlasticTextParserClass = TPlasticTextParserClass_;
using TRDFParserClass = TRDFParserClass_;
using TRSSParserClass = TRSSParserClass_;
using TRSSTransformerClass = TRSSTransformerClass_;
using TRect = TRect_;
using TRepository = TRepository_;
using TSSLClass = TSSLClass_;
using TSavedPageDataFeeder = TSavedPageDataFeeder_;
using TString = iTString_* *;
using TTextHTMLParserClass = TTextHTMLParserClass_;
using TTextXMLReaderClass = TTextXMLReaderClass_;
using TUIEventHandler = TUIEventHandler_;
using TURLSchemeInfoClass = TURLSchemeInfoClass_;
using TUserContentClass = TUserContentClass_;
using TUserScriptManager = TUserScriptManager_;
using TViewerContentClass = TViewerContentClass_;
using TViewerContentPageMaker = TViewerContentPageMaker_;
using TViewerContentPageMakerClass = TViewerContentPageMakerClass_;
using TViewerContentParserClass = TViewerContentParserClass_;
using TViewerWindowClass = TViewerWindowClass_;
using TWBXMLTokenizerClass = TWBXMLTokenizerClass_;
using TXMLTokenizerClass = TXMLTokenizerClass_;
using TxxMLSchemaStore = TxxMLSchemaStore_;
using appbrowser_command_proc = slim_bool(*)(TAppBrowser, TBrowserCommand*);
using slim_fixed_point = slim_int;
using slim_handle = slim_handle_*;

struct TAppBrowserClass_
{
public:
    TApplicationClass fBase;  // offset: 0x0
    TBrowser* fBrowser;  // offset: 0x40
    TRepository* fRepository;  // offset: 0x48
    TBrowserLib* fBrowserLib;  // offset: 0x50
    TUIEventHandler fUIEventHandler;  // offset: 0x58
    appbrowser_command_proc fCommandProc;  // offset: 0x160
    slim_int fMemoryReserveSize;  // offset: 0x168
    slim_handle fMemoryCrisisReserve;  // offset: 0x170
    slim_int fMemoryReserveSizeCore;  // offset: 0x178
    slim_handle fMemoryCrisisReserveCore;  // offset: 0x180
    slim_int fCacheScale;  // offset: 0x188
    slim_int fFlag;  // offset: 0x18c
    slim_int fMaxWindows;  // offset: 0x190
    slim_bool fMemoryCrisis;  // offset: 0x194
    slim_int fDocStartCounter;  // offset: 0x198
    TString fSearchTextText;  // offset: 0x1a0
    slim_int fSearchTextCharSet;  // offset: 0x1a8
    slim_int fSearchTextFlag;  // offset: 0x1ac
    slim_int fAutoLoadImageBound;  // offset: 0x1b0
    slim_int fCookieChecksum;  // offset: 0x1b4
    slim_int fVisitListChecksum;  // offset: 0x1b8
    TAppBrowserFrame(*fFrameWindowNew)(TAppBrowser, TRect*, slim_bool, TAppBrowserView*);  // offset: 0x1c0
    void(*fFrameWindowDelete)(TAppBrowserFrame, TAppBrowserView);  // offset: 0x1c8
    void(*fBrowserWindowNext)(TAppBrowserView, slim_int);  // offset: 0x1d0
    TAWSWindow(*fBrowserWindowNew)(TAppBrowser, TAppBrowserView, slim_int);  // offset: 0x1d8
    void(*fBrowserWindowDelete)(TAWSWindow);  // offset: 0x1e0
    slim_int(*fBrowserWindowCount)(TAppBrowserView);  // offset: 0x1e8
    TAWSWindow(*fGetCurrentWindow)(TAppBrowserView, slim_int*);  // offset: 0x1f0
    TAWSWindow(*fGetWindowNth)(TAppBrowserView, slim_int);  // offset: 0x1f8
    TBrowserWindow* (*fGetBrowserWindow)(TAWSWindow);  // offset: 0x200
    TBrowserPane* (*fGetBrowserPane)(TAWSPane);  // offset: 0x208
    void(*fViewWindowResize)(TAppBrowser, TAppBrowserView, TRect*);  // offset: 0x210
    void(*fGetWindowMag)(TAWSWindow, slim_int*, slim_int*);  // offset: 0x218
    void(*fSetWindowMag)(TAWSWindow, slim_int, slim_int);  // offset: 0x220
    slim_bool(*fImageSelectMode)(TAWSWindow);  // offset: 0x228
    slim_bool(*fSetImageSelectMode)(TAWSWindow, slim_bool);  // offset: 0x230
    void(*fPaneSetFocus)(TAWSWindow, TAWSPane);  // offset: 0x238
    void(*fSetNeedRenovate)(TAWSWindow, slim_bool);  // offset: 0x240
    slim_bool(*fGetNeedRenovate)(TAWSWindow);  // offset: 0x248
};

struct TBrowserPaneClass_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    slim_int fMaxPanes;  // offset: 0x8
    void* (*fAltAllocProc)(slim_int);  // offset: 0x10
    void(*fAltFreeProc)(void*);  // offset: 0x18
    void(*fPaneTidyCallback)(TBrowserPane_*, slim_int);  // offset: 0x20
    BrowserPane_SetPagePrefProc fSetPagePrefProc;  // offset: 0x28
    BrowserPane_SetRequestPagePrefProc fSetRequestPagePrefProc;  // offset: 0x30
    BrowserPane_SetPreferredMediaTypePagePrefProc fSetPreferredMediaTypePagePrefProc;  // offset: 0x38
    BrowserPane_NotifyRePageMakeStateProc fNotifyRePageMakeStateProc;  // offset: 0x40
    void(*fInitContentRequestProc)(TBrowserPane_*, TContentRequest*);  // offset: 0x48
    void(*fCloseNextContentProc)(TBrowserPane_*, slim_int);  // offset: 0x50
    slim_int(*fRequestContentProc)(TBrowserPane_*, TContentRequest*, TContent*);  // offset: 0x58
    slim_int(*fRequestFrameProc)(TBrowserPane_*, TBrowserPane*, slim_int, TURLString, slim_int, slim_int, slim_int, slim_int);  // offset: 0x60
    slim_bool(*fTransCoordToParentPaneProc)(TBrowserPane_*, TRect*);  // offset: 0x68
    TContentClass* fContentClass;  // offset: 0x70
    TNetDocChainClass* fNetDocChainClass;  // offset: 0x78
    TPageDepotClass* fPageDepotClass;  // offset: 0x80
    TPageLayoutClass* fPageLayoutClass;  // offset: 0x88
    TPageEditorClass* fPageEditorClass;  // offset: 0x90
    TBrowserPane* fBrowserPaneStore;  // offset: 0x98
    slim_int fInitialStyleGroupFlag;  // offset: 0xa0
};

struct TBrowserTimerImpl_
{
public:
    BrowserTimerImpl_SetTimerProc fSetTimer;  // offset: 0x0
    BrowserTimerImpl_KillTimerProc fKillTimer;  // offset: 0x8
    slim_opaque fUserData;  // offset: 0x10
};

struct TBrowserWindowClass_
{
public:
    TBrowserPaneClass* fBrowserPaneClass;  // offset: 0x0
    TBrowserHistoryClass* fBrowserHistoryClass;  // offset: 0x8
    TBrowserVisit fBrowserVisit;  // offset: 0x10
    TBrowserWindow* fBrowserWindow;  // offset: 0x138
    slim_int fFocusScrollAmountH;  // offset: 0x140
    slim_int fFocusScrollAmountV;  // offset: 0x144
    slim_int fTotalContentSizeLimit;  // offset: 0x148
    slim_int fObjectSize;  // offset: 0x14c
    BrowserWindow_InitProc fInitProc;  // offset: 0x150
    BrowserWindow_TidyProc fTidyProc;  // offset: 0x158
    BrowserWindow_AWSNotifyFocusProc fAWSNotifyFocus;  // offset: 0x160
    BrowserWindow_CheckTotalSizeProc fCheckTotalSize;  // offset: 0x168
    BrowserWindow_CalcProgressInfoProc fCalcProgressInfo;  // offset: 0x170
};

union TPageMakerStore_
{
public:
    TPageMaker uPageMaker;  // offset: 0x0
    THTMLPageMaker uHTMLPageMaker;  // offset: 0x0
    TMetaPageMaker uMetaPageMaker;  // offset: 0x0
    TViewerContentPageMaker uViewerContentPageMaker;  // offset: 0x0
    TAnonymousPageMaker uAnonymousPageMaker;  // offset: 0x0
};

struct TPagePref_
{
public:
    slim_int fFlag;  // offset: 0x0
    slim_int fDepotFlag;  // offset: 0x4
    slim_fixed_point fMag;  // offset: 0x8
    slim_fixed_point fTextMag;  // offset: 0xc
    slim_fixed_point fImageMag;  // offset: 0x10
    slim_int fMediaTypes;  // offset: 0x14
    slim_int fMediaGroups;  // offset: 0x18
    slim_int fTableLayout;  // offset: 0x1c
    slim_int fBlockHeightPolicy;  // offset: 0x20
    slim_int fLineHeightPolicy;  // offset: 0x24
    slim_int fCSSDPI;  // offset: 0x28
    slim_int fDocTypeMode;  // offset: 0x2c
    slim_int fAutoLoadImageBound;  // offset: 0x30
    slim_int fDeleteImageBound;  // offset: 0x34
    slim_int fWaitDecodeImage;  // offset: 0x38
    slim_int fQueryReqInclMask;  // offset: 0x3c
    slim_int fAltLinkMedia;  // offset: 0x40
    slim_int fExtFlag;  // offset: 0x44
    slim_int fCSSPreferredMediaType;  // offset: 0x48
    slim_int fBlockWidthPolicy;  // offset: 0x4c
    slim_int fLuminanceThreshold;  // offset: 0x50
    slim_int fPlaceHolderConfig;  // offset: 0x54
    slim_int fPlaceHolderIconMargin;  // offset: 0x58
    slim_int fPlaceHolderDrawMinSize;  // offset: 0x5c
    slim_int fMinFontSize;  // offset: 0x60
    slim_int fMaxFontSize;  // offset: 0x64
    slim_int fFrameWidthPolicy;  // offset: 0x68
    slim_int fFrameHeightPolicy;  // offset: 0x6c
    slim_int fIFrameWidthPolicy;  // offset: 0x70
    slim_int fIFrameHeightPolicy;  // offset: 0x74
};

struct TViewerWindowClass_
{
public:
    TBrowserWindowClass fBase;  // offset: 0x0
};

struct TBrowserPane_
{
public:
    TBrowserPaneClass* fClass;  // offset: 0x0
    slim_int fPaneFlag;  // offset: 0x8
    TPagePref fPanePref;  // offset: 0xc
    TContent fContent;  // offset: 0x88
    slim_int fCurrentContentState;  // offset: 0x90
    TInvokerInfo fCurrentContentInvokerInfo;  // offset: 0x98
    TPanePrefAdjuster* fCurrentPanePrefAdjuster;  // offset: 0xb8
    slim_int fNextFlag;  // offset: 0xc0
    TContent fNextContent;  // offset: 0xc8
    slim_int fNextContentState;  // offset: 0xd0
    TPanePrefAdjuster* fNextPanePrefAdjuster;  // offset: 0xd8
    TInvokerInfo fNextContentInvokerInfo;  // offset: 0xe0
    TBrowserPane* fParent;  // offset: 0x100
    TBrowserPane* fFirstChild;  // offset: 0x108
    TBrowserPane* fNextSibling;  // offset: 0x110
    TBrowserPane* fOpener;  // offset: 0x118
    slim_int fPaneDepth;  // offset: 0x120
    slim_pix fFramePix;  // offset: 0x128
    slim_pix fPageFramePix;  // offset: 0x130
    TNetDocChain fNetDocChain;  // offset: 0x138
    TPageDepot fPageDepot;  // offset: 0x1588
    TPageMakerStore fPageMakerStore;  // offset: 0x25c0
    TPageLayout fPageLayout;  // offset: 0x2810
    TBrowserWindow* fBrowserWindow;  // offset: 0x2c00
    TAWSSplitter fAWSSplitter;  // offset: 0x2c08
    TAWSPane fAWSPane;  // offset: 0x2c10
    slim_pix fFocusedEventTarget;  // offset: 0x2c18
    slim_pix fLastFocusedEventTarget;  // offset: 0x2c20
    slim_int fLastMouseDownX;  // offset: 0x2c28
    slim_int fLastMouseDownY;  // offset: 0x2c2c
    slim_int fUpdateLockCount;  // offset: 0x2c30
    TString fTitle;  // offset: 0x2c38
    TFixedString fNameStr;  // offset: 0x2c40
    TURLString fSourceURL;  // offset: 0x2c48
    slim_int fFrameSetFocusedPane;  // offset: 0x2c50
    TFixedString fDefaultStyleGroup;  // offset: 0x2c58
    TFixedString fSelectedStyleGroup;  // offset: 0x2c60
    slim_int fStyleGroupFlag;  // offset: 0x2c68
    slim_int fAutoReloadFlag;  // offset: 0x2c6c
    slim_int fAutoReloadMode;  // offset: 0x2c70
    slim_int fAutoReloadStart;  // offset: 0x2c74
    slim_int fAutoReloadTime;  // offset: 0x2c78
    slim_pix fBackupFocusedTarget;  // offset: 0x2c80
    slim_pix fNextLocalParams;  // offset: 0x2c88
    slim_pix fCurrentLocalParams;  // offset: 0x2c90
    slim_pix fNextHistoryEntry;  // offset: 0x2c98
};

struct TBrowserWindow_
{
public:
    TBrowserWindowClass* fClass;  // offset: 0x0
    slim_int fWindowFlag;  // offset: 0x8
    TPagePref fWindowPref;  // offset: 0xc
    TAWSInterface* fAWSInterface;  // offset: 0x88
    TAWSEmbedInterface* fAWSEmbedInterface;  // offset: 0x90
    TAWSWindow fAWSWindow;  // offset: 0x98
    slim_int fPanes;  // offset: 0xa0
    slim_int fMaxPanesPerWindow;  // offset: 0xa4
    slim_int fMaxPaneDepth;  // offset: 0xa8
    TBrowser* fApp;  // offset: 0xb0
    TBrowserWindow* fNext;  // offset: 0xb8
    TBrowserPane* fRootPane;  // offset: 0xc0
    TBrowserHistory fHistory;  // offset: 0xc8
    TBrowserPane* fMouseDownPane;  // offset: 0x130
    TBrowserPane* fMouseMovePane;  // offset: 0x138
    TBrowserPane* fCursorPane;  // offset: 0x140
    TBrowserPane* fFocusedPane;  // offset: 0x148
    TBrowserPane* fTextSelectionPane;  // offset: 0x150
    TBrowserPane* fSelectedPane;  // offset: 0x158
    TBrowserPane* fPendingSelectedPane;  // offset: 0x160
    slim_int fDocumentReadingCount;  // offset: 0x168
    slim_int fDocumentProgressCount;  // offset: 0x16c
    slim_int fTotalContentSizeLimit;  // offset: 0x170
    TString fStatus;  // offset: 0x178
    TString fDefaultStatus;  // offset: 0x180
    slim_opaque fUserData;  // offset: 0x188
    TBrowserWindowProgressInfo fProgressInfo;  // offset: 0x190
    slim_pix fLocalParamRoot;  // offset: 0x1b8
    TPWSContext* fPlateWindowContext;  // offset: 0x1c0
};

struct TBrowser_
{
public:
    slim_int fBrowserFlag;  // offset: 0x0
    Browser_PaneHandleNextContentProc fPaneHandleNextContent;  // offset: 0x8
    TDataArena fDataArena;  // offset: 0x10
    TMIMEInfoClass fMIMEInfoClass;  // offset: 0x38
    TURLSchemeInfoClass fURLSchemeInfoClass;  // offset: 0x68
    TContentClass fContentClass;  // offset: 0x90
    THTTPChannelClass fHTTPChannelClass;  // offset: 0xa30
    TFilepChannelClass fFilepChannelClass;  // offset: 0x5ec0
    TAboutChannelClass fAboutChannelClass;  // offset: 0x5f60
    TPictpChannelClass fPictpChannelClass;  // offset: 0x5fc0
    TDatapChannelClass fDatapChannelClass;  // offset: 0x6028
    TMultiContentChannelClass fMultiContentChannelClass;  // offset: 0x6080
    TMIMEMPContentClass fMIMEMPContentClass;  // offset: 0x60d8
    TUserContentClass fUserContentClass;  // offset: 0x61a8
    TBrowserPageSaveInfoClass fPageSaveInfoClass;  // offset: 0x6210
    TPageSaveContentClass fPageSaveContentClass;  // offset: 0x6240
    TSavedPageDataFeeder* fSavedPageDataFeeder;  // offset: 0x62d8
    TSSLClass fSSLClass;  // offset: 0x62e0
    TPageOutlineClass fPageOutlineClass;  // offset: 0x6598
    TNetDocChainClass fNetDocChainClass;  // offset: 0x65a8
    TNetDocClass fNetDocClass;  // offset: 0x65b0
    TNetDocProcessorClass fNetDocProcessorClass;  // offset: 0x65f0
    TPageDepotScriptEngineClass fJavaScriptClass;  // offset: 0x6600
    TJSClass fJavaScriptCoreClass;  // offset: 0x7300
    TUserScriptManager fUserScriptManager;  // offset: 0x85d0
    TCDATAFormatterClass fCDATAFormatterClass;  // offset: 0x9c88
    TTextHTMLParserClass fTextHTMLParserClass;  // offset: 0x9cc8
    TPlasticTextParserClass fPlasticTextParserClass;  // offset: 0x9e28
    TObjectAnyParserClass fObjectAnyParserClass;  // offset: 0x9fc0
    TViewerContentParserClass fViewerContentParserClass;  // offset: 0xa128
    TNetDocProcessorClass fViewerContentProcessorClass;  // offset: 0xa2a8
    TNetDoc fNetDoc[4];  // offset: 0xa2b8
    TI18NConverterClass fI18NConverterClass;  // offset: 0xf398
    TxxMLSchemaStore fSchemaStore;  // offset: 0xf3a0
    THTMLTokenizerClass fHTMLTokenizerClass;  // offset: 0x101f8
    TXMLTokenizerClass fXMLTokenizerClass;  // offset: 0x10230
    TWBXMLTokenizerClass fWBXMLTokenizerClass;  // offset: 0x10268
    TTextXMLReaderClass fTextXMLReaderClass;  // offset: 0x10298
    TBinaryXMLReaderClass fBinaryXMLReaderClass;  // offset: 0x10310
    THTMLPageMakerClass fHTMLPageMakerClass;  // offset: 0x10388
    TPageDepotClass fPageDepotClass;  // offset: 0x106b8
    TPageLayoutClass fPageLayoutClass;  // offset: 0x111f8
    TPageEditorClass fPageEditorClass;  // offset: 0x11200
    TViewerContentPageMakerClass fViewerContentPageMakerClass;  // offset: 0x112c8
    TPTextParserClass fPTextParserClass;  // offset: 0x115f8
    TPTextPageMakerClass fPTextPageMakerClass;  // offset: 0x116f0
    TNetDocProcessorClass fPTextProcessorClass;  // offset: 0x117b8
    TNetDocProcessorClass fMetaProcessorClass;  // offset: 0x117c8
    TMetaPageMakerClass fMetaPageMakerClass;  // offset: 0x117d8
    TRDFParserClass fRDFParserClass;  // offset: 0x118a0
    TRSSParserClass fRSSParserClass;  // offset: 0x11a78
    TNetDocProcessorClass fRSSProcessorClass;  // offset: 0x11c50
    TRSSTransformerClass fRSSTransformerClass;  // offset: 0x11c60
    TNetDocEvaluator fRSSTransformationEvaluator;  // offset: 0x11d60
    TAtomParserClass fAtomParserClass;  // offset: 0x11d70
    TNetDocProcessorClass fAtomProcessorClass;  // offset: 0x11f48
    TAtomTransformerClass fAtomTransformerClass;  // offset: 0x11f58
    TNetDocEvaluator fAtomTransformationEvaluator;  // offset: 0x120a0
    TGIFDecoderClass fGIFDecoderClass;  // offset: 0x120b0
    TIJGJPEGDecoderClass fIJGJPEGDecoderClass;  // offset: 0x130e8
    TLIBPNGDecoderClass fLIBPNGDecoderClass;  // offset: 0x13128
    TMNGDecoderClass fMNGDecoderClass;  // offset: 0x13158
    TBMPDecoderClass fBMPDecoderClass;  // offset: 0x13198
    TBrowserWindowClass fBrowserWindowClass;  // offset: 0x131c8
    TBrowserPaneClass fBrowserPaneClass;  // offset: 0x13340
    TBrowserHistoryClass fBrowserHistoryClass;  // offset: 0x133e8
    TBrowserVisitClass fBrowserVisitClass;  // offset: 0x13428
    TBrowserPane fBrowserPane[4];  // offset: 0x13438
    TAWSInterface* fAWSInterface[3];  // offset: 0x1e6b8
    TAWSEmbedInterface* fAWSEmbedInterface[3];  // offset: 0x1e6d0
    slim_int fPanes;  // offset: 0x1e6e8
    TViewerWindowClass fViewerWindowClass;  // offset: 0x1e6f0
    TViewerContentClass fViewerContentClass;  // offset: 0x1e868
    TNSPlugin fNSPlugin;  // offset: 0x1e8d8
    THelperApp fHelperApp;  // offset: 0x1e920
    TBrowserCommandQueue fCommandQueue;  // offset: 0x1e940
    TBrowserPref fPref;  // offset: 0x1ed20
    slim_handle fMemoryCrisisReserve;  // offset: 0x1f068
    slim_int fMemoryCrisisType;  // offset: 0x1f070
    TContentDeterminerClass fContentDeterminerClass;  // offset: 0x1f078
    TContentHandlerClass fContentHandlerClass;  // offset: 0x1f0e0
    void(*fWakeUpCallback)(slim_opaque);  // offset: 0x1f118
    slim_opaque fWakeUpCallbackAux;  // offset: 0x1f120
    TDummyAWSInstance* fDummyAWS;  // offset: 0x1f128
    slim_pix fLocalParamRoot;  // offset: 0x1f130
    slim_pix fEventParamList;  // offset: 0x1f138
    TString fExpiredContentString;  // offset: 0x1f140
    TContentSpecFactory fPgSvCchSpecFactory;  // offset: 0x1f148
    TPageSaveCache fPageSaveCache;  // offset: 0x1f160
    TPWSGlobalContext* fPlateGlobalContext;  // offset: 0x1fb28
    TBrowser_ConnectCallback fConnectCallback;  // offset: 0x1fb30
    slim_opaque fConnectCallbackAux;  // offset: 0x1fb38
    slim_bool fIsYielded;  // offset: 0x1fb40
};

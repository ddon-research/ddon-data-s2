#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../codec/codec.h"
#include "../basis/coll_s.h"
#include "css.h"
#include "dom.h"
#include "style.h"
#include "wwwbase.h"

// Forward declarations
struct TBrowserPane_;
struct TBrowser_;
struct TCSSParserClass_;
struct TCSSParser_;
struct TCSSStyleCascadeResolver_;
union TContentParserStore_;
struct TContentRequest_;
struct TDOMBindClass_;
struct TDOMBind_;
struct TElementStyleClass_;
struct TElementStylePreference_;
struct TElementStyle_;
struct TI18NConverterClass_;
struct TImageDecoderClass_;
struct TInvokerInfo_;
struct TNSPlugin_;
struct TNetDoc_;
struct TPageEvent_;
struct TPageImage_;
struct TPageInclusion_Image_;
struct TPageInclusion_NPStream_;
struct TPageOutline_;
struct TPageScriptInfo_;
struct TPageThread_Event_;
struct TTree_;
struct TWWWImageClass_;
struct TWWWPixelMapClassPool_;
struct iTContent_;
struct iTFixedString_;
struct iTPostData_;
struct iTString_;
struct iTWWWImage_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TPageDepotClass_;
struct TPageDepotScriptEngineClass_;
struct TPageDepotScriptEngine_;
struct TPageDepot_;
struct TPageImageDecoder_;

// Type aliases from DWARF
using TPageDepot = TPageDepot_;
using PageDepot_AutoClearFocusProc = void(*)(TPageDepot*);
using PageDepot_AutoSetFocusProc = void(*)(TPageDepot*);
using slim_bool = unsigned int;
using slim_pix = slim_pix_*;
using TPageImage = TPageImage_;
using TString = iTString_* *;
using slim_int = int;
using PageDepot_GetImageAltTextProc = slim_bool(*)(TPageDepot*, slim_pix, TPageImage*, TString*, slim_int*);
using TPageInclusion_Image = TPageInclusion_Image_;
using PageDepot_IsValidImageProc = slim_bool(*)(TPageInclusion_Image*);
using TPageInclusion_NPStream = TPageInclusion_NPStream_;
using PageDepot_IsValidPluginImageProc = slim_bool(*)(TPageInclusion_NPStream*);
using PageDepot_NeedDrawingImageIconProc = slim_bool(*)(TPageDepot*, slim_int, slim_pix, TPageInclusion_Image*);
using PageDepot_NotifyStartDocumentProc = slim_int(*)(TPageDepot*);
using TContentRequest = TContentRequest_;
using TContent = iTContent_* *;
using PageDepot_OpenInclusionProc = slim_int(*)(TPageDepot*, TContentRequest*, slim_int, slim_int, slim_pix, TContent*);
using PageDepot_PrepareNeighborEventTargetProc = void(*)(TPageDepot*, slim_pix*, slim_pix*, slim_pix*, slim_pix*);
using slim_opaque = slim_opaque_*;
using TAWSFont = slim_opaque;
using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using TCSSParser = TCSSParser_;
using TCSSParserClass = TCSSParserClass_;
using TCSSStyleCascadeResolver = TCSSStyleCascadeResolver_;
using TContentParserStore = TContentParserStore_;
using TDOMBind = TDOMBind_;
using TDOMBindClass = TDOMBindClass_;
using TTree = TTree_;
using TDepotTree = TTree;
using TElementStyle = TElementStyle_;
using TElementStyleClass = TElementStyleClass_;
using TElementStylePreference = TElementStylePreference_;
using TFixedString = iTFixedString_* *;
using TI18NConverterClass = TI18NConverterClass_;
using TImageDecoderClass = TImageDecoderClass_;
using TInvokerInfo = TInvokerInfo_;
using TNSPlugin = TNSPlugin_;
using TNetDoc = TNetDoc_;
using TPageDepotClass = TPageDepotClass_;
using TPageDepotScriptEngine = TPageDepotScriptEngine_;
using TPageDepotScriptEngineClass = TPageDepotScriptEngineClass_;
using TPageDepotScriptEngine_AbortProc = void(*)(TPageDepotScriptEngine*);
using TPageDepotScriptEngine_DeleteContextProc = void(*)(TPageDepotScriptEngine*);
using TPageDepotScriptEngine_DeleteEventObjProc = void(*)(TPageDepotScriptEngine*, slim_opaque);
using TPageDepotScriptEngine_DeleteFuncObjProc = void(*)(TPageDepotScriptEngine*, slim_opaque);
using TPageDepotScriptEngine_FinalizeProc = void(*)(TPageDepotScriptEngineClass*);
using TPageDepotScriptEngine_InitializeProc = slim_bool(*)(TPageDepotScriptEngineClass*, TNSPlugin*);
using TPageDepotScriptEngine_IsThreadRunningProc = slim_bool(*)(TPageDepotScriptEngine*, slim_opaque);
using TPageOutline = TPageOutline_;
using TPageDepotScriptEngine_NewContextProc = slim_bool(*)(TPageDepotScriptEngine*, TPageOutline*, TContentParserStore*, TBrowserPane*);
using TPageEvent = TPageEvent_;
using TPageDepotScriptEngine_NewEventObjProc = slim_opaque(*)(TPageDepotScriptEngine*, TPageEvent*);
using TPageDepotScriptEngine_NotifyDeletePaneProc = void(*)(TPageDepotScriptEngineClass*, TBrowserPane*, slim_bool);
using TPageDepotScriptEngine_NotifyFinalizeProc = void(*)(TPageDepotScriptEngineClass*);
using TPageDepotScriptEngine_NotifyMutationProc = void(*)(TPageDepotScriptEngineClass*, TNetDoc*, slim_pix, slim_pix);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using TPageScriptInfo = TPageScriptInfo_;
using TPageDepotScriptEngine_ParseUserScriptProc = slim_int(*)(TPageDepotScriptEngine*, slim_char*, slim_int, TPageScriptInfo*, slim_opaque*);
using TPageDepotScriptEngine_PostProgressProc = slim_int(*)(TPageDepotScriptEngineClass*);
using TPageDepotScriptEngine_PreProgressProc = slim_int(*)(TPageDepotScriptEngineClass*);
using TPageDepotScriptEngine_ProgressProc = slim_int(*)(TPageDepotScriptEngine*, slim_bool);
using TPageDepotScriptEngine_QueryDeleteNodeProc = void(*)(TPageDepotScriptEngineClass*, TNetDoc*, slim_pix, slim_bool*);
using TPageDepotScriptEngine_SetNavigatorAttrProc = slim_bool(*)(TPageDepotScriptEngineClass*, slim_int, slim_opaque);
using TPageThread_Event = TPageThread_Event_;
using TPageDepotScriptEngine_StartEventThreadProc = slim_opaque(*)(TPageDepotScriptEngine*, slim_char*, slim_int, TPageScriptInfo*, slim_opaque, TPageThread_Event*);
using TPageDepotScriptEngine_StartThreadProc = slim_opaque(*)(TPageDepotScriptEngine*, slim_char*, slim_int, TPageScriptInfo*);
using TPageDepotScriptEngine_StopEventThreadProc = void(*)(TPageDepotScriptEngine*, slim_opaque, TPageEvent*);
using TPageDepotScriptEngine_StopThreadProc = void(*)(TPageDepotScriptEngine*, slim_opaque);
using TPageDepotScriptEngine_ThreadProgressProc = slim_int(*)(TPageDepotScriptEngine*, slim_opaque);
using TPageImageDecoder = TPageImageDecoder_;
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using TURLString = TFixedString;
using TWWWImage = iTWWWImage_* *;
using TWWWImageClass = TWWWImageClass_;
using TWWWPixelMapClassPool = TWWWPixelMapClassPool_;

struct TPageDepotScriptEngineClass_
{
public:
    slim_int fType;  // offset: 0x0
    TDOMBindClass fDOMBindClass;  // offset: 0x8
    TBrowser* fBrowser;  // offset: 0xc38
    slim_int fMaxStayTime;  // offset: 0xc40
    TPageDepotScriptEngine_InitializeProc fInitialize;  // offset: 0xc48
    TPageDepotScriptEngine_SetNavigatorAttrProc fSetNavigatorAttr;  // offset: 0xc50
    TPageDepotScriptEngine_NotifyFinalizeProc fNotifyFinalize;  // offset: 0xc58
    TPageDepotScriptEngine_FinalizeProc fFinalize;  // offset: 0xc60
    TPageDepotScriptEngine_NotifyDeletePaneProc fNotifyDeletePane;  // offset: 0xc68
    TPageDepotScriptEngine_QueryDeleteNodeProc fQueryDeleteNode;  // offset: 0xc70
    TPageDepotScriptEngine_NotifyMutationProc fNotifyMutation;  // offset: 0xc78
    TPageDepotScriptEngine_PreProgressProc fPreProgress;  // offset: 0xc80
    TPageDepotScriptEngine_PostProgressProc fPostProgress;  // offset: 0xc88
    TPageDepotScriptEngine_NewContextProc fNewContext;  // offset: 0xc90
    TPageDepotScriptEngine_StartThreadProc fStartThread;  // offset: 0xc98
    TPageDepotScriptEngine_ParseUserScriptProc fParseUserScript;  // offset: 0xca0
    TPageDepotScriptEngine_ProgressProc fProgress;  // offset: 0xca8
    TPageDepotScriptEngine_ThreadProgressProc fThreadProgress;  // offset: 0xcb0
    TPageDepotScriptEngine_StopThreadProc fStopThread;  // offset: 0xcb8
    TPageDepotScriptEngine_DeleteContextProc fDeleteContext;  // offset: 0xcc0
    TPageDepotScriptEngine_NewEventObjProc fNewEventObj;  // offset: 0xcc8
    TPageDepotScriptEngine_DeleteEventObjProc fDeleteEventObj;  // offset: 0xcd0
    TPageDepotScriptEngine_StartEventThreadProc fStartEventThread;  // offset: 0xcd8
    TPageDepotScriptEngine_StopEventThreadProc fStopEventThread;  // offset: 0xce0
    TPageDepotScriptEngine_IsThreadRunningProc fIsThreadRunning;  // offset: 0xce8
    TPageDepotScriptEngine_DeleteFuncObjProc fDeleteFuncObj;  // offset: 0xcf0
    TPageDepotScriptEngine_AbortProc fAbort;  // offset: 0xcf8
};

struct TPageDepotScriptEngine_
{
public:
    TPageDepotScriptEngineClass* fClass;  // offset: 0x0
    slim_opaque fContext;  // offset: 0x8
    TDOMBind fDOMBind;  // offset: 0x10
};

struct TPageDepot_
{
public:
    TDepotTree fTree;  // offset: 0x0
    TPageDepotClass* fClass;  // offset: 0x28
    slim_int fFlag;  // offset: 0x30
    slim_int fDepotFlag2;  // offset: 0x34
    TBrowserPane* fPane;  // offset: 0x38
    slim_pix fPageObjectList;  // offset: 0x40
    slim_pix fPageFontList;  // offset: 0x48
    slim_pix fPageInclusionList;  // offset: 0x50
    slim_pix fEventTargetList;  // offset: 0x58
    slim_pix fNamedMapList;  // offset: 0x60
    slim_pix fPageFormList;  // offset: 0x68
    slim_pix fPageEmbedList;  // offset: 0x70
    slim_pix fPageFrameList;  // offset: 0x78
    slim_pix fPageStandByList;  // offset: 0x80
    slim_pix fPageStyleTree;  // offset: 0x88
    slim_pix fUnchainPageStyleTree;  // offset: 0x90
    slim_pix fImageEntryList;  // offset: 0x98
    slim_pix fSelectedImageEntry;  // offset: 0xa0
    slim_pix fPageCanvasList;  // offset: 0xa8
    slim_pix fEventList;  // offset: 0xb0
    slim_pix fScriptList;  // offset: 0xb8
    slim_pix fPageTimerList;  // offset: 0xc0
    slim_pix fPageBlinkerList;  // offset: 0xc8
    slim_pix fPageMarqueeList;  // offset: 0xd0
    TCSSParser fCSSParser;  // offset: 0xd8
    TElementStyleClass fElementStyleClass;  // offset: 0x940
    slim_int fClientPullStart;  // offset: 0xa80
    slim_int fClientPullTime;  // offset: 0xa84
    TURLString fClientPullURL;  // offset: 0xa88
    slim_pix fHeadTabbableEventTarget;  // offset: 0xa90
    slim_pix fTailTabbableEventTarget;  // offset: 0xa98
    slim_pix fAltHeadTabbableEventTarget;  // offset: 0xaa0
    slim_pix fAltTailTabbableEventTarget;  // offset: 0xaa8
    slim_pix fIncrementalReflowPix;  // offset: 0xab0
    slim_int fTabIndexTargets;  // offset: 0xab8
    slim_pix fNotFoundImageIncl;  // offset: 0xac0
    slim_pix fCorruptImageIncl;  // offset: 0xac8
    slim_pix fLoadingImageIncl;  // offset: 0xad0
    TPageDepotScriptEngine fScriptEngine[1];  // offset: 0xad8
    TCSSStyleCascadeResolver fInlineStyleResolver;  // offset: 0xde0
    slim_pix fInlineStyleCachingOutlinePix;  // offset: 0xfd8
    slim_int fInlineStyleCachingSerialNo;  // offset: 0xfe0
    TInvokerInfo fInvokerInfo;  // offset: 0xfe8
    TInvokerInfo fPendInvokerInfo;  // offset: 0x1008
    slim_pix fDefaultPageFont;  // offset: 0x1028
    TAWSFont fDefaultAWSFont;  // offset: 0x1030
};

struct TPageImageDecoder_
{
public:
    slim_int fContentType;  // offset: 0x0
    TImageDecoderClass* fImageDecoderClass;  // offset: 0x8
};

struct TPageDepotClass_
{
public:
    TWWWPixelMapClassPool fWWWPixelMapClassPool;  // offset: 0x0
    TWWWImageClass fWWWImageClass;  // offset: 0x7e8
    TPageImageDecoder fImageDecoder[16];  // offset: 0x870
    TCSSParserClass fCSSParserClass;  // offset: 0x970
    TI18NConverterClass* fI18NConverterClass;  // offset: 0xa18
    slim_int fDecoders;  // offset: 0xa20
    slim_int fMaxImageDelayTime;  // offset: 0xa24
    slim_int fMinImageDelayTime;  // offset: 0xa28
    slim_int fMaxImageWidth;  // offset: 0xa2c
    slim_int fMaxImageHeight;  // offset: 0xa30
    slim_int fMaxPixelsPerImage;  // offset: 0xa34
    slim_int fMaxPixelsPerDecodedPixelMap;  // offset: 0xa38
    slim_int fMaxActiveDecoders;  // offset: 0xa3c
    slim_int fImageDecodeMaxStayTime;  // offset: 0xa40
    slim_int fActiveAnimeDecoders;  // offset: 0xa44
    slim_int fActiveDecoders;  // offset: 0xa48
    slim_int fFocusOutlineWidth[4];  // offset: 0xa4c
    slim_int fDefaultMediaType;  // offset: 0xa5c
    slim_int fFlag;  // offset: 0xa60
    TWWWImage fBuiltinImage[3];  // offset: 0xa68
    slim_int(*fHTTPSInclCallback)(TBrowserPane*, TURLString, TURLString);  // offset: 0xa80
    PageDepot_IsValidImageProc fIsValidImage;  // offset: 0xa88
    PageDepot_IsValidPluginImageProc fIsValidPluginImage;  // offset: 0xa90
    PageDepot_GetImageAltTextProc fGetImageAltText;  // offset: 0xa98
    PageDepot_NeedDrawingImageIconProc fNeedDrawingImageIcon;  // offset: 0xaa0
    PageDepot_PrepareNeighborEventTargetProc fPrepareNeighborEventTarget;  // offset: 0xaa8
    PageDepot_AutoSetFocusProc fAutoSetFocus;  // offset: 0xab0
    PageDepot_AutoClearFocusProc fAutoClearFocus;  // offset: 0xab8
    PageDepot_OpenInclusionProc fOpenInclusion;  // offset: 0xac0
    void(*fFinishEventHandlingCallback)(slim_opaque);  // offset: 0xac8
    slim_opaque fFinishEventHandlingCallbackAux;  // offset: 0xad0
    void(*fConvertToDOMKeyEventProc)(TBrowserPane*, TPageEvent*, slim_int*, slim_int*, slim_int*);  // offset: 0xad8
    slim_int fScriptEngines;  // offset: 0xae0
    TPageDepotScriptEngineClass* fScriptEngineTable[1];  // offset: 0xae8
    slim_bool fEnableScriptEngineTable[1];  // offset: 0xaf0
    slim_bool(*fStyleEqualProc)(TElementStyle*, TElementStyle*, TElementStyleClass*);  // offset: 0xaf8
    TElementStylePreference* fElementStylePref;  // offset: 0xb00
    slim_bool(*fCheckSpecialFileControlValueCallBack)(TPageDepot*, slim_char*, slim_int);  // offset: 0xb08
    slim_bool(*fPrepareSpecialFileQueryDataSetCallBack)(TPageDepot*, TPostData, TString, TString);  // offset: 0xb10
    slim_int(*fProcessStyleSheetsProc)(TPageDepot*, slim_int, slim_bool*);  // offset: 0xb18
    PageDepot_NotifyStartDocumentProc fNotifyStartDocumentProc;  // offset: 0xb20
    TString fDefaultAltInstance;  // offset: 0xb28
    slim_char* fDefaultAltCStr;  // offset: 0xb30
    slim_int fDefaultAltCharset;  // offset: 0xb38
};

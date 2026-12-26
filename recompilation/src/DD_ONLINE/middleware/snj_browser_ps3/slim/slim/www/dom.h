#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "../basis/coll_s.h"
#include "../js/jsobj.h"
#include "../js/jsobjobj.h"

// Forward declarations
struct TBrowserPane_;
struct TBrowser_;
struct TDOMAttrInfo_;
struct TDOMIFInfo_;
struct TDOMMethodInfo_;
struct THash_;
struct TJSCCodeInfo_;
struct TJSClass_;
struct TJSDelayCCodeObject_;
struct TJSObjectClass_;
struct TJSRegArray_;
union TJSValue_;
struct TNSPlugin_;
struct TPageDepotScriptEngine_;
struct TSpecList_;
struct TToken_;
struct TTree_;
struct TVarBag_;
struct iTFixedString_;
struct iTJSContext_;
struct iTJSObject_;
struct iTJSString_;
struct iTJSThread_;
struct iTString_;
struct slim_handle_;
struct slim_opaque_;
struct slim_pix_;
struct slim_split_ss_;

// Declarations
struct TDOMBindClass_;
struct TDOMBindExternalInterface_;
struct TDOMBind_;
struct TDOMModuleEntry_;
struct TDOMModules_;

// Type aliases from DWARF
using slim_opaque = slim_opaque_*;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using DOMBindExternal_AddFavoriteProc = void(*)(slim_opaque, slim_char*, slim_int, slim_char*, slim_int, slim_int);
using DOMBindExternal_NotifyDeleteProc = void(*)(slim_opaque);
using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using DOMBindExternal_NotifyNewProc = slim_int(*)(TBrowser*, TBrowserPane*, slim_opaque*);
using TDOMAttrInfo = TDOMAttrInfo_;
using TDOMModuleEntry = TDOMModuleEntry_;
using slim_bool = unsigned int;
using TJSThread = iTJSThread_* *;
using TDOMBind = TDOMBind_;
using TJSObject = iTJSObject_* *;
using TJSValue = TJSValue_;
using TDOMAttrProc = slim_bool(*)(TJSThread, TDOMBind*, TJSObject, slim_int, TDOMAttrInfo*, TJSValue*, slim_bool);
using slim_split_ss = slim_split_ss_;
using TDOMAttrFindProc = TDOMAttrInfo* (*)(TDOMModuleEntry*, slim_char*, slim_int, TDOMAttrProc*, slim_split_ss*);
using TDOMBindClass = TDOMBindClass_;
using TDOMBindExternalInterface = TDOMBindExternalInterface_;
using TDOMCheckIFProc = slim_bool(*)(slim_int*, slim_int);
using TToken = TToken_;
using TDOMCheckPolicyProc = slim_bool(*)(TJSThread, TJSObject, TToken*, slim_int);
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using TDOMCheckXHRPolicyProc = slim_bool(*)(TJSThread, TURLString);
using TDOMIFInfo = TDOMIFInfo_;
using TDOMMethodInfo = TDOMMethodInfo_;
using TJSCCodeInfo = TJSCCodeInfo_;
using TDOMMethodFindProc = TDOMMethodInfo* (*)(TDOMModuleEntry*, slim_char*, slim_int, TJSCCodeInfo* *, slim_split_ss*);
using TDOMModules = TDOMModules_;
using TDOMObjCustomNameProc = slim_char* (*)(TDOMBind*, TJSObject);
using TDOMObjCustomTypeofProc = slim_char* (*)(TDOMBind*, TJSObject, slim_int*);
using TDOMSpecialProc = slim_int(*)(TJSThread, TJSObject, TFixedString, TJSValue*);
using TVarBag = TVarBag_;
using TDOMVarBag = TVarBag;
using THash = THash_;
using TJSClass = TJSClass_;
using TJSContext = iTJSContext_* *;
using TJSDelayCCodeObject = TJSDelayCCodeObject_;
using TJSObjectClass = TJSObjectClass_;
using TJSRegArray = TJSRegArray_;
using TJSString = iTJSString_* *;
using TNSPlugin = TNSPlugin_;
using TPageDepotScriptEngine = TPageDepotScriptEngine_;
using TSpecList = TSpecList_;
using TString = iTString_* *;
using TTree = TTree_;
using slim_handle = slim_handle_*;
using slim_jsccode_precheck_proc = void(*)(TJSThread, TJSObject, TJSObject, TJSRegArray*, slim_opaque);
using slim_pix = slim_pix_*;

struct TDOMBindExternalInterface_
{
public:
    DOMBindExternal_NotifyNewProc fNotifyNewProc;  // offset: 0x0
    DOMBindExternal_NotifyDeleteProc fNotifyDeleteProc;  // offset: 0x8
    DOMBindExternal_AddFavoriteProc fAddFavoriteProc;  // offset: 0x10
};

struct TDOMBind_
{
public:
    slim_int fBindFlag;  // offset: 0x0
    TDOMVarBag fVarBag;  // offset: 0x8
    TDOMBindClass* fClass;  // offset: 0x28
    TJSClass* fScriptEngineClass;  // offset: 0x30
    TJSContext fScriptEngineContext;  // offset: 0x38
    TBrowserPane* fSelfPane;  // offset: 0x40
    TPageDepotScriptEngine* fPageDepotScriptEngine;  // offset: 0x48
    slim_pix fSelfWindowPix;  // offset: 0x50
    TJSString fEmptyDOMString;  // offset: 0x58
    TURLString fSOPURL;  // offset: 0x60
    TURLString fOriginalSOPURL;  // offset: 0x68
    slim_pix fLocalParamRoot;  // offset: 0x70
    slim_pix fProgressEntryList;  // offset: 0x78
    slim_pix fLastProgressEntryPix;  // offset: 0x80
    THash fHash;  // offset: 0x88
    slim_opaque fHashTable[67];  // offset: 0xd0
    TJSObject fXMLHttpReqProtoObj;  // offset: 0x2e8
    slim_handle fExtFuncsArray;  // offset: 0x2f0
};

struct TDOMModuleEntry_
{
public:
    TDOMMethodFindProc fMethodFind;  // offset: 0x0
    slim_jsccode_precheck_proc fPreCheck;  // offset: 0x8
    TDOMAttrFindProc fAttrFind;  // offset: 0x10
    TDOMCheckIFProc fCheckIF;  // offset: 0x18
    TDOMIFInfo* fInfo;  // offset: 0x20
    slim_int fItemSize;  // offset: 0x28
    slim_char* * fIFNameTable;  // offset: 0x30
    TJSCCodeInfo* fMethodProcTable;  // offset: 0x38
    TDOMAttrProc* fAttrProcTable;  // offset: 0x40
};

struct TDOMModules_
{
public:
    slim_int fModules;  // offset: 0x0
    TDOMModuleEntry fEntry[4];  // offset: 0x8
};

struct TDOMBindClass_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    TTree fClassTree;  // offset: 0x10
    slim_pix fWindowList;  // offset: 0x38
    TDOMModules fModules;  // offset: 0x40
    TNSPlugin* fPlugin;  // offset: 0x168
    TJSObjectClass fDOMObjClass;  // offset: 0x170
    TJSObjectClass fDOMNobindingClass;  // offset: 0x220
    TJSObjectClass fDOMRedirectClass;  // offset: 0x2d0
    TJSObjectClass fDOMRedirectMethodClass;  // offset: 0x380
    TJSObjectClass fDOMClassClass;  // offset: 0x430
    TJSObjectClass fDOMProtoClass;  // offset: 0x4e0
    TJSObjectClass fDOMDormantClass;  // offset: 0x590
    TJSObjectClass fDOMEventObjClass;  // offset: 0x640
    TJSDelayCCodeObject fDOMEventObj_MethodList[3];  // offset: 0x6f0
    TJSCCodeInfo fDOMParserProcInfo;  // offset: 0x798
    TJSCCodeInfo fXMLSerializerProcInfo;  // offset: 0x7b8
    TJSCCodeInfo fNewImageProcInfo;  // offset: 0x7d8
    TJSCCodeInfo fNewOptionProcInfo;  // offset: 0x7f8
    TJSObjectClass fDOMXMLHttpReqClass;  // offset: 0x818
    TJSDelayCCodeObject fXMLHttpReqObj_MethodList[6];  // offset: 0x8c8
    TJSCCodeInfo fXMLHttpRequestProcInfo;  // offset: 0xa18
    TJSObjectClass fNDCObjClass;  // offset: 0xa38
    TJSCCodeInfo fNDCMethodProcInfo;  // offset: 0xae8
    TSpecList fTimerList;  // offset: 0xb08
    slim_int fLastTick;  // offset: 0xb38
    slim_int fLastID;  // offset: 0xb3c
    TFixedString fUserAgent;  // offset: 0xb40
    TString fAppCodeName;  // offset: 0xb48
    TString fAppName;  // offset: 0xb50
    TString fAppVersion;  // offset: 0xb58
    TString fAppMinorVersion;  // offset: 0xb60
    TString fOSCPU;  // offset: 0xb68
    TString fCPUClass;  // offset: 0xb70
    TString fPlatform;  // offset: 0xb78
    TString fLanguage;  // offset: 0xb80
    TString fBrowserLanguage;  // offset: 0xb88
    TString fSystemLanguage;  // offset: 0xb90
    TString fUserLanguage;  // offset: 0xb98
    TString fVendor;  // offset: 0xba0
    TString fVendorSub;  // offset: 0xba8
    TString fProduct;  // offset: 0xbb0
    TString fProductSub;  // offset: 0xbb8
    TDOMSpecialProc fSpecialProc;  // offset: 0xbc0
    void(*fInitFinNotifyProc)(TDOMBind_*, slim_bool, slim_opaque);  // offset: 0xbc8
    slim_opaque fInitFinNotifyAux;  // offset: 0xbd0
    TDOMObjCustomNameProc fObjNameProc;  // offset: 0xbd8
    TDOMObjCustomTypeofProc fObjTypeofProc;  // offset: 0xbe0
    TDOMCheckPolicyProc fCheckPolicyProc;  // offset: 0xbe8
    TDOMCheckXHRPolicyProc fCheckXHRPolicyProc;  // offset: 0xbf0
    slim_bool(*fCheckOnLineProc)(TJSThread, TDOMBind_*, TJSObject);  // offset: 0xbf8
    slim_int(*fReadCookieProc)(TJSThread, TDOMBind_*, TJSObject, TString*);  // offset: 0xc00
    slim_int(*fReadReferrerProc)(TJSThread, TDOMBind_*, TJSObject, TURLString, TURLString*, slim_opaque);  // offset: 0xc08
    slim_opaque fReadReferrerAux;  // offset: 0xc10
    TDOMBindExternalInterface fExternalIF;  // offset: 0xc18
};

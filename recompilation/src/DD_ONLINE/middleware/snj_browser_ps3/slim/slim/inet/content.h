#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/base.h"
#include "../basis/coll.h"
#include "../basis/coll_s.h"

// Forward declarations
struct TContentDeterminerClass_;
struct TContentDeterminer_;
struct TDRMManager_;
struct TDRMMediaObject_;
struct TDRMUsageContext_;
struct THash_;
struct TI18NConverter_;
struct TMIMEInfoClass_;
struct TSpecList_;
struct TTree_;
struct TURLSchemeInfoClass_;
struct iTContentAuth_;
struct iTContentChannel_;
struct iTContentSpec_;
struct iTFixedString_;
struct iTMultiContent_;
struct iTPostData_;
struct iTString_;
struct slim_offlen_;
struct slim_opaque_;
struct slim_pix_;
struct slim_vhandle_;

// Declarations
struct TBinaryContentReader_;
struct TContentChannelClass_;
struct TContentChannelRecord_;
struct TContentClass_;
struct TContentReader_;
struct TContentRequest_;
struct TContentSpecFactory_;
struct TContentSpecList_;
struct TTextContentReader_;
struct iTContent_;

// Type aliases from DWARF
using slim_int = int;
using TContentReader = TContentReader_;
using ContentReader_ProgressProc = slim_int(*)(TContentReader*);
using TContent = iTContent_* *;
using slim_bool = unsigned int;
using slim_opaque = slim_opaque_*;
using ContentReader_ReadProc = slim_int(*)(TContent, void*, slim_int*, slim_int, slim_int, slim_bool, slim_opaque);
using ContentReader_RewindProc = slim_bool(*)(TContentReader*, slim_int);
using ContentReader_TidyProc = void(*)(TContentReader*);
using ContentReader_WriteProc = slim_bool(*)(TContentReader*, void*, slim_int);
using TContentSpecFactory = TContentSpecFactory_;
using TContentRequest = TContentRequest_;
using TContentSpec = iTContentSpec_* *;
using ContentSpecFactory_PrepareProc = slim_int(*)(TContentSpecFactory*, TContentRequest*, TContentSpec*);
using Content_NotifyProc = void(*)(TContentSpec, slim_int, slim_opaque);
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using Content_RestrictRefererProc = TURLString(*)(TContentClass_*, TURLString, TURLString, slim_int);
using TContentAuth = iTContentAuth_* *;
using TContentChannel = iTContentChannel_* *;
using TContentChannelClass = TContentChannelClass_;
using TContentChannelRecord = TContentChannelRecord_;
using TContentClass = TContentClass_;
using TContentDeterminer = TContentDeterminer_;
using TContentDeterminerClass = TContentDeterminerClass_;
using TContentSpecList = TContentSpecList_;
using TDRMManager = TDRMManager_;
using TDRMMediaObject = TDRMMediaObject_;
using TDRMUsageContext = TDRMUsageContext_;
using THash = THash_;
using TI18NConverter = TI18NConverter_;
using TMIMEInfoClass = TMIMEInfoClass_;
using TMultiContent = iTMultiContent_* *;
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using TSpecList = TSpecList_;
using TString = iTString_* *;
using TTree = TTree_;
using TURLSchemeInfoClass = TURLSchemeInfoClass_;
using slim_offlen = slim_offlen_;
using slim_pix = slim_pix_*;
using slim_vhandle = slim_vhandle_*;

struct TContentChannelClass_
{
public:
    TContentChannel(*fNewProc)(TContentChannelClass_*, TContentSpec, slim_int);  // offset: 0x0
    void(*fDeleteProc)(TContentChannel, TContentSpec);  // offset: 0x8
    slim_int(*fProgressProc)(TContentChannel, TContentSpec, slim_int*);  // offset: 0x10
    void(*fAbortProc)(TContentChannel, TContentSpec);  // offset: 0x18
    void(*fMakePersistentProc)(TContentChannel, slim_bool);  // offset: 0x20
    void(*fSetCachePinProc)(TContentChannel, slim_bool);  // offset: 0x28
    slim_int(*fDetermineRetrieverProc)(TContentChannelClass_*, TURLString, slim_int, TPostData, slim_int, slim_int, slim_int*);  // offset: 0x30
    void(*fSyncPersistentInfoProc)(TContentChannelClass_*);  // offset: 0x38
    TMIMEInfoClass* fMIMEInfoClass;  // offset: 0x40
    TURLSchemeInfoClass* fURLSchemeInfoClass;  // offset: 0x48
    slim_opaque fUserData;  // offset: 0x50
};

struct TContentChannelRecord_
{
public:
    slim_int fSchemeID;  // offset: 0x0
    TContentChannelClass* fContentChannelClass;  // offset: 0x8
};

struct TContentReader_
{
public:
    slim_int fFlag;  // offset: 0x0
    TContent fContent;  // offset: 0x8
    slim_int fOffset;  // offset: 0x10
    ContentReader_ProgressProc fProgress;  // offset: 0x18
    ContentReader_TidyProc fTidy;  // offset: 0x20
    ContentReader_ReadProc fRead;  // offset: 0x28
    ContentReader_WriteProc fWrite;  // offset: 0x30
    ContentReader_RewindProc fRewind;  // offset: 0x38
    slim_opaque fUserData;  // offset: 0x40
};

struct TContentRequest_
{
public:
    TContentClass* fClass;  // offset: 0x0
    slim_int fMethod;  // offset: 0x8
    slim_int fFlag;  // offset: 0xc
    TURLString fURL;  // offset: 0x10
    TString fFragment;  // offset: 0x18
    slim_int fURLCharSet;  // offset: 0x20
    slim_int fFragmentCharSet;  // offset: 0x24
    slim_int fSchemeID;  // offset: 0x28
    slim_offlen fSplit[9];  // offset: 0x2c
    TURLString fReferer;  // offset: 0x78
    TPostData fPostData;  // offset: 0x80
    TString fHTTPHeader;  // offset: 0x88
    slim_int fRequestTypeFlag;  // offset: 0x90
    TContent fRefererContent;  // offset: 0x98
    TContentAuth fPageAuth;  // offset: 0xa0
    TContentAuth fProxyAuth;  // offset: 0xa8
};

struct TContentSpecFactory_
{
public:
    TContentClass* fContentClass;  // offset: 0x0
    ContentSpecFactory_PrepareProc fPrepare;  // offset: 0x8
    slim_opaque fUserData;  // offset: 0x10
};

struct TContentSpecList_
{
public:
    TTree fList;  // offset: 0x0
    slim_pix fRootPix;  // offset: 0x28
    slim_pix fDoneSpecPix;  // offset: 0x30
    slim_int fHighPriorityItems;  // offset: 0x38
    THash fHash;  // offset: 0x40
    slim_opaque fTable[256];  // offset: 0x88
};

struct TTextContentReader_
{
public:
    TContentReader fBase;  // offset: 0x0
    TI18NConverter* fI18NConverter;  // offset: 0x48
    TContentDeterminer* fDeterminer;  // offset: 0x50
    slim_vhandle fTextBuffer;  // offset: 0x58
    slim_int fTextBufLength;  // offset: 0x60
    slim_int fConvSrcLength;  // offset: 0x64
    slim_int fWrittenLength;  // offset: 0x68
};

struct iTContent_
{
public:
    TContentSpec fContentSpec;  // offset: 0x0
    slim_int fRequestFlag;  // offset: 0x8
    TURLString fReferer;  // offset: 0x10
    slim_int fURLCharSet;  // offset: 0x18
    slim_int fRequestedMIMEType;  // offset: 0x1c
    TString fFragment;  // offset: 0x20
    slim_int fFragmentCharSet;  // offset: 0x28
    slim_int fForcedCharSet;  // offset: 0x2c
    slim_int fInstanceFlag;  // offset: 0x30
    TMultiContent fMultiContent;  // offset: 0x38
    slim_int fSafeDataLen;  // offset: 0x40
    slim_bool fSafeDataDone;  // offset: 0x44
    TDRMMediaObject* fMediaObject;  // offset: 0x48
    TDRMUsageContext* fUsageContext;  // offset: 0x50
};

struct TBinaryContentReader_
{
public:
    TContentReader fBase;  // offset: 0x0
};

struct TContentClass_
{
public:
    TContentChannelRecord fChannelTable[8];  // offset: 0x0
    TContentSpecList fContentSpecList;  // offset: 0x80
    slim_int fFlag;  // offset: 0x908
    slim_int fDefaultCacheMode;  // offset: 0x90c
    slim_int fL2CacheTiming;  // offset: 0x910
    slim_bool fDeferPersistent;  // offset: 0x914
    Content_NotifyProc fNotifyProc;  // offset: 0x918
    slim_opaque fAux;  // offset: 0x920
    TMIMEInfoClass* fMIMEInfoClass;  // offset: 0x928
    TURLSchemeInfoClass* fURLSchemeInfoClass;  // offset: 0x930
    TSpecList fSizeLimit;  // offset: 0x938
    slim_int fMaxRedirect;  // offset: 0x968
    slim_int fMaxPageAuth;  // offset: 0x96c
    slim_int fMaxProxyAuth;  // offset: 0x970
    slim_int fPersistentMaxStayTime;  // offset: 0x974
    TContentDeterminerClass* fDeterminerClass;  // offset: 0x978
    TContent fDummy;  // offset: 0x980
    TDRMManager* fDRMManager;  // offset: 0x988
    TContentSpecFactory* fContentSpecFactory;  // offset: 0x990
    Content_RestrictRefererProc fRestrictRefererProc;  // offset: 0x998
};

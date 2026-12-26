#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "../basis/coll_s.h"
#include "content.h"
#include "httpstrm.h"

// Forward declarations
struct TBag_;
struct TContentChannelClass_;
struct TContentClass_;
struct TContentCoreSpecInfo_;
struct THTTPAuthInfo_;
struct THTTPCacheKey_;
struct THTTPStreamClass_;
struct THash_;
struct TSpecList_;
struct iTFixedString_;
struct iTHTTPChannel_;
struct iTPostData_;
struct iTString_;
struct slim_opaque_;
struct slim_split_ss_;

// Declarations
struct THTTPCache_;
struct THTTPChannelClass_;
struct THTTPContentCache_;
struct THTTPL1Cache_;
struct THTTPL2Cache_;
struct THTTPRedirectURLCache_;

// Type aliases from DWARF
using slim_int = int;
using THTTPChannelClass = THTTPChannelClass_;
using HTTPChannel_CacheProgressProc = slim_int(*)(THTTPChannelClass*);
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using THTTPAuthInfo = THTTPAuthInfo_;
using slim_opaque = slim_opaque_*;
using HTTPChannel_FetchAuthInfoProc = slim_int(*)(TURLString, slim_int*, THTTPAuthInfo*, slim_opaque);
using slim_bool = unsigned int;
using THTTPCacheKey = THTTPCacheKey_;
using HTTPChannel_FindCacheProc = slim_bool(*)(THTTPChannelClass*, THTTPCacheKey*, slim_bool, slim_int*, slim_opaque*);
using TContentCoreSpecInfo = TContentCoreSpecInfo_;
using HTTPChannel_GetCoreSpecInfoProc = slim_bool(*)(THTTPChannelClass*, slim_int, slim_opaque, TContentCoreSpecInfo*);
using HTTPChannel_TidyCoreSpecInfoProc = void(*)(THTTPChannelClass*, slim_int, slim_opaque, TContentCoreSpecInfo*);
using TBag = TBag_;
using TContentChannelClass = TContentChannelClass_;
using TContentClass = TContentClass_;
using THTTPCache = THTTPCache_;
using iTHTTPChannel = iTHTTPChannel_;
using THTTPChannel = iTHTTPChannel* *;
using slim_split_ss = slim_split_ss_;
using THTTPChannel_AuthCallback = slim_int(*)(THTTPChannel, slim_int, slim_int, slim_split_ss*, slim_split_ss*, TURLString, TFixedString, slim_int, slim_opaque);
using THTTPChannel_CacheMaintenanceProc = void(*)(iTHTTPChannel*);
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using THTTPChannel_ConnectCallback = slim_int(*)(THTTPChannel, TURLString, slim_int, TPostData, slim_opaque);
using THTTPChannel_DeleteCacheProc = slim_int(*)(iTHTTPChannel*);
using THTTPChannel_HeaderReceivedCallback = slim_int(*)(iTHTTPChannel*, slim_int, slim_opaque);
using THTTPChannel_OnDeleteCallback = void(*)(THTTPChannel, slim_opaque);
using THTTPChannel_ReadCacheProc = slim_int(*)(iTHTTPChannel*, slim_bool, slim_bool);
using THTTPChannel_RedirectCallback = slim_int(*)(THTTPChannel, slim_int, slim_int, slim_int, TURLString, TURLString, slim_opaque);
using THTTPChannel_UseOrStickCacheProc = slim_bool(*)(iTHTTPChannel*, slim_int, slim_bool*);
using THTTPContentCache = THTTPContentCache_;
using THTTPL1Cache = THTTPL1Cache_;
using THTTPL2Cache = THTTPL2Cache_;
using THTTPRedirectURLCache = THTTPRedirectURLCache_;
using THTTPStreamClass = THTTPStreamClass_;
using THash = THash_;
using TSpecList = TSpecList_;
using TString = iTString_* *;
using slim_byte = unsigned char;
using slim_char = slim_byte;

struct THTTPCache_
{
public:
    TSpecList fList;  // offset: 0x0
    THash fHash;  // offset: 0x30
    slim_opaque fHashTable[256];  // offset: 0x78
    slim_int fLimitEntries;  // offset: 0x878
    slim_int fLimitTotalSize;  // offset: 0x87c
    slim_int fLimitContentSize;  // offset: 0x880
    slim_bool fStoreHeader;  // offset: 0x884
};

struct THTTPL1Cache_
{
public:
    THTTPCache fBase;  // offset: 0x0
    slim_int fTotalSize;  // offset: 0x888
    slim_int fTotalContentSize;  // offset: 0x88c
    slim_int fTotalStickedSize;  // offset: 0x890
    slim_int fTotalStickedContentSize;  // offset: 0x894
};

struct THTTPL2Cache_
{
public:
    THTTPCache fBase;  // offset: 0x0
    slim_int fRoundUpUnit;  // offset: 0x888
    slim_int fFileNameLength;  // offset: 0x88c
    TString fFatName;  // offset: 0x890
    TString fDirName;  // offset: 0x898
    TString fExtName;  // offset: 0x8a0
    slim_int fDirNameLen;  // offset: 0x8a8
    slim_char fDelimiter;  // offset: 0x8ac
    slim_byte fStart;  // offset: 0x8ad
    slim_byte fNeedSyncCacheInfo;  // offset: 0x8ae
    slim_byte fPadding;  // offset: 0x8af
    slim_int(*fFileOpenProc)(slim_char*, slim_int);  // offset: 0x8b0
    void(*fFileCloseProc)(slim_int);  // offset: 0x8b8
    slim_int(*fFileReadProc)(slim_int, void*, slim_int);  // offset: 0x8c0
    slim_int(*fFileWriteProc)(slim_int, void*, slim_int);  // offset: 0x8c8
    slim_int(*fFileDeleteProc)(slim_char*);  // offset: 0x8d0
    slim_int(*fFileDeleteAllProc)(THTTPL2Cache*);  // offset: 0x8d8
    slim_int fTotalEntrySize;  // offset: 0x8e0
    slim_int fTotalFileSize;  // offset: 0x8e4
    slim_int fTotalContentSize;  // offset: 0x8e8
    slim_int fTotalStickedFileSize;  // offset: 0x8ec
    slim_int fTotalStickedContentSize;  // offset: 0x8f0
};

struct THTTPRedirectURLCache_
{
public:
    TSpecList fList;  // offset: 0x0
    slim_int fLimits;  // offset: 0x30
    THash fHash;  // offset: 0x38
    slim_opaque fHashTable[256];  // offset: 0x80
};

struct THTTPContentCache_
{
public:
    THTTPL1Cache fL1CacheInfo;  // offset: 0x0
    THTTPL2Cache fL2CacheInfo;  // offset: 0x898
    TBag fBag;  // offset: 0x1190
    THash fHash;  // offset: 0x11b0
    slim_opaque fHashTable[256];  // offset: 0x11f8
    THTTPRedirectURLCache fRedirectURLCache;  // offset: 0x19f8
};

struct THTTPChannelClass_
{
public:
    TContentChannelClass fBase;  // offset: 0x0
    TContentClass* fContentClass;  // offset: 0x58
    THTTPStreamClass fStreamClass;  // offset: 0x60
    THTTPContentCache fCache;  // offset: 0x3150
    slim_int fReadChunk;  // offset: 0x53c8
    slim_int fVersion;  // offset: 0x53cc
    TString fAuxHeader;  // offset: 0x53d0
    THTTPChannel_ConnectCallback fConnectCallback;  // offset: 0x53d8
    slim_opaque fConnectCallbackAux;  // offset: 0x53e0
    THTTPChannel_RedirectCallback fRedirectCallback;  // offset: 0x53e8
    slim_opaque fRedirectCallbackAux;  // offset: 0x53f0
    THTTPChannel_AuthCallback fAuthCallback;  // offset: 0x53f8
    slim_opaque fAuthCallbackAux;  // offset: 0x5400
    THTTPChannel_HeaderReceivedCallback fHeaderReceivedCallback;  // offset: 0x5408
    slim_opaque fHeaderReceivedCallbackAux;  // offset: 0x5410
    THTTPChannel_OnDeleteCallback fOnDeleteCallback;  // offset: 0x5418
    slim_opaque fOnDeleteCallbackArg;  // offset: 0x5420
    slim_int fSSLFlag;  // offset: 0x5428
    slim_int fFlag;  // offset: 0x542c
    slim_int fDefaultCacheExpirePeriod;  // offset: 0x5430
    slim_int fHTTPMaxStreams;  // offset: 0x5434
    slim_int fHTTPStreams;  // offset: 0x5438
    HTTPChannel_FindCacheProc fFindCacheProc;  // offset: 0x5440
    HTTPChannel_GetCoreSpecInfoProc fGetCoreSpecInfoProc;  // offset: 0x5448
    HTTPChannel_TidyCoreSpecInfoProc fTidyCoreSpecInfoProc;  // offset: 0x5450
    THTTPChannel_UseOrStickCacheProc fUseOrStickCacheProc;  // offset: 0x5458
    THTTPChannel_ReadCacheProc fReadCacheProc;  // offset: 0x5460
    THTTPChannel_DeleteCacheProc fDeleteCacheProc;  // offset: 0x5468
    THTTPChannel_CacheMaintenanceProc fCacheMaintenanceProc;  // offset: 0x5470
    HTTPChannel_CacheProgressProc fCacheProgressProc;  // offset: 0x5478
    HTTPChannel_FetchAuthInfoProc fFetchAuthInfoProc;  // offset: 0x5480
    slim_opaque fExternalAuthDB;  // offset: 0x5488
};

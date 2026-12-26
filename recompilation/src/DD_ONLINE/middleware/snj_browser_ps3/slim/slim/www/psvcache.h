#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "../basis/coll_s.h"
#include "pagesave.h"

// Forward declarations
struct TBrowserPageSaveInfoClass_;
struct TBrowserPageSaveInfo_;
struct TContentChannelClass_;
struct TContentClass_;
struct TContentCoreSpecInfo_;
struct THTTPCacheKey_;
struct THTTPChannelClass_;
struct THash_;
struct TTree_;
struct iTFixedString_;
struct iTHTTPChannel_;
struct iTPostData_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TPageSaveCacheHTTPCallbackTable_;
struct TPageSaveCache_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using THTTPChannelClass = THTTPChannelClass_;
using THTTPCacheKey = THTTPCacheKey_;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using HTTPChannel_FindCacheProc = slim_bool(*)(THTTPChannelClass*, THTTPCacheKey*, slim_bool, slim_int*, slim_opaque*);
using TContentCoreSpecInfo = TContentCoreSpecInfo_;
using HTTPChannel_GetCoreSpecInfoProc = slim_bool(*)(THTTPChannelClass*, slim_int, slim_opaque, TContentCoreSpecInfo*);
using HTTPChannel_TidyCoreSpecInfoProc = void(*)(THTTPChannelClass*, slim_int, slim_opaque, TContentCoreSpecInfo*);
using TBrowserPageSaveInfo = TBrowserPageSaveInfo_;
using TBrowserPageSaveInfoClass = TBrowserPageSaveInfoClass_;
using TContentClass = TContentClass_;
using TFixedString = iTFixedString_* *;
using iTHTTPChannel = iTHTTPChannel_;
using THTTPChannel_DeleteCacheProc = slim_int(*)(iTHTTPChannel*);
using THTTPChannel_ReadCacheProc = slim_int(*)(iTHTTPChannel*, slim_bool, slim_bool);
using THTTPChannel_UseOrStickCacheProc = slim_bool(*)(iTHTTPChannel*, slim_int, slim_bool*);
using THash = THash_;
using TPageSaveCacheHTTPCallbackTable = TPageSaveCacheHTTPCallbackTable_;
using iTPostData = iTPostData_;
using TPostData = iTPostData* *;
using TTree = TTree_;
using TURLString = TFixedString;
using slim_pix = slim_pix_*;

struct TPageSaveCacheHTTPCallbackTable_
{
public:
    slim_int(*fDetermineRetrieverProc)(TContentChannelClass_*, TURLString, slim_int, TPostData, slim_int, slim_int, slim_int*);  // offset: 0x0
    HTTPChannel_FindCacheProc fFindCacheProc;  // offset: 0x8
    HTTPChannel_GetCoreSpecInfoProc fGetCoreSpecInfoProc;  // offset: 0x10
    HTTPChannel_TidyCoreSpecInfoProc fTidyCoreSpecInfoProc;  // offset: 0x18
    THTTPChannel_UseOrStickCacheProc fUseOrStickCacheProc;  // offset: 0x20
    THTTPChannel_ReadCacheProc fReadCacheProc;  // offset: 0x28
    THTTPChannel_DeleteCacheProc fDeleteCacheProc;  // offset: 0x30
};

struct TPageSaveCache_
{
public:
    TTree fTree;  // offset: 0x0
    slim_pix fRoot;  // offset: 0x28
    THash fHash;  // offset: 0x30
    slim_opaque fHashTable[256];  // offset: 0x78
    TBrowserPageSaveInfoClass* fPageSaveInfoClass;  // offset: 0x878
    TBrowserPageSaveInfo fPageSaveInfo;  // offset: 0x880
    slim_int fMode;  // offset: 0x928
    TContentClass* fContentClass;  // offset: 0x930
    THTTPChannelClass* fHTTPChannelClass;  // offset: 0x938
    TPageSaveCacheHTTPCallbackTable fPSCCallbackTable;  // offset: 0x940
    TPageSaveCacheHTTPCallbackTable fDefaultCallbackTable;  // offset: 0x978
    slim_int(*fGetFileIdentifierProc)(TFixedString);  // offset: 0x9b0
    void(*fNotifyFileIdentifierProc)(TFixedString, slim_int);  // offset: 0x9b8
    slim_pix fPrevItemPix;  // offset: 0x9c0
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/clib.h"
#include "../inet/mulcont.h"

// Forward declarations
struct TBrowserPageSaveItem_;
struct TBrowserPane_;
struct TContentRequest_;
struct TDataArena_;
struct TMIMEInfoClass_;
struct TMultiContentClass_;
struct TMultiContentReviverClass_;
struct TURLSchemeInfoClass_;
struct iTContent_;
struct iTFixedString_;
struct iTPageSaveContent_;
struct slim_opaque_;
struct slim_pix_;
struct slim_time_;

// Declarations
struct TAliasURLDict_;
struct TBrowserNormalPageSaveCookie_;
union TBrowserPageSaveCookie_;
struct TBrowserPageSaveInfoClass_;
struct TBrowserPageSaveInfo_;
struct TPageSaveContentClass_;
struct TPageSaveContentReviverClass_;
struct TPageSaveItemPosInfo_;
struct TPageSaveSerializeCtx_;
struct TSavedPageDataFeeder_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using TBrowserPageSaveInfo = TBrowserPageSaveInfo_;
using TContent = iTContent_* *;
using slim_int = int;
using BrowserPageSaveInfo_CheckContentProc = slim_bool(*)(TBrowserPageSaveInfo*, TContent, slim_int, slim_bool);
using TBrowserPane = TBrowserPane_;
using BrowserPageSaveInfo_DumpPaneProc = slim_int(*)(TBrowserPageSaveInfo*, TBrowserPane*, slim_int);
using BrowserPageSaveInfo_TidyProc = void(*)(TBrowserPageSaveInfo*);
using TSavedPageDataFeeder = TSavedPageDataFeeder_;
using slim_opaque = slim_opaque_*;
using TSavedPageDataID = slim_opaque;
using SavedPageDataFeeder_FeedProc = slim_int(*)(TSavedPageDataFeeder*, TSavedPageDataID, TBrowserPageSaveInfo*);
using SavedPageDataFeeder_IsThereProc = slim_bool(*)(TSavedPageDataFeeder*, TSavedPageDataID);
using TAliasURLDict = TAliasURLDict_;
using TBrowserMHTPageSaveCookie = slim_opaque;
using TBrowserNormalPageSaveCookie = TBrowserNormalPageSaveCookie_;
using TBrowserPageSaveCookie = TBrowserPageSaveCookie_;
using TBrowserPageSaveInfoClass = TBrowserPageSaveInfoClass_;
using TBrowserPageSaveItem = TBrowserPageSaveItem_;
using TContentRequest = TContentRequest_;
using TDataArena = TDataArena_;
using TFixedString = iTFixedString_* *;
using TMIMEInfoClass = TMIMEInfoClass_;
using TMultiContentClass = TMultiContentClass_;
using TMultiContentReviverClass = TMultiContentReviverClass_;
using TPageSaveContentReviverClass = TPageSaveContentReviverClass_;
using TPageSaveItemPosInfo = TPageSaveItemPosInfo_;
using TPageSaveSerializeCtx = TPageSaveSerializeCtx_;
using TURLSchemeInfoClass = TURLSchemeInfoClass_;
using TURLString = TFixedString;
using iTPageSaveContent = iTPageSaveContent_;
using iTPageSaveContentAllowLoadFromExternalProc = slim_bool(*)(iTPageSaveContent*, TContentRequest*);
using slim_pix = slim_pix_*;
using slim_time = slim_time_;

struct TAliasURLDict_
{
public:
    TURLSchemeInfoClass* fURLSchemeInfoClass;  // offset: 0x0
    TDataArena* fArena;  // offset: 0x8
    slim_pix fRootPix;  // offset: 0x10
};

struct TBrowserNormalPageSaveCookie_
{
public:
    slim_int fRedirectURLLength;  // offset: 0x0
};

union TBrowserPageSaveCookie_
{
public:
    TBrowserNormalPageSaveCookie fNormal;  // offset: 0x0
    TBrowserMHTPageSaveCookie fMHT;  // offset: 0x0
};

struct TBrowserPageSaveInfoClass_
{
public:
    TURLSchemeInfoClass* fURLSchemeInfoClass;  // offset: 0x0
    TMIMEInfoClass* fMIMEInfoClass;  // offset: 0x8
    TDataArena* fArena;  // offset: 0x10
    BrowserPageSaveInfo_DumpPaneProc fDumpPane;  // offset: 0x18
    BrowserPageSaveInfo_TidyProc fTidy;  // offset: 0x20
    BrowserPageSaveInfo_CheckContentProc fCheckContent;  // offset: 0x28
};

struct TPageSaveContentReviverClass_
{
public:
    TMultiContentReviverClass fBase;  // offset: 0x0
};

struct TPageSaveItemPosInfo_
{
public:
    slim_int fStartPos;  // offset: 0x0
    slim_int fEndPos;  // offset: 0x4
};

struct TPageSaveSerializeCtx_
{
public:
    slim_int fFormat;  // offset: 0x0
    slim_int fTotalLen;  // offset: 0x4
    slim_int fPendingLen;  // offset: 0x8
    slim_int fCurItem;  // offset: 0xc
    slim_int fCurOff;  // offset: 0x10
    slim_int fCurState;  // offset: 0x14
    slim_int fCurPos;  // offset: 0x18
    slim_bool fDone;  // offset: 0x1c
    TPageSaveItemPosInfo fItemPosInfo;  // offset: 0x20
    TBrowserPageSaveCookie fCookie;  // offset: 0x28
    slim_int fSerializeType;  // offset: 0x30
};

struct TSavedPageDataFeeder_
{
public:
    slim_opaque fUserData;  // offset: 0x0
    SavedPageDataFeeder_IsThereProc fIsThere;  // offset: 0x8
    SavedPageDataFeeder_FeedProc fFeed;  // offset: 0x10
};

struct TBrowserPageSaveInfo_
{
public:
    TBrowserPageSaveInfoClass* fClass;  // offset: 0x0
    slim_bool fAllocated;  // offset: 0x8
    slim_bool fDoNotRealizeContent;  // offset: 0xc
    slim_time fTime;  // offset: 0x10
    slim_int fItems;  // offset: 0x18
    TBrowserPageSaveItem* fItem;  // offset: 0x20
    TAliasURLDict fAliasURLDict;  // offset: 0x28
    TFixedString fFileName;  // offset: 0x40
    TPageSaveSerializeCtx fCtx;  // offset: 0x48
    slim_int(*fNotifyItemProc)(TBrowserPageSaveInfo*, TBrowserPageSaveItem*);  // offset: 0x80
    slim_int(*fNotifyAliasProc)(TBrowserPageSaveInfo*, TURLString, TURLString, slim_int);  // offset: 0x88
    slim_bool(*fNotifyFileProc)(TBrowserPageSaveInfo*, TFixedString, TFixedString);  // offset: 0x90
    slim_opaque fNotificationReceiver;  // offset: 0x98
    slim_opaque fUserData;  // offset: 0xa0
};

struct TPageSaveContentClass_
{
public:
    TMultiContentClass fBase;  // offset: 0x0
    TPageSaveContentReviverClass fReviverClass;  // offset: 0x58
    TBrowserPageSaveInfoClass* fPageSaveInfoClass;  // offset: 0x80
    slim_int fDefaultFlag;  // offset: 0x88
    iTPageSaveContentAllowLoadFromExternalProc fAllowLoadFromExternalProc;  // offset: 0x90
};

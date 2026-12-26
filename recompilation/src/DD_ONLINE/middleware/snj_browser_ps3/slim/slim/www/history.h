#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll_s.h"

// Forward declarations
struct TBrowserPane_;
struct TBrowserWindow_;
struct TBrowser_;
struct TContentRequest_;
struct THistoryRequestInfo_;
struct TInvokerInfo_;
struct TVarBag_;
struct slim_pix_;

// Declarations
struct TBrowserHistoryClass_;
struct TBrowserHistory_;

// Type aliases from DWARF
using TBrowserHistory = TBrowserHistory_;
using TBrowserPane = TBrowserPane_;
using BrowserHistory_AddProc = void(*)(TBrowserHistory*, TBrowserPane*);
using slim_bool = unsigned int;
using slim_int = int;
using THistoryRequestInfo = THistoryRequestInfo_;
using TInvokerInfo = TInvokerInfo_;
using BrowserHistory_DoBackForwProc = slim_bool(*)(TBrowserHistory*, slim_int, slim_int, THistoryRequestInfo*, TInvokerInfo*);
using slim_pix = slim_pix_*;
using BrowserHistory_RemoveEntryProc = slim_pix(*)(TBrowserHistory*, slim_pix);
using TContentRequest = TContentRequest_;
using BrowserHistory_UpdateProc = void(*)(TBrowserHistory*, TBrowserPane*, TContentRequest*);
using TBrowser = TBrowser_;
using TBrowserHistoryClass = TBrowserHistoryClass_;
using TBrowserWindow = TBrowserWindow_;
using TVarBag = TVarBag_;

struct TBrowserHistoryClass_
{
public:
    slim_int fMaxEntries;  // offset: 0x0
    slim_int fMaxInputHistoryPerPage;  // offset: 0x4
    slim_int fCacheMode;  // offset: 0x8
    void(*fNotifyProc)(TBrowserHistory*, slim_int);  // offset: 0x10
    BrowserHistory_RemoveEntryProc fRemoveEntry;  // offset: 0x18
    BrowserHistory_DoBackForwProc fDoBackForw;  // offset: 0x20
    BrowserHistory_AddProc fAdd;  // offset: 0x28
    BrowserHistory_UpdateProc fUpdate;  // offset: 0x30
    slim_int fMaxMultiContents;  // offset: 0x38
};

struct TBrowserHistory_
{
public:
    TBrowserHistoryClass* fClass;  // offset: 0x0
    TBrowser* fBrowser;  // offset: 0x8
    TBrowserWindow* fBrowserWindow;  // offset: 0x10
    TVarBag fVarBag;  // offset: 0x18
    slim_pix fHeadEntry;  // offset: 0x38
    slim_pix fCurrentEntry;  // offset: 0x40
    slim_int fLength;  // offset: 0x48
    slim_int fFlag;  // offset: 0x4c
    slim_pix fRequestingEntry;  // offset: 0x50
    slim_int fRequestingEntryDiff;  // offset: 0x58
    slim_int fNumOfMultiContents;  // offset: 0x5c
    slim_pix fHeadMultiContentHolder;  // offset: 0x60
};

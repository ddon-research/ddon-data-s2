#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TBrowserTimerImpl_;
struct TBrowser_;
struct TDataArena_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TBrowserMain_;

// Type aliases from DWARF
using slim_int = int;
using TBrowserMain = TBrowserMain_;
using BrowserMain_PostProgressProc = slim_int(*)(TBrowserMain*);
using BrowserMain_PreProgressProc = slim_int(*)(TBrowserMain*);
using BrowserMain_RecoverMemoryProc = void(*)(TBrowserMain*, slim_int);
using TBrowser = TBrowser_;
using slim_opaque = slim_opaque_*;
using TBrowserTimer = slim_opaque;
using TBrowserTimerImpl = TBrowserTimerImpl_;
using TDataArena = TDataArena_;
using slim_pix = slim_pix_*;

struct TBrowserMain_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    TDataArena* fArena;  // offset: 0x8
    TBrowserTimerImpl* fTimerImpl;  // offset: 0x10
    slim_int fFlag;  // offset: 0x18
    TBrowserTimer fTimer;  // offset: 0x20
    slim_pix fDefaultHandler;  // offset: 0x28
    slim_opaque fUserData;  // offset: 0x30
    BrowserMain_RecoverMemoryProc fRecoverMemory;  // offset: 0x38
    BrowserMain_PreProgressProc fPreProgress;  // offset: 0x40
    BrowserMain_PostProgressProc fPostProgress;  // offset: 0x48
};

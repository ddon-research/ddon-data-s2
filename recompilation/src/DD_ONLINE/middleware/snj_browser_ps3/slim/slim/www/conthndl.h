#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TBrowser_;
struct TDataArena_;
struct TMIMEInfoClass_;
struct slim_pix_;

// Declarations
struct TContentHandlerClass_;

// Type aliases from DWARF
using TBrowser = TBrowser_;
using TDataArena = TDataArena_;
using TMIMEInfoClass = TMIMEInfoClass_;
using slim_pix = slim_pix_*;

struct TContentHandlerClass_
{
public:
    TMIMEInfoClass* fMIMEInfoClass;  // offset: 0x0
    TDataArena* fDataArena;  // offset: 0x8
    TBrowser* fBrowser;  // offset: 0x10
    slim_pix fTextRoot;  // offset: 0x18
    slim_pix fBinRoot;  // offset: 0x20
    slim_pix fHandlerRoot;  // offset: 0x28
    slim_pix fUnknownHolder;  // offset: 0x30
};

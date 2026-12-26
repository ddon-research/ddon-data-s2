#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TBrowser_;
struct TDataArena_;
struct slim_pix_;

// Declarations
struct THelperApp_;

// Type aliases from DWARF
using TBrowser = TBrowser_;
using TDataArena = TDataArena_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct THelperApp_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    TDataArena* fDataArena;  // offset: 0x10
    slim_pix fEntryList;  // offset: 0x18
};

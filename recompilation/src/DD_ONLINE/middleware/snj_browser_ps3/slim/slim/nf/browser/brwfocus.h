#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TBrowserPane_;
struct TBrowserWindow_;
struct TBrowser_;
struct slim_pix_;

// Declarations
struct TFocusHandler_;

// Type aliases from DWARF
using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using TBrowserWindow = TBrowserWindow_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TFocusHandler_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    slim_pix(*fCustomFocusHandlerProc)(TFocusHandler_*, TBrowserWindow*, slim_int, TBrowserPane* *);  // offset: 0x8
    slim_int fType;  // offset: 0x10
    slim_int fFlag;  // offset: 0x14
    slim_int fStateFlag;  // offset: 0x18
    slim_int fBasicScrollAmount[2];  // offset: 0x1c
    slim_int fBasicScrollUnit[2];  // offset: 0x24
    slim_int fAdjustScrollAmount[2];  // offset: 0x2c
    slim_int fAdjustScrollUnit[2];  // offset: 0x34
};

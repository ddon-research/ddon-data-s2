#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTStandardBrowser_;

// Declarations
struct iTTabSelectWnd_;

// Type aliases from DWARF
using slim_word = unsigned int;
using TColor = slim_word;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;

struct iTTabSelectWnd_
{
public:
    TStandardBrowser fBrowser;  // offset: 0x0
    TWnd fBorderWnd[4];  // offset: 0x8
    TWnd fPopupWnd;  // offset: 0x28
    slim_int fSkinID[4];  // offset: 0x30
    TWnd fOwner;  // offset: 0x40
    TColor fBorderColor;  // offset: 0x48
    slim_int fBorderSize[4];  // offset: 0x4c
};

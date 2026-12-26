#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTStandardBrowser_;

// Declarations
struct iTWebSearchDialog_;

// Type aliases from DWARF
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;

struct iTWebSearchDialog_
{
public:
    TStandardBrowser fStandardBrowser;  // offset: 0x0
    TWnd fWnd;  // offset: 0x8
    TWnd fEditWnd;  // offset: 0x10
};

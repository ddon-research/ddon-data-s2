#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTFixedString_;
struct iTStandardBrowser_;

// Declarations
struct iTTranslateDialog_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TURLString = TFixedString;
using slim_object = void*;
using TWnd = slim_object;

struct iTTranslateDialog_
{
public:
    TStandardBrowser fStandardBrowser;  // offset: 0x0
    TWnd fWnd;  // offset: 0x8
    TWnd fChoiceWnd;  // offset: 0x10
    TURLString fURL;  // offset: 0x18
};

#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTStandardBrowser_;

// Declarations
struct iTClientCertImportDialog_;

// Type aliases from DWARF
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_object = void*;
using TWnd = slim_object;

struct iTClientCertImportDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fPasswordDialog;  // offset: 0x8
    TWnd fFileNameText;  // offset: 0x10
    TWnd fPasswordText;  // offset: 0x18
    TStandardBrowser fStandardBrowser;  // offset: 0x20
};

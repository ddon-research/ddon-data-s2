#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTFixedString_;
struct iTStandardBrowser_;
struct iTURLHistoryDialog_;
struct iTURLHistory_;

// Declarations
struct iTEnterURLDialog_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTURLHistory = iTURLHistory_;
using TURLHistory = iTURLHistory* *;
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using TURLString = TFixedString;
using slim_object = void*;
using TWnd = slim_object;

struct iTEnterURLDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fEditWnd;  // offset: 0x8
    TURLString fURL;  // offset: 0x10
    TURLHistory fURLHistory;  // offset: 0x18
    TURLHistoryDialog fURLHistoryDialog;  // offset: 0x20
    TStandardBrowser fStandardBrowser;  // offset: 0x28
};

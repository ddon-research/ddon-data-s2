#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TDialogTemplate_;
struct TToolBarInfo_;
struct iTStandardBrowser_;

// Declarations
struct iTToolBar_;

// Type aliases from DWARF
using TDialogTemplate = TDialogTemplate_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TToolBarInfo = TToolBarInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;

struct iTToolBar_
{
public:
    TWnd fWnd;  // offset: 0x0
    TStandardBrowser fBrowser;  // offset: 0x8
    TWnd fLabel;  // offset: 0x10
    TWnd fLastFocusedItem;  // offset: 0x18
    TWnd fActionListener;  // offset: 0x20
    TToolBarInfo* fToolBarInfo;  // offset: 0x28
    TDialogTemplate* fDialogTemplate;  // offset: 0x30
    slim_bool fFirstShowing;  // offset: 0x38
};

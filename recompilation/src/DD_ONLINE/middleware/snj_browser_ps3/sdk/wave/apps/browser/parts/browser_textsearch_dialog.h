#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TTextSearchDialogInfo_;
struct iTStandardBrowser_;

// Declarations
struct iTTextSearchDialog_;

// Type aliases from DWARF
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TTextSearchDialogInfo = TTextSearchDialogInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;

struct iTTextSearchDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fTextField;  // offset: 0x8
    TWnd fMoveButton;  // offset: 0x10
    slim_int fCharSet;  // offset: 0x18
    slim_int fSearchFlag;  // offset: 0x1c
    slim_int fPosition;  // offset: 0x20
    TStandardBrowser fStandardBrowser;  // offset: 0x28
    TTextSearchDialogInfo* fInfo;  // offset: 0x30
    slim_int fPosX;  // offset: 0x38
    slim_int fTopPosY;  // offset: 0x3c
    slim_int fBottomPosY;  // offset: 0x40
};

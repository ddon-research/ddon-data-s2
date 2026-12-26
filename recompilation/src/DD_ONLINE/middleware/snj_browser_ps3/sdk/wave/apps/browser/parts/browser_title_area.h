#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/basis/coll.h"

// Forward declarations
struct TOpaqueList_;
struct TTitleAreaInfo_;
struct iTApplication_;
struct iTStandardBrowser_;

// Declarations
struct iTTitleArea_;

// Type aliases from DWARF
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TOpaqueList = TOpaqueList_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TTitleAreaInfo = TTitleAreaInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;

struct iTTitleArea_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fView;  // offset: 0x8
    TStandardBrowser fStandardBrowser;  // offset: 0x10
    TAppBrowser fAppBrowser;  // offset: 0x18
    TOpaqueList fTabButtonList;  // offset: 0x20
    TTitleAreaInfo* fTitleAreaInfo;  // offset: 0x50
    slim_int fTabNum;  // offset: 0x58
    slim_int fActiveTabIndex;  // offset: 0x5c
    slim_int fWidth;  // offset: 0x60
    slim_int fHeight;  // offset: 0x64
    slim_int fActiveTabWidth;  // offset: 0x68
    slim_int fNonactiveTabWidth;  // offset: 0x6c
    slim_bool fSelectMode;  // offset: 0x70
};

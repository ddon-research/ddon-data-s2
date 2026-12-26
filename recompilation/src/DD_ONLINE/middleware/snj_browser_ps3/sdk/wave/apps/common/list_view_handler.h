#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TLabelCompoMode_;
struct TListViewInfo_;
struct TWWWPixelMap_;
struct slim_opaque_;

// Declarations
struct iTListViewHandler_;

// Type aliases from DWARF
using TLabelCompoMode = TLabelCompoMode_;
using TListViewInfo = TListViewInfo_;
using TWWWPixelMap = TWWWPixelMap_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct iTListViewHandler_
{
public:
    TWnd fDialog;  // offset: 0x0
    TWnd fTableCompo;  // offset: 0x8
    TWnd fPrevPageButton;  // offset: 0x10
    TWnd fNextPageButton;  // offset: 0x18
    TWnd* fIndicatorArray;  // offset: 0x20
    TWWWPixelMap* fNumKeyNormalImageArray;  // offset: 0x28
    TWWWPixelMap* fNumKeySelectedImageArray;  // offset: 0x30
    TWWWPixelMap* fMenuNormalImage;  // offset: 0x38
    TWWWPixelMap* fMenuSelectedImage;  // offset: 0x40
    TListViewInfo* fListViewInfo;  // offset: 0x48
    TLabelCompoMode* fLabelCompoMode;  // offset: 0x50
    slim_int fCurrentPage;  // offset: 0x58
    slim_opaque fDataList;  // offset: 0x60
    slim_opaque fOwner;  // offset: 0x68
};

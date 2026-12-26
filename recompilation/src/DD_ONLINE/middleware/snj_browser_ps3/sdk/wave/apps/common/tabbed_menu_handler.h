#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TTabbedMenuInfo_;
struct TTabbedMenuPageImage_;
struct slim_opaque_;

// Declarations
struct iTTabbedMenuHandler_;

// Type aliases from DWARF
using TTabbedMenuInfo = TTabbedMenuInfo_;
using TTabbedMenuPageImage = TTabbedMenuPageImage_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct iTTabbedMenuHandler_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fButtonList;  // offset: 0x8
    TWnd fHelpArea;  // offset: 0x10
    TWnd* fTabButtonArray;  // offset: 0x18
    slim_int fPageNum;  // offset: 0x20
    slim_int fCurrentPage;  // offset: 0x24
    slim_int fCurrentItemOfCurrentPage;  // offset: 0x28
    slim_int fTextIndent;  // offset: 0x2c
    TTabbedMenuInfo* fMenuInfo;  // offset: 0x30
    TTabbedMenuPageImage* fImageDataArray;  // offset: 0x38
    slim_opaque fUserData;  // offset: 0x40
};

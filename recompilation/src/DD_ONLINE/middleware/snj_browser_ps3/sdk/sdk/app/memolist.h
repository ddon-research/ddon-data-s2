#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/basis/coll.h"

// Forward declarations
struct TSpecList_;

// Declarations
struct TPageMemoList_;

// Type aliases from DWARF
using TSpecList = TSpecList_;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;

struct TPageMemoList_
{
public:
    TSpecList fList;  // offset: 0x0
    slim_int fMaxCapacity;  // offset: 0x30
    slim_int fMaxTitleLen;  // offset: 0x34
    slim_int fMaxURLLen;  // offset: 0x38
    slim_int fMaxItems;  // offset: 0x3c
    slim_int fMaxSaveItem;  // offset: 0x40
    slim_char* fFileExt;  // offset: 0x48
};

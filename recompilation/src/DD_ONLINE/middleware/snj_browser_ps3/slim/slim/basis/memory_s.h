#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct slim_handle_;

// Declarations
struct TStdMemNode_;

// Type aliases from DWARF
using slim_handle = slim_handle_*;
using slim_int = int;

struct TStdMemNode_
{
public:
    slim_handle* fHandles;  // offset: 0x0
    slim_int fHandleSize;  // offset: 0x8
    slim_int fUsedPages;  // offset: 0xc
};

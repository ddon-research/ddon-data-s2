#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TDataArena_;
struct slim_pix_;

// Declarations
struct TMIMEInfoClass_;

// Type aliases from DWARF
using TDataArena = TDataArena_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TMIMEInfoClass_
{
public:
    TDataArena* fDataArena;  // offset: 0x0
    slim_pix fMIMETypeTree;  // offset: 0x8
    slim_pix fSuffixTree;  // offset: 0x10
    slim_pix fDefaultMIMETypePix;  // offset: 0x18
    slim_pix fAnonPrimaryTypePix;  // offset: 0x20
    slim_int fNextAllocID;  // offset: 0x28
};

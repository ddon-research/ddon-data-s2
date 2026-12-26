#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "coll.h"
#include "coll_s.h"

// Forward declarations
struct THash_;
struct TTree_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TCDATAEntityResolver_;

// Type aliases from DWARF
using THash = THash_;
using TTree = TTree_;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;

struct TCDATAEntityResolver_
{
public:
    TTree fTree;  // offset: 0x0
    slim_pix fRoot;  // offset: 0x28
    THash fHash;  // offset: 0x30
    slim_opaque fHashTable[16];  // offset: 0x78
};

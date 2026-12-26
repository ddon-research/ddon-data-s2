#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "coll_s.h"

// Forward declarations
struct TTree_;

// Declarations
struct TDataArena_;

// Type aliases from DWARF
using TTree = TTree_;

struct TDataArena_
{
public:
    TTree fArenaTree;  // offset: 0x0
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "content.h"

// Forward declarations
struct TContentChannelClass_;

// Declarations
struct TDatapChannelClass_;

// Type aliases from DWARF
using TContentChannelClass = TContentChannelClass_;

struct TDatapChannelClass_
{
public:
    TContentChannelClass fBase;  // offset: 0x0
};

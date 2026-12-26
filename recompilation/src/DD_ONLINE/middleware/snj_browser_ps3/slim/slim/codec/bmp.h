#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "codec.h"

// Forward declarations
struct TImageDecoderClass_;

// Declarations
struct TBMPDecoderClass_;

// Type aliases from DWARF
using TImageDecoderClass = TImageDecoderClass_;

struct TBMPDecoderClass_
{
public:
    TImageDecoderClass fBase;  // offset: 0x0
};

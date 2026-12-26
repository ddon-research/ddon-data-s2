#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "codec.h"

// Forward declarations
struct TImageDecoderClass_;

// Declarations
struct TIJGJPEGDecoderClass_;

// Type aliases from DWARF
using TImageDecoderClass = TImageDecoderClass_;
using slim_bool = unsigned int;
using slim_int = int;

struct TIJGJPEGDecoderClass_
{
public:
    TImageDecoderClass fBase;  // offset: 0x0
    slim_int fDecodePixmapType;  // offset: 0x30
    slim_int fDctMethod;  // offset: 0x34
    slim_bool fDoFancyUpsampling;  // offset: 0x38
};

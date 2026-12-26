#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "codec.h"

// Forward declarations
struct TImageDecoderClass_;

// Declarations
struct TGIFDecoderClass_;

// Type aliases from DWARF
using TImageDecoderClass = TImageDecoderClass_;
using slim_byte = unsigned char;
using slim_int = int;

struct TGIFDecoderClass_
{
public:
    TImageDecoderClass fBase;  // offset: 0x0
    slim_int fDelayTimeUnit;  // offset: 0x30
    slim_int fDefaultDelayTime;  // offset: 0x34
    slim_byte fBuffer[4096];  // offset: 0x38
};

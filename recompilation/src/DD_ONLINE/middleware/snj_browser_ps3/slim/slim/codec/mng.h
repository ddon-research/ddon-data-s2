#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "codec.h"

// Forward declarations
struct TIJGJPEGDecoderClass_;
struct TImageDecoderClass_;
struct TLIBPNGDecoderClass_;

// Declarations
struct TMNGDecoderClass_;

// Type aliases from DWARF
using TIJGJPEGDecoderClass = TIJGJPEGDecoderClass_;
using TImageDecoderClass = TImageDecoderClass_;
using TLIBPNGDecoderClass = TLIBPNGDecoderClass_;

struct TMNGDecoderClass_
{
public:
    TImageDecoderClass fBase;  // offset: 0x0
    TLIBPNGDecoderClass* fLIBPNGDecoderClass;  // offset: 0x30
    TIJGJPEGDecoderClass* fIJGJPEGDecoderClass;  // offset: 0x38
};

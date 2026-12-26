#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TGraphicsCaps_;

// Type aliases from DWARF
using slim_int = int;

struct TGraphicsCaps_
{
public:
    slim_int fFlag;  // offset: 0x0
    slim_int fWidth;  // offset: 0x4
    slim_int fHeight;  // offset: 0x8
    slim_int fBytesPerPixel;  // offset: 0xc
    slim_int fScanLineAlign;  // offset: 0x10
    slim_int fRowBytes;  // offset: 0x14
    void* fBuffer;  // offset: 0x18
    slim_int fCursorWidth;  // offset: 0x20
    slim_int fCursorHeight;  // offset: 0x24
};

#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct slim_handle_;
struct slim_opaque_;

// Declarations
struct TAnimationIconContext_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using slim_handle = slim_handle_*;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct TAnimationIconContext_
{
public:
    slim_int fFrameNum;  // offset: 0x0
    slim_int fCurrentFrameNum;  // offset: 0x4
    slim_handle* fPixelMapArray;  // offset: 0x8
    slim_opaque fUserData;  // offset: 0x10
    slim_int fTimerInterval;  // offset: 0x18
    slim_int fTickCount;  // offset: 0x1c
    slim_bool fPainted;  // offset: 0x20
};

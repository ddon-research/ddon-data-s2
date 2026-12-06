#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtMath.h"

// Forward declarations
struct MtFloat3;

// Declarations
namespace nChain { struct ColInfo; }

// Type aliases from DWARF
using f32 = float;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nChain {
    struct ColInfo
    {
    public:
        enum COLLISION_SHAPE
        {
            SHAPE_SPHERE = 0,
            SHAPE_CAPSULE = 1,
            SHAPE_AABB = 2,
            SHAPE_OBB = 3,
        };
        enum COLLISION_ATTRIBUTE
        {
            COL_ATTR_ATTACHED = 1,
        };
        enum
        {
            NO_REF_PAIRJOINT = 4095,
        };
    public:
        u32 attr;  // offset: 0x0
        u16 ref_joint_no;  // offset: 0x4
        u16 pair_joint_no;  // offset: 0x6
        u8 shape;  // offset: 0x8
        u8 reserve[3];  // offset: 0x9
        f32 reserve1;  // offset: 0xc
        MtFloat3 position;  // offset: 0x10
        u32 id;  // offset: 0x1c
        MtFloat3 extent;  // offset: 0x20
        f32 radius;  // offset: 0x2c
        MtFloat3 angle;  // offset: 0x30
        f32 reserve2;  // offset: 0x3c
    };
}  // namespace nChain

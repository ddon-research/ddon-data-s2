#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TVarLenBitFlag_;

// Type aliases from DWARF
using slim_byte = unsigned char;
using slim_int = int;

struct TVarLenBitFlag_
{
public:
    slim_int fLength;  // offset: 0x0
    slim_byte* fField;  // offset: 0x8
};

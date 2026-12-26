#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TCryptRandom_;

// Type aliases from DWARF
using slim_byte = unsigned char;
using slim_word = unsigned int;

struct TCryptRandom_
{
public:
    slim_word fBytesNeeded;  // offset: 0x0
    slim_byte fState[16];  // offset: 0x4
    slim_word fOutputAvailable;  // offset: 0x14
    slim_byte fOutput[16];  // offset: 0x18
};

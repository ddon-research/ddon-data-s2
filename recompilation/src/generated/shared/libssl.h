#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceSslData;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using size_t = _Sizet;

struct SceSslData
{
public:
    char* ptr;  // offset: 0x0
    size_t size;  // offset: 0x8
};

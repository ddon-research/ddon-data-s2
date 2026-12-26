#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TDecoDialupSelect_;

// Type aliases from DWARF
using slim_object = void*;
using TWnd = slim_object;

struct TDecoDialupSelect_
{
public:
    TWnd fDialog;  // offset: 0x0
    TWnd fChoice;  // offset: 0x8
};

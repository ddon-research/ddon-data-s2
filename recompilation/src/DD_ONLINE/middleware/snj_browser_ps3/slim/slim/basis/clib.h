#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct slim_time_;

// Type aliases from DWARF
using slim_int = int;

struct slim_time_
{
public:
    slim_int day;  // offset: 0x0
    slim_int msec;  // offset: 0x4
};

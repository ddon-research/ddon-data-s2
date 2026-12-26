#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceHttpNBEvent;

// Type aliases from DWARF
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;

struct SceHttpNBEvent
{
public:
    uint32_t events;  // offset: 0x0
    uint32_t eventDetail;  // offset: 0x4
    int id;  // offset: 0x8
    void* userArg;  // offset: 0x10
};

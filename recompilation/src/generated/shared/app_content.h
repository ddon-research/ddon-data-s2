#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceAppContentBootParam;
struct SceAppContentInitParam;
struct SceAppContentMountPoint;

// Type aliases from DWARF
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceAppContentBootAttribute = uint32_t;

struct SceAppContentBootParam
{
public:
    char reserved1[4];  // offset: 0x0
    SceAppContentBootAttribute attr;  // offset: 0x4
    char reserved2[32];  // offset: 0x8
};

struct SceAppContentInitParam
{
public:
    char reserved[32];  // offset: 0x0
};

struct SceAppContentMountPoint
{
public:
    char data[16];  // offset: 0x0
};

#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceVideoOutBufferAttribute;
struct SceVideoOutColorSettings;
struct SceVideoOutResolutionStatus;

// Type aliases from DWARF
using __int32_t = int;
using __uint32_t = unsigned int;
using __uint64_t = long unsigned int;
using int32_t = __int32_t;
using uint32_t = __uint32_t;
using uint64_t = __uint64_t;

struct SceVideoOutBufferAttribute
{
public:
    int32_t pixelFormat;  // offset: 0x0
    int32_t tilingMode;  // offset: 0x4
    int32_t aspectRatio;  // offset: 0x8
    uint32_t width;  // offset: 0xc
    uint32_t height;  // offset: 0x10
    uint32_t pitchInPixel;  // offset: 0x14
    uint32_t option;  // offset: 0x18
    uint32_t _reserved0;  // offset: 0x1c
    uint64_t _reserved1;  // offset: 0x20
};

struct SceVideoOutColorSettings
{
public:
    float gamma[3];  // offset: 0x0
    uint32_t option;  // offset: 0xc
};

struct SceVideoOutResolutionStatus
{
public:
    uint32_t fullWidth;  // offset: 0x0
    uint32_t fullHeight;  // offset: 0x4
    uint32_t paneWidth;  // offset: 0x8
    uint32_t paneHeight;  // offset: 0xc
    uint64_t refreshRate;  // offset: 0x10
    float screenSizeInInch;  // offset: 0x18
    uint32_t _reserved[4];  // offset: 0x1c
};

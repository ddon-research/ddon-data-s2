#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct SceNpClientId;
struct SceNpOnlineId;

// Declarations
struct SceNpAuthCreateAsyncRequestParameter;
struct SceNpAuthGetAuthorizationCodeParameter;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
using SceKernelCpumask = uint64_t;
using _Sizet = long unsigned int;
using __uint8_t = unsigned char;
using size_t = _Sizet;
using uint8_t = __uint8_t;

struct SceNpAuthCreateAsyncRequestParameter
{
public:
    size_t size;  // offset: 0x0
    SceKernelCpumask cpuAffinityMask;  // offset: 0x8
    int threadPriority;  // offset: 0x10
    uint8_t padding[4];  // offset: 0x14
};

struct SceNpAuthGetAuthorizationCodeParameter
{
public:
    size_t size;  // offset: 0x0
    const SceNpOnlineId* pOnlineId;  // offset: 0x8
    const SceNpClientId* pClientId;  // offset: 0x10
    const char* pScope;  // offset: 0x18
};

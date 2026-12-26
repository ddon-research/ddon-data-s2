#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct SceNpCommunicationId;
struct SceNpCommunicationPassphrase;
struct SceNpId;

// Declarations
struct SceNpMatching2CreateContextParam;
struct SceNpMatching2InitializeParameter;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
using SceKernelCpumask = uint64_t;
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceNpServiceLabel = uint32_t;
using _Sizet = long unsigned int;
using __int32_t = int;
using __uint8_t = unsigned char;
using int32_t = __int32_t;
using size_t = _Sizet;
using uint8_t = __uint8_t;

struct SceNpMatching2CreateContextParam
{
public:
    const SceNpId* npId;  // offset: 0x0
    const SceNpCommunicationId* commId;  // offset: 0x8
    const SceNpCommunicationPassphrase* passPhrase;  // offset: 0x10
    SceNpServiceLabel serviceLabel;  // offset: 0x18
    size_t size;  // offset: 0x20
};

struct SceNpMatching2InitializeParameter
{
public:
    size_t poolSize;  // offset: 0x0
    SceKernelCpumask cpuAffinityMask;  // offset: 0x8
    int32_t threadPriority;  // offset: 0x10
    uint8_t padding[4];  // offset: 0x14
    size_t threadStackSize;  // offset: 0x18
    size_t size;  // offset: 0x20
};

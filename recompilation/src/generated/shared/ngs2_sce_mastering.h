#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "ngs2_system.h"

// Forward declarations
struct SceNgs2RackOption;
struct SceNgs2VoiceParamHeader;

// Declarations
struct SceNgs2MasteringRackOption;
struct SceNgs2MasteringVoiceOutputParam;
struct SceNgs2MasteringVoiceSetupParam;

// Type aliases from DWARF
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;

struct SceNgs2MasteringRackOption
{
public:
    SceNgs2RackOption rackOption;  // offset: 0x0
    uint32_t maxChannels;  // offset: 0x80
    uint32_t numPeakMeterBlocks;  // offset: 0x84
};

struct SceNgs2MasteringVoiceOutputParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t outputId;  // offset: 0x8
    uint32_t reserved;  // offset: 0xc
};

struct SceNgs2MasteringVoiceSetupParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t numInputChannels;  // offset: 0x8
    uint32_t flags;  // offset: 0xc
};

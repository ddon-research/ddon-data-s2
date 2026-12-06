#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "ngs2_system.h"

// Forward declarations
struct SceNgs2RackOption;
struct SceNgs2VoiceState;

// Declarations
struct SceNgs2SamplerRackOption;
struct SceNgs2SamplerVoiceState;

// Type aliases from DWARF
using __uint32_t = unsigned int;
using __uint64_t = long unsigned int;
using uint32_t = __uint32_t;
using uint64_t = __uint64_t;

struct SceNgs2SamplerRackOption
{
public:
    SceNgs2RackOption rackOption;  // offset: 0x0
    uint32_t maxChannelWorks;  // offset: 0x80
    uint32_t maxCodecCaches;  // offset: 0x84
    uint32_t maxWaveformBlocks;  // offset: 0x88
    uint32_t maxEnvelopePoints;  // offset: 0x8c
    uint32_t maxFilters;  // offset: 0x90
    uint32_t maxAtrac9Decoders;  // offset: 0x94
    uint32_t maxAtrac9ChannelWorks;  // offset: 0x98
    uint32_t maxAjmAtrac9Decoders;  // offset: 0x9c
    uint32_t numPeakMeterBlocks;  // offset: 0xa0
};

struct SceNgs2SamplerVoiceState
{
public:
    SceNgs2VoiceState voiceState;  // offset: 0x0
    float envelopeHeight;  // offset: 0x4
    float peakHeight;  // offset: 0x8
    uint32_t reserved;  // offset: 0xc
    uint64_t numDecodedSamples;  // offset: 0x10
    uint64_t decodedDataSize;  // offset: 0x18
    uint64_t userData;  // offset: 0x20
    const void* waveformData;  // offset: 0x28
};

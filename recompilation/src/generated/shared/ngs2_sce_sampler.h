#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "ngs2_system.h"

// Forward declarations
struct SceNgs2RackOption;
struct SceNgs2UserFxProcessContext;
struct SceNgs2VoiceParamHeader;
struct SceNgs2VoiceState;
struct SceNgs2WaveformBlock;
struct SceNgs2WaveformFormat;

// Declarations
struct SceNgs2SamplerRackOption;
struct SceNgs2SamplerVoicePitchParam;
struct SceNgs2SamplerVoiceSetupParam;
struct SceNgs2SamplerVoiceState;
struct SceNgs2SamplerVoiceUserFxParam;
struct SceNgs2SamplerVoiceWaveformBlocksParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceNgs2UserFxProcessHandler = int32_t(*)(SceNgs2UserFxProcessContext*);
using __uint32_t = unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uint32_t = __uint32_t;
using uint64_t = __uint64_t;
using uintptr_t = __uintptr_t;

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

struct SceNgs2SamplerVoicePitchParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    float ratio;  // offset: 0x8
    uint32_t reserved;  // offset: 0xc
};

struct SceNgs2SamplerVoiceSetupParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    SceNgs2WaveformFormat format;  // offset: 0x8
    uint32_t flags;  // offset: 0x20
    uint32_t reserved;  // offset: 0x24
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

struct SceNgs2SamplerVoiceUserFxParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    SceNgs2UserFxProcessHandler handler;  // offset: 0x8
    uintptr_t userData0;  // offset: 0x10
    uintptr_t userData1;  // offset: 0x18
    uintptr_t userData2;  // offset: 0x20
};

struct SceNgs2SamplerVoiceWaveformBlocksParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    const void* data;  // offset: 0x8
    uint32_t flags;  // offset: 0x10
    uint32_t numBlocks;  // offset: 0x14
    const SceNgs2WaveformBlock* aBlock;  // offset: 0x18
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "ngs2_system.h"

// Forward declarations
struct SceNgs2RackOption;
struct SceNgs2UserFxProcessContext;
struct SceNgs2VoiceParamHeader;

// Declarations
struct SceNgs2SubmixerRackOption;
struct SceNgs2SubmixerVoiceSetupParam;
struct SceNgs2SubmixerVoiceUserFxParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceNgs2UserFxProcessHandler = int32_t(*)(SceNgs2UserFxProcessContext*);
using __uint32_t = unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uint32_t = __uint32_t;
using uintptr_t = __uintptr_t;

struct SceNgs2SubmixerRackOption
{
public:
    SceNgs2RackOption rackOption;  // offset: 0x0
    uint32_t maxChannels;  // offset: 0x80
    uint32_t maxEnvelopePoints;  // offset: 0x84
    uint32_t maxFilters;  // offset: 0x88
    uint32_t maxInputs;  // offset: 0x8c
    uint32_t numPeakMeterBlocks;  // offset: 0x90
};

struct SceNgs2SubmixerVoiceSetupParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t numIoChannels;  // offset: 0x8
    uint32_t flags;  // offset: 0xc
};

struct SceNgs2SubmixerVoiceUserFxParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    SceNgs2UserFxProcessHandler handler;  // offset: 0x8
    uintptr_t userData0;  // offset: 0x10
    uintptr_t userData1;  // offset: 0x18
    uintptr_t userData2;  // offset: 0x20
};

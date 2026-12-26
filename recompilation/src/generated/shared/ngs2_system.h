#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceNgs2BufferAllocator;
struct SceNgs2ContextBufferInfo;
struct SceNgs2RackOption;
struct SceNgs2RenderBufferInfo;
struct SceNgs2SystemOption;
struct SceNgs2UserFxProcessContext;
struct SceNgs2VoiceEventParam;
struct SceNgs2VoiceMatrixLevelsParam;
struct SceNgs2VoiceParamHeader;
struct SceNgs2VoicePatchParam;
struct SceNgs2VoicePortMatrixParam;
struct SceNgs2VoicePortVolumeParam;
struct SceNgs2VoiceState;
struct SceNgs2WaveformBlock;
struct SceNgs2WaveformFormat;
struct SceNgs2WaveformInfo;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceNgs2BufferAllocHandler = int32_t(*)(SceNgs2ContextBufferInfo*);
using SceNgs2BufferFreeHandler = int32_t(*)(SceNgs2ContextBufferInfo*);
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uintptr_t = __uintptr_t;
using SceNgs2Handle = uintptr_t;
using _Sizet = long unsigned int;
using __int16_t = short;
using __uint16_t = unsigned short;
using __uint32_t = unsigned int;
using int16_t = __int16_t;
using size_t = _Sizet;
using uint16_t = __uint16_t;
using uint32_t = __uint32_t;

struct SceNgs2BufferAllocator
{
public:
    SceNgs2BufferAllocHandler allocHandler;  // offset: 0x0
    SceNgs2BufferFreeHandler freeHandler;  // offset: 0x8
    uintptr_t userData;  // offset: 0x10
};

struct SceNgs2ContextBufferInfo
{
public:
    void* hostBuffer;  // offset: 0x0
    size_t hostBufferSize;  // offset: 0x8
    uintptr_t reserved[5];  // offset: 0x10
    uintptr_t userData;  // offset: 0x38
};

struct SceNgs2RackOption
{
public:
    size_t size;  // offset: 0x0
    char name[16];  // offset: 0x8
    uint32_t flags;  // offset: 0x18
    uint32_t maxGrainSamples;  // offset: 0x1c
    uint32_t maxVoices;  // offset: 0x20
    uint32_t maxInputDelayBlocks;  // offset: 0x24
    uint32_t maxMatrices;  // offset: 0x28
    uint32_t maxPorts;  // offset: 0x2c
    uint32_t aReserved[20];  // offset: 0x30
};

struct SceNgs2RenderBufferInfo
{
public:
    void* buffer;  // offset: 0x0
    size_t bufferSize;  // offset: 0x8
    uint32_t waveformType;  // offset: 0x10
    uint32_t numChannels;  // offset: 0x14
};

struct SceNgs2SystemOption
{
public:
    size_t size;  // offset: 0x0
    char name[16];  // offset: 0x8
    uint32_t flags;  // offset: 0x18
    uint32_t maxGrainSamples;  // offset: 0x1c
    uint32_t numGrainSamples;  // offset: 0x20
    uint32_t sampleRate;  // offset: 0x24
    uint32_t aReserved[6];  // offset: 0x28
};

struct SceNgs2UserFxProcessContext
{
public:
    float* * aChannelData;  // offset: 0x0
    uintptr_t userData0;  // offset: 0x8
    uintptr_t userData1;  // offset: 0x10
    uintptr_t userData2;  // offset: 0x18
    uint32_t flags;  // offset: 0x20
    uint32_t numChannels;  // offset: 0x24
    uint32_t numGrainSamples;  // offset: 0x28
    uint32_t sampleRate;  // offset: 0x2c
};

struct SceNgs2VoiceParamHeader
{
public:
    uint16_t size;  // offset: 0x0
    int16_t next;  // offset: 0x2
    uint32_t id;  // offset: 0x4
};

struct SceNgs2VoicePatchParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t port;  // offset: 0x8
    uint32_t destInputId;  // offset: 0xc
    SceNgs2Handle destHandle;  // offset: 0x10
};

struct SceNgs2VoicePortMatrixParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t port;  // offset: 0x8
    int32_t matrixId;  // offset: 0xc
};

struct SceNgs2VoicePortVolumeParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t port;  // offset: 0x8
    float level;  // offset: 0xc
};

struct SceNgs2VoiceState
{
public:
    uint32_t stateFlags;  // offset: 0x0
};

struct SceNgs2WaveformBlock
{
public:
    uint32_t dataOffset;  // offset: 0x0
    uint32_t dataSize;  // offset: 0x4
    uint32_t numRepeats;  // offset: 0x8
    uint32_t numSkipSamples;  // offset: 0xc
    uint32_t numSamples;  // offset: 0x10
    uint32_t reserved;  // offset: 0x14
    uintptr_t userData;  // offset: 0x18
};

struct SceNgs2WaveformFormat
{
public:
    uint32_t waveformType;  // offset: 0x0
    uint32_t numChannels;  // offset: 0x4
    uint32_t sampleRate;  // offset: 0x8
    uint32_t configData;  // offset: 0xc
    uint32_t frameOffset;  // offset: 0x10
    uint32_t frameMargin;  // offset: 0x14
};

struct SceNgs2WaveformInfo
{
public:
    SceNgs2WaveformFormat format;  // offset: 0x0
    uint32_t dataOffset;  // offset: 0x18
    uint32_t dataSize;  // offset: 0x1c
    uint32_t loopBeginPosition;  // offset: 0x20
    uint32_t loopEndPosition;  // offset: 0x24
    uint32_t numSamples;  // offset: 0x28
    uint32_t audioUnitSize;  // offset: 0x2c
    uint32_t numAudioUnitSamples;  // offset: 0x30
    uint32_t numAudioUnitPerFrame;  // offset: 0x34
    uint32_t audioFrameSize;  // offset: 0x38
    uint32_t numAudioFrameSamples;  // offset: 0x3c
    uint32_t numDelaySamples;  // offset: 0x40
    uint32_t numBlocks;  // offset: 0x44
    SceNgs2WaveformBlock aBlock[4];  // offset: 0x48
};

struct SceNgs2VoiceEventParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t eventId;  // offset: 0x8
};

struct SceNgs2VoiceMatrixLevelsParam
{
public:
    SceNgs2VoiceParamHeader header;  // offset: 0x0
    uint32_t matrixId;  // offset: 0x8
    uint32_t numLevels;  // offset: 0xc
    const float* aLevel;  // offset: 0x10
};

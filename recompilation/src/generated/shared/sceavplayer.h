#pragma once

#include <cstdint>
#include <cstddef>

enum SceAvPlayerAudioDecoderType
{
    SCE_AVPLAYER_AUDIO_DECODER_TYPE_DEFAULT = 0,
    SCE_AVPLAYER_AUDIO_DECODER_TYPE_RESERVED1 = 1,
    SCE_AVPLAYER_AUDIO_DECODER_TYPE_RESERVED2 = 2,
};

enum SceAvPlayerDebuglevels
{
    SCE_AVPLAYER_DBG_NONE = 0,
    SCE_AVPLAYER_DBG_INFO = 1,
    SCE_AVPLAYER_DBG_WARNINGS = 2,
    SCE_AVPLAYER_DBG_ALL = 3,
};

enum SceAvPlayerVideoDecoderType
{
    SCE_AVPLAYER_VIDEO_DECODER_TYPE_DEFAULT = 0,
    SCE_AVPLAYER_VIDEO_DECODER_TYPE_RESERVED1 = 1,
    SCE_AVPLAYER_VIDEO_DECODER_TYPE_SOFTWARE = 2,
    SCE_AVPLAYER_VIDEO_DECODER_TYPE_SOFTWARE2 = 3,
};

// Declarations
struct SceAvPlayerAudio;
struct SceAvPlayerDecoderInit;
struct SceAvPlayerEventReplacement;
struct SceAvPlayerFileReplacement;
struct SceAvPlayerFrameInfo;
struct SceAvPlayerInitData;
struct SceAvPlayerMemAllocator;
struct SceAvPlayerPostInitData;
union SceAvPlayerStreamDetails;
struct SceAvPlayerStreamInfo;
struct SceAvPlayerTextPosition;
struct SceAvPlayerTimedText;
struct SceAvPlayerVideo;

// Type aliases from DWARF
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceAvPlayerAllocate = void* (*)(void*, uint32_t, uint32_t);
using SceAvPlayerAllocateTexture = void* (*)(void*, uint32_t, uint32_t);
using SceAvPlayerCloseFile = int(*)(void*);
using SceAvPlayerDeallocate = void(*)(void*, void*);
using SceAvPlayerDeallocateTexture = void(*)(void*, void*);
using __int32_t = int;
using int32_t = __int32_t;
using SceAvPlayerEventCallback = void(*)(void*, int32_t, int32_t, void*);
using SceAvPlayerOpenFile = int(*)(void*, const char*);
using __uint8_t = unsigned char;
using uint8_t = __uint8_t;
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
using SceAvPlayerReadOffsetFile = int(*)(void*, uint8_t*, uint64_t, uint32_t);
using SceAvPlayerSizeFile = uint64_t(*)(void*);
using __uint16_t = unsigned short;
using uint16_t = __uint16_t;

struct SceAvPlayerAudio
{
public:
    uint16_t channelCount;  // offset: 0x0
    uint8_t reserved1[2];  // offset: 0x2
    uint32_t sampleRate;  // offset: 0x4
    uint32_t size;  // offset: 0x8
    uint8_t languageCode[4];  // offset: 0xc
};

struct SceAvPlayerDecoderInit
{
public:
    union
    {
    public:
        SceAvPlayerVideoDecoderType videoType;  // offset: 0x0
        SceAvPlayerAudioDecoderType audioType;  // offset: 0x0
        uint8_t reserved[4];  // offset: 0x0
    } decoderType;  // offset: 0x0
    union
    {
    public:
        struct
        {
        public:
            int32_t cpuAffinityMask;  // offset: 0x0
            int32_t cpuThreadPriority;  // offset: 0x4
            uint8_t decodePipelineDepth;  // offset: 0x8
            uint8_t computePipeId;  // offset: 0x9
            uint8_t computeQueueId;  // offset: 0xa
            uint8_t enableInterlaced;  // offset: 0xb
            uint8_t reserved[16];  // offset: 0xc
        } avcSw2;  // offset: 0x0
        uint8_t reserved[28];  // offset: 0x0
    } decoderParams;  // offset: 0x4
};

struct SceAvPlayerEventReplacement
{
public:
    void* objectPointer;  // offset: 0x0
    SceAvPlayerEventCallback eventCallback;  // offset: 0x8
};

struct SceAvPlayerFileReplacement
{
public:
    void* objectPointer;  // offset: 0x0
    SceAvPlayerOpenFile open;  // offset: 0x8
    SceAvPlayerCloseFile close;  // offset: 0x10
    SceAvPlayerReadOffsetFile readOffset;  // offset: 0x18
    SceAvPlayerSizeFile size;  // offset: 0x20
};

struct SceAvPlayerMemAllocator
{
public:
    void* objectPointer;  // offset: 0x0
    SceAvPlayerAllocate allocate;  // offset: 0x8
    SceAvPlayerDeallocate deallocate;  // offset: 0x10
    SceAvPlayerAllocateTexture allocateTexture;  // offset: 0x18
    SceAvPlayerDeallocateTexture deallocateTexture;  // offset: 0x20
};

struct SceAvPlayerPostInitData
{
public:
    uint32_t demuxVideoBufferSize;  // offset: 0x0
    SceAvPlayerDecoderInit videoDecoderInit;  // offset: 0x4
    SceAvPlayerDecoderInit audioDecoderInit;  // offset: 0x24
    uint8_t reserved[64];  // offset: 0x44
};

struct SceAvPlayerTextPosition
{
public:
    uint16_t top;  // offset: 0x0
    uint16_t left;  // offset: 0x2
    uint16_t bottom;  // offset: 0x4
    uint16_t right;  // offset: 0x6
};

struct SceAvPlayerTimedText
{
public:
    uint8_t languageCode[4];  // offset: 0x0
    uint16_t textSize;  // offset: 0x4
    uint16_t fontSize;  // offset: 0x6
    SceAvPlayerTextPosition position;  // offset: 0x8
};

struct SceAvPlayerVideo
{
public:
    uint32_t width;  // offset: 0x0
    uint32_t height;  // offset: 0x4
    float aspectRatio;  // offset: 0x8
    uint8_t languageCode[4];  // offset: 0xc
};

struct SceAvPlayerInitData
{
public:
    SceAvPlayerMemAllocator memoryReplacement;  // offset: 0x0
    SceAvPlayerFileReplacement fileReplacement;  // offset: 0x28
    SceAvPlayerEventReplacement eventReplacement;  // offset: 0x50
    SceAvPlayerDebuglevels debugLevel;  // offset: 0x60
    uint32_t basePriority;  // offset: 0x64
    int32_t numOutputVideoFrameBuffers;  // offset: 0x68
    bool autoStart;  // offset: 0x6c
    uint8_t reserved[3];  // offset: 0x6d
    const char* defaultLanguage;  // offset: 0x70
};

union SceAvPlayerStreamDetails
{
public:
    uint8_t reserved[16];  // offset: 0x0
    SceAvPlayerAudio audio;  // offset: 0x0
    SceAvPlayerVideo video;  // offset: 0x0
    SceAvPlayerTimedText subs;  // offset: 0x0
};

struct SceAvPlayerStreamInfo
{
public:
    uint32_t type;  // offset: 0x0
    uint8_t reserved[4];  // offset: 0x4
    SceAvPlayerStreamDetails details;  // offset: 0x8
    uint64_t duration;  // offset: 0x18
    uint64_t startTime;  // offset: 0x20
};

struct SceAvPlayerFrameInfo
{
public:
    uint8_t* pData;  // offset: 0x0
    uint8_t reserved[4];  // offset: 0x8
    uint64_t timeStamp;  // offset: 0x10
    SceAvPlayerStreamDetails details;  // offset: 0x18
};

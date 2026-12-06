#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "np_npid.h"

// Forward declarations
struct SceNpId;
struct SceNpPartyMemberVoiceInfo;

// Declarations
struct SceNpPartyEventHandlers;
struct SceNpPartyId;
struct SceNpPartyInitializeParam;
struct SceNpPartyJoinedInfo;
struct SceNpPartyMemberInfo;
struct SceNpPartyRoomLeftInfo;

// Type aliases from DWARF
using __uint8_t = unsigned char;
using uint8_t = __uint8_t;
using SceNpPartyBinaryMessageEvent = uint8_t;
using SceNpPartyBinaryMessageEventHandler = void(*)(SceNpPartyBinaryMessageEvent, const void*, void*);
using SceNpPartyGameSessionEvent = uint8_t;
using SceNpPartyGameSessionEventHandler = void(*)(SceNpPartyGameSessionEvent, const void*, void*);
using SceNpPartyMemberFlags = uint8_t;
using __uint16_t = unsigned short;
using uint16_t = __uint16_t;
using SceNpPartyRoomEventType = uint16_t;
using SceNpPartyRoomEventHandler = void(*)(SceNpPartyRoomEventType, const void*, void*);
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceNpPartyRoomLeftReason = uint32_t;
using SceNpPartyRoomMemberId = uint16_t;
using SceNpPartyVoiceEventHandler = void(*)(const SceNpPartyMemberVoiceInfo*, void*);

struct SceNpPartyEventHandlers
{
public:
    uint32_t sdkVersion;  // offset: 0x0
    uint32_t reserved;  // offset: 0x4
    SceNpPartyRoomEventHandler roomEventHandler;  // offset: 0x8
    SceNpPartyVoiceEventHandler voiceEventHandler;  // offset: 0x10
    SceNpPartyBinaryMessageEventHandler binaryMessageEventHandler;  // offset: 0x18
    SceNpPartyGameSessionEventHandler gameSessionEventHandler;  // offset: 0x20
};

struct SceNpPartyId
{
public:
    uint8_t id[16];  // offset: 0x0
};

struct SceNpPartyInitializeParam
{
public:
    uint32_t sdkVersion;  // offset: 0x0
};

struct SceNpPartyJoinedInfo
{
public:
    SceNpId members[8];  // offset: 0x0
    SceNpPartyRoomMemberId memberIds[8];  // offset: 0x120
    uint8_t memberNum;  // offset: 0x130
    bool privateParty;  // offset: 0x131
    uint8_t memberJoinedIndex;  // offset: 0x132
    uint8_t reserved;  // offset: 0x133
};

struct SceNpPartyMemberInfo
{
public:
    SceNpId npId;  // offset: 0x0
    SceNpPartyRoomMemberId memberId;  // offset: 0x24
    SceNpPartyMemberFlags memberFlags;  // offset: 0x26
    uint8_t reserved;  // offset: 0x27
    uint16_t reserved1;  // offset: 0x28
    uint8_t reserved2[128];  // offset: 0x2a
};

struct SceNpPartyRoomLeftInfo
{
public:
    SceNpPartyRoomMemberId memberId;  // offset: 0x0
    SceNpId npId;  // offset: 0x2
    uint8_t reserved[2];  // offset: 0x26
    SceNpPartyRoomLeftReason reason;  // offset: 0x28
};

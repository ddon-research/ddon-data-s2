#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "np_npid.h"

// Forward declarations
struct SceNpOnlineId;

enum SceNpGamePresenceStatus
{
    SCE_NP_GAME_PRESENCE_STATUS_OFFLINE = 0,
    SCE_NP_GAME_PRESENCE_STATUS_ONLINE = 1,
};

enum SceNpState
{
    SCE_NP_STATE_UNKNOWN = 0,
    SCE_NP_STATE_SIGNED_OUT = 1,
    SCE_NP_STATE_SIGNED_IN = 2,
};

// Declarations
struct SceNpAgeRestriction;
struct SceNpAuthorizationCode;
struct SceNpCheckPlusParameter;
struct SceNpCheckPlusResult;
struct SceNpClientId;
struct SceNpCommunicationId;
struct SceNpCommunicationPassphrase;
struct SceNpContentRestriction;
struct SceNpCountryCode;
struct SceNpCreateAsyncRequestParameter;
struct SceNpInvitationId;
struct SceNpNotifyPlusFeatureParameter;
struct SceNpParentalControlInfo;
struct SceNpPeerAddress;
struct SceNpSessionId;
struct SceNpSessionInvitationEventParam;
struct SceNpTitleId;
struct SceNpTitleSecret;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
using SceKernelCpumask = uint64_t;
using __int32_t = int;
using int32_t = __int32_t;
using SceNpPlatformType = int32_t;
using SceNpSessionInvitationEventFlag = int32_t;
using SceUserServiceUserId = int32_t;
using _Sizet = long unsigned int;
using __int8_t = signed char;
using __uint8_t = unsigned char;
using int8_t = __int8_t;
using size_t = _Sizet;
using uint8_t = __uint8_t;

struct SceNpAuthorizationCode
{
public:
    char code[129];  // offset: 0x0
    uint8_t padding[7];  // offset: 0x81
};

struct SceNpCheckPlusParameter
{
public:
    size_t size;  // offset: 0x0
    SceUserServiceUserId userId;  // offset: 0x8
    char padding[4];  // offset: 0xc
    uint64_t features;  // offset: 0x10
    uint8_t reserved[32];  // offset: 0x18
};

struct SceNpCheckPlusResult
{
public:
    bool authorized;  // offset: 0x0
    uint8_t reserved[32];  // offset: 0x1
};

struct SceNpClientId
{
public:
    char id[129];  // offset: 0x0
    uint8_t padding[7];  // offset: 0x81
};

struct SceNpCommunicationId
{
public:
    char data[9];  // offset: 0x0
    char term;  // offset: 0x9
    uint8_t num;  // offset: 0xa
    char dummy;  // offset: 0xb
};

struct SceNpCommunicationPassphrase
{
public:
    uint8_t data[128];  // offset: 0x0
};

struct SceNpContentRestriction
{
public:
    size_t size;  // offset: 0x0
    int8_t defaultAgeRestriction;  // offset: 0x8
    char padding[3];  // offset: 0x9
    int32_t ageRestrictionCount;  // offset: 0xc
    const SceNpAgeRestriction* ageRestriction;  // offset: 0x10
};

struct SceNpCountryCode
{
public:
    char data[2];  // offset: 0x0
    char term;  // offset: 0x2
    char padding[1];  // offset: 0x3
};

struct SceNpCreateAsyncRequestParameter
{
public:
    size_t size;  // offset: 0x0
    SceKernelCpumask cpuAffinityMask;  // offset: 0x8
    int threadPriority;  // offset: 0x10
    uint8_t padding[4];  // offset: 0x14
};

struct SceNpInvitationId
{
public:
    char data[60];  // offset: 0x0
    char term;  // offset: 0x3c
    char padding[3];  // offset: 0x3d
};

struct SceNpNotifyPlusFeatureParameter
{
public:
    size_t size;  // offset: 0x0
    SceUserServiceUserId userId;  // offset: 0x8
    char padding[4];  // offset: 0xc
    uint64_t features;  // offset: 0x10
    uint8_t reserved[32];  // offset: 0x18
};

struct SceNpParentalControlInfo
{
public:
    bool contentRestriction;  // offset: 0x0
    bool chatRestriction;  // offset: 0x1
    bool ugcRestriction;  // offset: 0x2
};

struct SceNpPeerAddress
{
public:
    SceNpOnlineId onlineId;  // offset: 0x0
    SceNpPlatformType platform;  // offset: 0x14
};

struct SceNpSessionId
{
public:
    char data[45];  // offset: 0x0
    char term;  // offset: 0x2d
    char padding[2];  // offset: 0x2e
};

struct SceNpSessionInvitationEventParam
{
public:
    SceNpSessionId sessionId;  // offset: 0x0
    SceNpInvitationId invitationId;  // offset: 0x30
    SceNpSessionInvitationEventFlag flag;  // offset: 0x70
    char padding[4];  // offset: 0x74
    SceNpOnlineId onlineId;  // offset: 0x78
    SceUserServiceUserId userId;  // offset: 0x8c
};

struct SceNpTitleId
{
public:
    char id[13];  // offset: 0x0
    uint8_t padding[3];  // offset: 0xd
};

struct SceNpTitleSecret
{
public:
    uint8_t data[128];  // offset: 0x0
};

struct SceNpAgeRestriction
{
public:
    SceNpCountryCode countryCode;  // offset: 0x0
    int8_t age;  // offset: 0x4
    uint8_t padding[3];  // offset: 0x5
};

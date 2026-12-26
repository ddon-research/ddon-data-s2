#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "np_npid.h"

// Forward declarations
struct SceNpOnlineId;

// Declarations
struct SceInvitationDialogAddressParam;
struct SceInvitationDialogOnlineIdList;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceInvitationDialogAddressType = int32_t;
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;

typedef union
{
public:
    struct
    {
    public:
        const SceNpOnlineId* onlineIds;  // offset: 0x0
        uint32_t onlineIdsCount;  // offset: 0x8
    } UserSelectDisableAddress;  // offset: 0x0
    struct
    {
    public:
        uint32_t onlineIdsMaxCount;  // offset: 0x0
    } UserSelectEnableAddress;  // offset: 0x0
} SceInvitationDialogAddressInfo;

struct SceInvitationDialogAddressParam
{
public:
    SceInvitationDialogAddressType addressType;  // offset: 0x0
    SceInvitationDialogAddressInfo addressInfo;  // offset: 0x8
};

struct SceInvitationDialogOnlineIdList
{
public:
    uint32_t count;  // offset: 0x0
    SceNpOnlineId onlineId[16];  // offset: 0x4
};

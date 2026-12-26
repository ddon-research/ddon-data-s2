#pragma once

#include <cstdint>
#include <cstddef>

enum SceUserServiceEventType
{
    SCE_USER_SERVICE_EVENT_TYPE_LOGIN = 0,
    SCE_USER_SERVICE_EVENT_TYPE_LOGOUT = 1,
};

enum SceUserServiceUserColor
{
    SCE_USER_SERVICE_USER_COLOR_BLUE = 0,
    SCE_USER_SERVICE_USER_COLOR_RED = 1,
    SCE_USER_SERVICE_USER_COLOR_GREEN = 2,
    SCE_USER_SERVICE_USER_COLOR_PINK = 3,
};

// Declarations
struct SceUserServiceEvent;
struct SceUserServiceLoginUserIdList;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceUserServiceUserId = int32_t;

struct SceUserServiceEvent
{
public:
    SceUserServiceEventType eventType;  // offset: 0x0
    SceUserServiceUserId userId;  // offset: 0x4
};

struct SceUserServiceLoginUserIdList
{
public:
    SceUserServiceUserId userId[4];  // offset: 0x0
};

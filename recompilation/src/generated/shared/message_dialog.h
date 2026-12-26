#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceMsgDialogProgressBarParam;
struct SceMsgDialogResult;
struct SceMsgDialogSystemMessageParam;
struct SceMsgDialogUserMessageParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceMsgDialogButtonId = int32_t;
using SceMsgDialogButtonType = int32_t;
using SceMsgDialogMode = int32_t;
using SceMsgDialogProgressBarType = int32_t;
using SceMsgDialogSystemMessageType = int32_t;

struct SceMsgDialogProgressBarParam
{
public:
    SceMsgDialogProgressBarType barType;  // offset: 0x0
    const char* msg;  // offset: 0x8
    char reserved[64];  // offset: 0x10
};

struct SceMsgDialogResult
{
public:
    SceMsgDialogMode mode;  // offset: 0x0
    int32_t result;  // offset: 0x4
    SceMsgDialogButtonId buttonId;  // offset: 0x8
    char reserved[32];  // offset: 0xc
};

struct SceMsgDialogSystemMessageParam
{
public:
    SceMsgDialogSystemMessageType sysMsgType;  // offset: 0x0
    char reserved[32];  // offset: 0x4
};

struct SceMsgDialogUserMessageParam
{
public:
    SceMsgDialogButtonType buttonType;  // offset: 0x0
    const char* msg;  // offset: 0x8
    char reserved[32];  // offset: 0x10
};

#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct SceSaveDataDirName;
struct SceSaveDataParam;
struct SceSaveDataTitleId;

// Declarations
struct SceSaveDataDialogAnimationParam;
struct SceSaveDataDialogCloseParam;
struct SceSaveDataDialogErrorCodeParam;
struct SceSaveDataDialogItems;
struct SceSaveDataDialogNewItem;
struct SceSaveDataDialogOptionParam;
struct SceSaveDataDialogProgressBarParam;
struct SceSaveDataDialogResult;
struct SceSaveDataDialogSystemMessageParam;
struct SceSaveDataDialogUserMessageParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceSaveDataDialogAnimation = int32_t;
using SceSaveDataDialogButtonId = int32_t;
using SceSaveDataDialogButtonType = int32_t;
using SceSaveDataDialogFocusPos = int32_t;
using SceSaveDataDialogItemStyle = int32_t;
using SceSaveDataDialogMode = int32_t;
using SceSaveDataDialogOptionBack = int32_t;
using SceSaveDataDialogProgressBarType = int32_t;
using SceSaveDataDialogProgressSystemMessageType = int32_t;
using SceSaveDataDialogSystemMessageType = int32_t;
using SceSaveDataDialogUserMessageType = int32_t;
using SceUserServiceUserId = int32_t;
using _Sizet = long unsigned int;
using __uint32_t = unsigned int;
using __uint64_t = long unsigned int;
using __uint8_t = unsigned char;
using size_t = _Sizet;
using uint32_t = __uint32_t;
using uint64_t = __uint64_t;
using uint8_t = __uint8_t;

struct SceSaveDataDialogAnimationParam
{
public:
    SceSaveDataDialogAnimation userOK;  // offset: 0x0
    SceSaveDataDialogAnimation userCancel;  // offset: 0x4
    uint8_t reserved[32];  // offset: 0x8
};

struct SceSaveDataDialogCloseParam
{
public:
    SceSaveDataDialogAnimation anim;  // offset: 0x0
    uint8_t reserved[32];  // offset: 0x4
};

struct SceSaveDataDialogErrorCodeParam
{
public:
    int32_t errorCode;  // offset: 0x0
    uint8_t reserved[32];  // offset: 0x4
};

struct SceSaveDataDialogItems
{
public:
    SceUserServiceUserId userId;  // offset: 0x0
    const SceSaveDataTitleId* titleId;  // offset: 0x8
    const SceSaveDataDirName* dirName;  // offset: 0x10
    uint32_t dirNameNum;  // offset: 0x18
    const SceSaveDataDialogNewItem* newItem;  // offset: 0x20
    SceSaveDataDialogFocusPos focusPos;  // offset: 0x28
    const SceSaveDataDirName* focusPosDirName;  // offset: 0x30
    SceSaveDataDialogItemStyle itemStyle;  // offset: 0x38
    uint8_t reserved[32];  // offset: 0x3c
};

struct SceSaveDataDialogNewItem
{
public:
    const char* title;  // offset: 0x0
    void* iconBuf;  // offset: 0x8
    size_t iconSize;  // offset: 0x10
    uint8_t reserved[32];  // offset: 0x18
};

struct SceSaveDataDialogOptionParam
{
public:
    SceSaveDataDialogOptionBack back;  // offset: 0x0
    uint8_t reserved[32];  // offset: 0x4
};

struct SceSaveDataDialogProgressBarParam
{
public:
    SceSaveDataDialogProgressBarType barType;  // offset: 0x0
    const char* msg;  // offset: 0x8
    SceSaveDataDialogProgressSystemMessageType sysMsgType;  // offset: 0x10
    uint8_t reserved[28];  // offset: 0x14
};

struct SceSaveDataDialogResult
{
public:
    SceSaveDataDialogMode mode;  // offset: 0x0
    int32_t result;  // offset: 0x4
    SceSaveDataDialogButtonId buttonId;  // offset: 0x8
    SceSaveDataDirName* dirName;  // offset: 0x10
    SceSaveDataParam* param;  // offset: 0x18
    void* userData;  // offset: 0x20
    uint8_t reserved[32];  // offset: 0x28
};

struct SceSaveDataDialogSystemMessageParam
{
public:
    SceSaveDataDialogSystemMessageType sysMsgType;  // offset: 0x0
    uint64_t value;  // offset: 0x8
    uint8_t reserved[32];  // offset: 0x10
};

struct SceSaveDataDialogUserMessageParam
{
public:
    SceSaveDataDialogButtonType buttonType;  // offset: 0x0
    SceSaveDataDialogUserMessageType msgType;  // offset: 0x4
    const char* msg;  // offset: 0x8
    uint8_t reserved[32];  // offset: 0x10
};

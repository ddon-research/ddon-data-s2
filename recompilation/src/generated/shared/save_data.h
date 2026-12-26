#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceSaveDataDelete;
struct SceSaveDataDirName;
struct SceSaveDataDirNameSearchCond;
struct SceSaveDataDirNameSearchResult;
struct SceSaveDataFingerprint;
struct SceSaveDataIcon;
struct SceSaveDataMount;
struct SceSaveDataMountPoint;
struct SceSaveDataMountResult;
struct SceSaveDataParam;
struct SceSaveDataSearchInfo;
struct SceSaveDataTitleId;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
using SceSaveDataBlocks = uint64_t;
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceSaveDataMountMode = uint32_t;
using SceSaveDataSortKey = uint32_t;
using SceSaveDataSortOrder = uint32_t;
using __int32_t = int;
using int32_t = __int32_t;
using SceUserServiceUserId = int32_t;
using _Sizet = long unsigned int;
using __uint8_t = unsigned char;
using size_t = _Sizet;
using time_t = long int;
using uint8_t = __uint8_t;

struct SceSaveDataDelete
{
public:
    SceUserServiceUserId userId;  // offset: 0x0
    const SceSaveDataTitleId* titleId;  // offset: 0x8
    const SceSaveDataDirName* dirName;  // offset: 0x10
    uint32_t progress;  // offset: 0x18
    uint8_t reserved[32];  // offset: 0x1c
};

struct SceSaveDataDirName
{
public:
    char data[32];  // offset: 0x0
};

struct SceSaveDataDirNameSearchCond
{
public:
    SceUserServiceUserId userId;  // offset: 0x0
    const SceSaveDataTitleId* titleId;  // offset: 0x8
    const SceSaveDataDirName* dirName;  // offset: 0x10
    SceSaveDataSortKey key;  // offset: 0x18
    SceSaveDataSortOrder order;  // offset: 0x1c
    uint8_t reserved[32];  // offset: 0x20
};

struct SceSaveDataDirNameSearchResult
{
public:
    uint32_t hitNum;  // offset: 0x0
    SceSaveDataDirName* dirNames;  // offset: 0x8
    uint32_t dirNamesNum;  // offset: 0x10
    uint32_t setNum;  // offset: 0x14
    SceSaveDataParam* params;  // offset: 0x18
    SceSaveDataSearchInfo* infos;  // offset: 0x20
    uint8_t reserved[12];  // offset: 0x28
};

struct SceSaveDataFingerprint
{
public:
    char data[65];  // offset: 0x0
    char padding[15];  // offset: 0x41
};

struct SceSaveDataIcon
{
public:
    void* buf;  // offset: 0x0
    size_t bufSize;  // offset: 0x8
    size_t dataSize;  // offset: 0x10
    uint8_t reserved[32];  // offset: 0x18
};

struct SceSaveDataMount
{
public:
    SceUserServiceUserId userId;  // offset: 0x0
    const SceSaveDataTitleId* titleId;  // offset: 0x8
    const SceSaveDataDirName* dirName;  // offset: 0x10
    const SceSaveDataFingerprint* fingerprint;  // offset: 0x18
    SceSaveDataBlocks blocks;  // offset: 0x20
    SceSaveDataMountMode mountMode;  // offset: 0x28
    uint8_t reserved[32];  // offset: 0x2c
};

struct SceSaveDataMountPoint
{
public:
    char data[16];  // offset: 0x0
};

struct SceSaveDataMountResult
{
public:
    SceSaveDataMountPoint mountPoint;  // offset: 0x0
    SceSaveDataBlocks requiredBlocks;  // offset: 0x10
    uint32_t progress;  // offset: 0x18
    uint8_t reserved[32];  // offset: 0x1c
};

struct SceSaveDataParam
{
public:
    char title[128];  // offset: 0x0
    char subTitle[128];  // offset: 0x80
    char detail[1024];  // offset: 0x100
    uint32_t userParam;  // offset: 0x500
    time_t mtime;  // offset: 0x508
    uint8_t reserved[32];  // offset: 0x510
};

struct SceSaveDataSearchInfo
{
public:
    SceSaveDataBlocks blocks;  // offset: 0x0
    SceSaveDataBlocks freeBlocks;  // offset: 0x8
    uint8_t reserved[32];  // offset: 0x10
};

struct SceSaveDataTitleId
{
public:
    char data[10];  // offset: 0x0
    char padding[6];  // offset: 0xa
};

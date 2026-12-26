#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceErrorDialogParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceUserServiceUserId = int32_t;

struct SceErrorDialogParam
{
public:
    int32_t size;  // offset: 0x0
    int32_t errorCode;  // offset: 0x4
    SceUserServiceUserId userId;  // offset: 0x8
    int32_t reserved;  // offset: 0xc
};

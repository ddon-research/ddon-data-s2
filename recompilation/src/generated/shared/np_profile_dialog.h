#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct SceNpProfileGriefReportParam;

// Type aliases from DWARF
using __int32_t = int;
using int32_t = __int32_t;
using SceNpProfileGriefReportItem = int32_t;
using __uint8_t = unsigned char;
using uint8_t = __uint8_t;

struct SceNpProfileGriefReportParam
{
public:
    SceNpProfileGriefReportItem reportItem;  // offset: 0x0
    uint8_t reserved[28];  // offset: 0x4
};

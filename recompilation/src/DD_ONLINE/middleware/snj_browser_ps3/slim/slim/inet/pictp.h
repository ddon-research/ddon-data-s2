#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "content.h"

// Forward declarations
struct TContentChannelClass_;
struct TPictgramInfo_;
struct iTFixedString_;

// Declarations
struct TPictpChannelClass_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using TPictgramInfo = TPictgramInfo_;
using PictpChannel_GetInfoProc = slim_bool(*)(TURLString, TPictgramInfo*);
using slim_int = int;
using PictpChannel_ReadProc = slim_int(*)(TPictgramInfo*, slim_int, void*, slim_int);
using TContentChannelClass = TContentChannelClass_;

struct TPictpChannelClass_
{
public:
    TContentChannelClass fBase;  // offset: 0x0
    PictpChannel_GetInfoProc fGetInfoProc;  // offset: 0x58
    PictpChannel_ReadProc fReadProc;  // offset: 0x60
};

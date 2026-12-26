#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/clib.h"
#include "../basis/coll.h"

// Forward declarations
struct TOpaqueList_;
struct slim_time_;

// Declarations
struct TJSExactTime_;
struct TJSOpaqueContainerList_;

// Type aliases from DWARF
using TOpaqueList = TOpaqueList_;
using slim_int = int;
using slim_time = slim_time_;

struct TJSExactTime_
{
public:
    slim_int fFlag;  // offset: 0x0
    slim_time fTime;  // offset: 0x4
    slim_int fTick;  // offset: 0xc
};

struct TJSOpaqueContainerList_
{
public:
    TOpaqueList fBase;  // offset: 0x0
};

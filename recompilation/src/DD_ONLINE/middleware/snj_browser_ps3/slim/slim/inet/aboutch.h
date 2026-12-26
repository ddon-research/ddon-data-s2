#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "content.h"

// Forward declarations
struct TContentChannelClass_;
struct iTAboutChannel_;
struct iTContentSpec_;
struct slim_opaque_;
struct slim_split_ss_;

// Declarations
struct TAboutChannelClass_;

// Type aliases from DWARF
using slim_int = int;
using iTAboutChannel = iTAboutChannel_;
using TContentSpec = iTContentSpec_* *;
using slim_split_ss = slim_split_ss_;
using slim_opaque = slim_opaque_*;
using AboutChannel_WriteContentProc = slim_int(*)(iTAboutChannel*, TContentSpec, slim_split_ss*, slim_opaque, slim_int*);
using TContentChannelClass = TContentChannelClass_;

struct TAboutChannelClass_
{
public:
    TContentChannelClass fBase;  // offset: 0x0
    AboutChannel_WriteContentProc fWriteContent;  // offset: 0x58
};

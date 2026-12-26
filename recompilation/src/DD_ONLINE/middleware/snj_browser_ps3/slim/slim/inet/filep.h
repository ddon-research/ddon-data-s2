#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "content.h"

// Forward declarations
struct TContentChannelClass_;
struct iTContentSpec_;
struct iTFilepChannel_;
struct iTFixedString_;

// Declarations
struct TFilepChannelClass_;

// Type aliases from DWARF
using TContentChannelClass = TContentChannelClass_;
using TContentSpec = iTContentSpec_* *;
using TFilepChannelClass = TFilepChannelClass_;
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using iTFilepChannel = iTFilepChannel_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;

struct TFilepChannelClass_
{
public:
    TContentChannelClass fBase;  // offset: 0x0
    slim_int fObjectSize;  // offset: 0x58
    slim_int fOpens;  // offset: 0x5c
    slim_int fReadChunk;  // offset: 0x60
    slim_int(*fFileOpenPeer)(slim_char*, slim_int);  // offset: 0x68
    void(*fFileClosePeer)(slim_int);  // offset: 0x70
    slim_int(*fFileReadPeer)(slim_int, void*, slim_int);  // offset: 0x78
    slim_bool(*fInit)(iTFilepChannel*, TFilepChannelClass*, TContentSpec, slim_int);  // offset: 0x80
    slim_int(*fDoOpen)(iTFilepChannel*, TContentSpec, TURLString);  // offset: 0x88
    slim_int(*fDoRead)(iTFilepChannel*, TContentSpec);  // offset: 0x90
    void(*fDoClose)(iTFilepChannel*);  // offset: 0x98
};

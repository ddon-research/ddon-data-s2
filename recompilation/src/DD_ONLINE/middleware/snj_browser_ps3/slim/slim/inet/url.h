#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TDataArena_;
struct slim_pix_;

// Declarations
struct TURLSchemeInfoClass_;

// Type aliases from DWARF
using TDataArena = TDataArena_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TURLSchemeInfoClass_
{
public:
    TDataArena* fDataArena;  // offset: 0x0
    slim_pix fSchemeInfoList;  // offset: 0x8
    slim_int fNextID;  // offset: 0x10
    slim_int fFlag;  // offset: 0x14
    slim_int fHTTPDefaultPort;  // offset: 0x18
    slim_int fHTTPSDefaultPort;  // offset: 0x1c
    slim_int fFilepCharSet;  // offset: 0x20
};

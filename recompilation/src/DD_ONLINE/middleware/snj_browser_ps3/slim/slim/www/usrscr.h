#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "xhrdoc.h"

// Forward declarations
struct TContentClass_;
struct TXHRDocument_;
struct iTContent_;
struct iTFixedString_;
struct slim_pix_;

// Declarations
struct TUserScriptManager_;

// Type aliases from DWARF
using TContent = iTContent_* *;
using TContentClass = TContentClass_;
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using TUserScriptManager = TUserScriptManager_;
using slim_int = int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using TUserScriptManager_OpenContentProc = slim_int(*)(TUserScriptManager*, TURLString, slim_char*, slim_int, slim_int, TContent*);
using TXHRDocument = TXHRDocument_;
using slim_pix = slim_pix_*;

struct TUserScriptManager_
{
public:
    slim_int fUserScriptFlag;  // offset: 0x0
    TXHRDocument fDocument;  // offset: 0x8
    TContentClass* fContentClass;  // offset: 0x16a0
    TUserScriptManager_OpenContentProc fOpenContentProc;  // offset: 0x16a8
    slim_pix fContentEntryList;  // offset: 0x16b0
};

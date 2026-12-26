#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../inet/mulcont.h"

// Forward declarations
struct TUserContentClass_;
struct iTFixedString_;

// Declarations
struct TViewerContentClass_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using TUserContentClass = TUserContentClass_;
using TViewerContentClass = TViewerContentClass_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using ViewerContent_CompareURLProc = slim_bool(*)(TViewerContentClass*, TURLString, slim_char*, slim_int);

struct TViewerContentClass_
{
public:
    TUserContentClass fBase;  // offset: 0x0
    ViewerContent_CompareURLProc fCompareURL;  // offset: 0x68
};

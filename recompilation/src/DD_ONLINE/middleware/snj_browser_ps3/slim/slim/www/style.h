#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "../basis/coll_s.h"

// Forward declarations
struct TCSSParser_;
struct TElementStylePreference_;
struct THash_;
struct TVarBag_;
struct slim_opaque_;

// Declarations
struct TElementStyleClass_;

// Type aliases from DWARF
using TCSSParser = TCSSParser_;
using TElementStylePreference = TElementStylePreference_;
using TVarBag = TVarBag_;
using TElementStyleVarBag = TVarBag;
using THash = THash_;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct TElementStyleClass_
{
public:
    TElementStyleVarBag fVarBag;  // offset: 0x0
    THash fHash;  // offset: 0x20
    slim_opaque fHashTable[23];  // offset: 0x68
    TCSSParser* fCSSParser;  // offset: 0x120
    TElementStylePreference* fPreference;  // offset: 0x128
    slim_bool(*fGetInitialStyleProc)(TElementStyleClass_*, slim_int, void*);  // offset: 0x130
    slim_int fFlag;  // offset: 0x138
};

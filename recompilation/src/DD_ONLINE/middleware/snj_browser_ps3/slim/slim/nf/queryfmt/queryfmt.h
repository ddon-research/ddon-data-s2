#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../basis/coll_s.h"

// Forward declarations
struct TTree_;
struct TURLSchemeInfoClass_;
struct iTFixedString_;
struct iTString_;
struct slim_pix_;

// Declarations
struct TQueryFormatIterator_;
struct TQueryFormatSite_;
struct TQueryFormatter_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TQueryFormatSite = TQueryFormatSite_;
using TQueryFormatter = TQueryFormatter_;
using TString = iTString_* *;
using TTree = TTree_;
using TURLSchemeInfoClass = TURLSchemeInfoClass_;
using TURLString = TFixedString;
using slim_bool = unsigned int;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TQueryFormatSite_
{
public:
    TString fName;  // offset: 0x0
    TURLString fUrl;  // offset: 0x8
    slim_int fQuerycharset;  // offset: 0x10
    slim_int fCharset;  // offset: 0x14
    slim_int fMethod;  // offset: 0x18
    slim_int fEnctype;  // offset: 0x1c
};

struct TQueryFormatter_
{
public:
    TTree fTree;  // offset: 0x0
    slim_pix fPix;  // offset: 0x28
    TURLSchemeInfoClass* fURLSchemeInfoClass;  // offset: 0x30
    slim_bool fActionFlag;  // offset: 0x38
    slim_bool fQueryFlag;  // offset: 0x3c
};

struct TQueryFormatIterator_
{
public:
    TQueryFormatSite fBase;  // offset: 0x0
    TQueryFormatter* fQfmt;  // offset: 0x20
    slim_pix fPix;  // offset: 0x28
};

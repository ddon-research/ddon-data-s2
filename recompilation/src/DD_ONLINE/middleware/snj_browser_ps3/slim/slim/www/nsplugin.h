#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll_s.h"

// Forward declarations
struct TBrowser_;
struct TTree_;
struct slim_opaque_;

// Declarations
struct TNSPluginTree_;
struct TNSPlugin_;

// Type aliases from DWARF
using TBrowser = TBrowser_;
using TNSPluginTree = TNSPluginTree_;
using TTree = TTree_;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_opaque = slim_opaque_*;

struct TNSPluginTree_
{
public:
    TTree fBase;  // offset: 0x0
};

struct TNSPlugin_
{
public:
    TNSPluginTree fTree;  // offset: 0x0
    slim_char* fUserAgent;  // offset: 0x28
    TBrowser* fBrowser;  // offset: 0x30
    slim_opaque fNPNFuncTable;  // offset: 0x38
    slim_opaque fNPNF3FuncTable;  // offset: 0x40
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "base.h"
#include "coll.h"
#include "coll_s.h"

// Forward declarations
struct TSpecArray_;
struct TTree_;
struct slim_split_ss_;

// Declarations
struct TREArray_;
struct TRegExpClass_;
struct TRegExpTree_;

// Type aliases from DWARF
using TREArray = TREArray_;
using TRegExpTree = TRegExpTree_;
using TSpecArray = TSpecArray_;
using TTree = TTree_;
using slim_int = int;
using slim_split_ss = slim_split_ss_;

struct TREArray_
{
public:
    TSpecArray fArray;  // offset: 0x0
    slim_int fItems;  // offset: 0x20
};

struct TRegExpTree_
{
public:
    TTree fBase;  // offset: 0x0
};

struct TRegExpClass_
{
public:
    TRegExpTree fTree;  // offset: 0x0
    TREArray fStack;  // offset: 0x28
    slim_split_ss fSSbuffer;  // offset: 0x50
};

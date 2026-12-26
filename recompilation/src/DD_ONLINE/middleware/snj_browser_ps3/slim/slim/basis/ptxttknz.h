#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "coll.h"
#include "reader.h"

// Forward declarations
struct TParallelTokenizerClass_;
struct TParallelTokenizer_;
struct TSpecList_;
struct TxxToken_;

// Declarations
struct TPTextTokenizerClass_;
struct TPTextTokenizer_;

// Type aliases from DWARF
using TParallelTokenizer = TParallelTokenizer_;
using TParallelTokenizerClass = TParallelTokenizerClass_;
using TSpecList = TSpecList_;
using TxxToken = TxxToken_;

struct TPTextTokenizerClass_
{
public:
    TParallelTokenizerClass fBase;  // offset: 0x0
    TSpecList fTokenizerClassList;  // offset: 0x40
};

struct TPTextTokenizer_
{
public:
    TParallelTokenizer fBase;  // offset: 0x0
    TxxToken fCurrentToken;  // offset: 0x70
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "reader.h"

// Forward declarations
struct TInetMsgTokenizer_;
struct TTokenizerClass_;
struct slim_split_ss_;

// Declarations
struct TInetMsgTokenizerClass_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using TInetMsgTokenizer = TInetMsgTokenizer_;
using slim_split_ss = slim_split_ss_;
using InetMsgTokenizer_FindBoundaryProc = slim_bool(*)(TInetMsgTokenizer*, slim_split_ss*, slim_split_ss*);
using TTokenizerClass = TTokenizerClass_;
using slim_int = int;

struct TInetMsgTokenizerClass_
{
public:
    TTokenizerClass fBase;  // offset: 0x0
    slim_int fDefaultSplitFlag;  // offset: 0x30
    InetMsgTokenizer_FindBoundaryProc fFindBoundary;  // offset: 0x38
};

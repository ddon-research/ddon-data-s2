#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "pagemake.h"
#include "parser.h"

// Forward declarations
struct TContentParserClass_;
struct TPageMakerClass_;

// Declarations
struct TPTextPageMakerClass_;
struct TPTextParserClass_;

// Type aliases from DWARF
using TContentParserClass = TContentParserClass_;
using TPageMakerClass = TPageMakerClass_;

struct TPTextPageMakerClass_
{
public:
    TPageMakerClass fBase;  // offset: 0x0
};

struct TPTextParserClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
};

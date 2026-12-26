#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/reader.h"

// Forward declarations
struct TTokenizerClass_;

// Declarations
struct TWBXMLTokenizerClass_;

// Type aliases from DWARF
using TTokenizerClass = TTokenizerClass_;

struct TWBXMLTokenizerClass_
{
public:
    TTokenizerClass fBase;  // offset: 0x0
};

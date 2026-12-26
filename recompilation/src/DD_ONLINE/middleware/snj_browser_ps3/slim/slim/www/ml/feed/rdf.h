#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../xmlparse.h"

// Forward declarations
struct TXMLContentParserClass_;

// Declarations
struct TRDFParserClass_;

// Type aliases from DWARF
using TXMLContentParserClass = TXMLContentParserClass_;

struct TRDFParserClass_
{
public:
    TXMLContentParserClass fBase;  // offset: 0x0
};

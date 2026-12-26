#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "xmlread.h"

// Forward declarations
struct TWBXMLTokenizerClass_;
struct TXMLReaderClass_;

// Declarations
struct TBinaryXMLReaderClass_;

// Type aliases from DWARF
using TWBXMLTokenizerClass = TWBXMLTokenizerClass_;
using TXMLReaderClass = TXMLReaderClass_;

struct TBinaryXMLReaderClass_
{
public:
    TXMLReaderClass fBase;  // offset: 0x0
    TWBXMLTokenizerClass* fTokenizerClass;  // offset: 0x70
};

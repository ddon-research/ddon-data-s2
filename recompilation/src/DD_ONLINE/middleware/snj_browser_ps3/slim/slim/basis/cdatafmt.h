#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "entityrslv.h"

// Forward declarations
struct TCDATAEntityResolver_;
struct TI18NConverterClass_;
struct slim_opaque_;

// Declarations
struct TCDATAFormatterClass_;
struct TCDATAFormatter_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using TCDATAFormatter = TCDATAFormatter_;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using CDATAFormatter_ParseReferenceProc = slim_bool(*)(TCDATAFormatter*, slim_char*, slim_int, slim_bool, slim_int*, slim_int);
using CDATAFormatter_ResolveReferenceProc = slim_int(*)(TCDATAFormatter*, slim_char*, slim_char*, slim_int, slim_bool, slim_int, slim_int);
using CDATAFormatter_SubstituteUnicodeProc = slim_bool(*)(slim_int, slim_int, slim_char* *, slim_int*);
using TCDATAEntityResolver = TCDATAEntityResolver_;
using TCDATAFormatterClass = TCDATAFormatterClass_;
using TI18NConverterClass = TI18NConverterClass_;
using slim_opaque = slim_opaque_*;

struct TCDATAFormatterClass_
{
public:
    TI18NConverterClass* fConvClass;  // offset: 0x0
    slim_int fDefaultFlags[11];  // offset: 0x8
    CDATAFormatter_SubstituteUnicodeProc fSubstituteUnicode;  // offset: 0x38
};

struct TCDATAFormatter_
{
public:
    TCDATAFormatterClass* fClass;  // offset: 0x0
    slim_int fFlags[11];  // offset: 0x8
    CDATAFormatter_ParseReferenceProc fParseReference;  // offset: 0x38
    CDATAFormatter_ResolveReferenceProc fResolveReference;  // offset: 0x40
    slim_bool fLastCharIsSpace;  // offset: 0x48
    slim_opaque fUserData;  // offset: 0x50
    TCDATAEntityResolver fEntityResolver;  // offset: 0x58
};

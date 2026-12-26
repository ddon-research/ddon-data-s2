#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "parser.h"

// Forward declarations
struct TContentParserClass_;
struct TContentParser_;
struct iTContent_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TViewerContentParserClass_;
struct TViewerContentParser_;

// Type aliases from DWARF
using TContent = iTContent_* *;
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;

struct TViewerContentParserClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
    slim_int fParserStoreSize;  // offset: 0xf8
    struct
    {
    public:
        slim_int fMIMEType;  // offset: 0x0
        TContentParserClass* fClass;  // offset: 0x8
    } fParserClassStore[8];  // offset: 0x100
};

struct TViewerContentParser_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x298
    TContentParserClass* fCurrentClass;  // offset: 0x2a0
    TContentParser* fParserStore;  // offset: 0x2a8
    slim_int fCurrentDataIndex;  // offset: 0x2b0
    slim_int fCurrentTextDataIndex;  // offset: 0x2b4
    TContent fCurrentContent;  // offset: 0x2b8
    slim_pix fDummyRoot;  // offset: 0x2c0
    slim_pix fCurrentDummyPix;  // offset: 0x2c8
    slim_opaque fUserData;  // offset: 0x2d0
};

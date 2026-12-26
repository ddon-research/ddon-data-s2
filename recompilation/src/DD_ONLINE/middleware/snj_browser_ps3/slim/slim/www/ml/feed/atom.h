#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../basis/coll_s.h"
#include "../../parser.h"
#include "../../../basis/reader.h"
#include "../../xmlparse.h"
#include "../../../basis/xxmltknz.h"

// Forward declarations
struct TCDATAFormatterClass_;
struct TContentParserClass_;
struct TContentParser_;
struct THTMLTokenizerClass_;
struct TTokenHandlerClass_;
struct TTreeTraverse_;
struct TXMLContentParserClass_;
struct slim_pix_;

// Declarations
struct TAtomParserClass_;
struct TAtomTransformerClass_;
struct TAtomTransformer_;
struct THTMLStripParserClass_;
struct THTMLStripTokenHandlerClass_;

// Type aliases from DWARF
using TCDATAFormatterClass = TCDATAFormatterClass_;
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TTreeTraverse = TTreeTraverse_;
using TDocTreeTraverse = TTreeTraverse;
using THTMLStripParserClass = THTMLStripParserClass_;
using THTMLStripTokenHandlerClass = THTMLStripTokenHandlerClass_;
using THTMLTokenizerClass = THTMLTokenizerClass_;
using TPageOutlineTraverse = TDocTreeTraverse;
using TTokenHandlerClass = TTokenHandlerClass_;
using TXMLContentParserClass = TXMLContentParserClass_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TAtomParserClass_
{
public:
    TXMLContentParserClass fBase;  // offset: 0x0
};

struct TAtomTransformer_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x298
    slim_int fAltLinkMedia;  // offset: 0x29c
    TPageOutlineTraverse fTrav;  // offset: 0x2a0
    slim_pix fDataPoolRootPix;  // offset: 0x2b0
    slim_pix fSrcHeadPix;  // offset: 0x2b8
    slim_pix fSrcCurItemPix;  // offset: 0x2c0
    slim_pix fDstHeadPix;  // offset: 0x2c8
    slim_pix fDstCurItemPix;  // offset: 0x2d0
    slim_int fCurItemType;  // offset: 0x2d8
    slim_pix fSkipDescendants;  // offset: 0x2e0
};

struct THTMLStripTokenHandlerClass_
{
public:
    TTokenHandlerClass fBase;  // offset: 0x0
    TCDATAFormatterClass* fCDATAFormatterClass;  // offset: 0x8
};

struct THTMLStripParserClass_
{
public:
    THTMLStripTokenHandlerClass fTokenHandlerClass;  // offset: 0x0
    THTMLTokenizerClass fTokenizerClass;  // offset: 0x10
};

struct TAtomTransformerClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
    THTMLStripParserClass fHTMLStripParserClass;  // offset: 0xf8
    slim_int fFlag;  // offset: 0x140
    slim_int fAltLinkMedia;  // offset: 0x144
};

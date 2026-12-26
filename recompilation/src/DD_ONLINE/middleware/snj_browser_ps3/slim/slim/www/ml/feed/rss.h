#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../basis/coll_s.h"
#include "../../parser.h"
#include "../../xmlparse.h"

// Forward declarations
struct TContentParserClass_;
struct TContentParser_;
struct TTreeTraverse_;
struct TXMLContentParserClass_;
struct slim_pix_;

// Declarations
struct TRSSParserClass_;
struct TRSSTransformerClass_;
struct TRSSTransformer_;

// Type aliases from DWARF
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TTreeTraverse = TTreeTraverse_;
using TDocTreeTraverse = TTreeTraverse;
using TPageOutlineTraverse = TDocTreeTraverse;
using TXMLContentParserClass = TXMLContentParserClass_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TRSSParserClass_
{
public:
    TXMLContentParserClass fBase;  // offset: 0x0
};

struct TRSSTransformerClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
    slim_int fAltLinkMedia;  // offset: 0xf8
};

struct TRSSTransformer_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x298
    slim_int fAltLinkMedia;  // offset: 0x29c
    TPageOutlineTraverse fTrav;  // offset: 0x2a0
    slim_pix fDataPoolRootPix;  // offset: 0x2b0
    slim_pix fSrcChannelPix;  // offset: 0x2b8
    slim_pix fSrcCurItemPix;  // offset: 0x2c0
    slim_pix fDstChannelPix;  // offset: 0x2c8
    slim_pix fDstCurItemPix;  // offset: 0x2d0
    slim_int fCurItemType;  // offset: 0x2d8
};

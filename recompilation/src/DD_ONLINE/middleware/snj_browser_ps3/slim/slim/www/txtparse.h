#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "parser.h"
#include "../basis/ptxttknz.h"
#include "../basis/reader.h"

// Forward declarations
struct TContentParserClass_;
struct TContentParser_;
struct TPTextTokenizerClass_;
struct TPTextTokenizer_;
struct TReaderInput_;
struct TReader_;
struct TSpecArray_;
struct TTokenHandlerClass_;
struct TTokenHandler_;
struct slim_pix_;

// Declarations
struct TPTextTokenHandlerClass_;
struct TPTextTokenHandler_;
struct TPlasticTextParserClass_;
struct TPlasticTextParser_;

// Type aliases from DWARF
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TPTextTokenHandler = TPTextTokenHandler_;
using TPTextTokenHandlerClass = TPTextTokenHandlerClass_;
using TPTextTokenizer = TPTextTokenizer_;
using TPTextTokenizerClass = TPTextTokenizerClass_;
using TReader = TReader_;
using TReaderInput = TReaderInput_;
using TSpecArray = TSpecArray_;
using TTokenHandler = TTokenHandler_;
using TTokenHandlerClass = TTokenHandlerClass_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TPTextTokenHandlerClass_
{
public:
    TTokenHandlerClass fBase;  // offset: 0x0
    TSpecArray fHandleTokenProcs;  // offset: 0x8
};

struct TPTextTokenHandler_
{
public:
    TTokenHandler fBase;  // offset: 0x0
};

struct TPlasticTextParserClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
    slim_int fMaxNumOfAnchor;  // offset: 0xf8
    TPTextTokenizerClass fTokenizerClass;  // offset: 0x100
    TPTextTokenHandlerClass fTokenHandlerClass;  // offset: 0x170
};

struct TPlasticTextParser_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x298
    slim_int fMaxNumOfAnchor;  // offset: 0x29c
    slim_int fNumOfAnchor;  // offset: 0x2a0
    TPTextTokenizer fTokenizer;  // offset: 0x2a8
    TPTextTokenHandler fTokenHandler;  // offset: 0x330
    TReader fReader;  // offset: 0x338
    TReaderInput fInput;  // offset: 0x350
    slim_pix fCurrentElementPix;  // offset: 0x380
};

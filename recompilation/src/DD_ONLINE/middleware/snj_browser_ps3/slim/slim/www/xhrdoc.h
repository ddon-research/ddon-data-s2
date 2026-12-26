#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "netdoc.h"
#include "xmlparse.h"

// Forward declarations
struct TNetDocChainClass_;
struct TNetDocChain_;
struct TNetDocClass_;
struct TNetDocEvaluator_;
struct TNetDocProcessorClass_;
struct TXMLContentParserClass_;
struct iTContent_;

// Declarations
struct TXHRDocumentClass_;
struct TXHRDocument_;
struct TXHRParserClass_;

// Type aliases from DWARF
using TContent = iTContent_* *;
using TNetDocChain = TNetDocChain_;
using TNetDocChainClass = TNetDocChainClass_;
using TNetDocClass = TNetDocClass_;
using TNetDocEvaluator = TNetDocEvaluator_;
using TNetDocProcessorClass = TNetDocProcessorClass_;
using TXHRDocumentClass = TXHRDocumentClass_;
using TXHRParserClass = TXHRParserClass_;
using TXMLContentParserClass = TXMLContentParserClass_;

struct TXHRParserClass_
{
public:
    TXMLContentParserClass fBase;  // offset: 0x0
};

struct TXHRDocumentClass_
{
public:
    TNetDocClass fNetDocClass;  // offset: 0x0
    TNetDocChainClass fNetDocChainClass;  // offset: 0x40
    TNetDocProcessorClass fNetDocProcessorClass;  // offset: 0x48
    TNetDocEvaluator fNetDocEvaluator;  // offset: 0x58
    TXHRParserClass fXHRParserClass;  // offset: 0x68
};

struct TXHRDocument_
{
public:
    TXHRDocumentClass fClass;  // offset: 0x0
    TContent fContent;  // offset: 0x240
    TNetDocChain fNetDocChain;  // offset: 0x248
};

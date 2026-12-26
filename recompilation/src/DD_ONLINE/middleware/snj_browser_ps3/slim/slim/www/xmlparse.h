#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "parser.h"
#include "../xml/xmlread.h"

// Forward declarations
struct TContentParserClass_;
struct TContentParser_;
struct TOutlineNameID_;
struct TTextXMLReaderClass_;
struct TTextXMLReader_;
struct TXMLContentHandlerClass_;
struct TXMLContentHandler_;
struct TXMLErrorHandlerClass_;
struct TXMLErrorHandler_;
struct TXMLLexicalHandlerClass_;
struct TXMLLexicalHandler_;
struct TXMLReaderInput_;
struct TXMLTokenizeModule_;
struct TxxMLSchema_;
struct TxxToken_;
struct slim_pix_;
struct slim_split_ss_;

// Declarations
struct TXMLContentParserClass_;
struct TXMLContentParser_;

// Type aliases from DWARF
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TOutlineNameID = TOutlineNameID_;
using TTextXMLReader = TTextXMLReader_;
using TTextXMLReaderClass = TTextXMLReaderClass_;
using TXMLContentHandler = TXMLContentHandler_;
using TXMLContentHandlerClass = TXMLContentHandlerClass_;
using TXMLContentParser = TXMLContentParser_;
using TXMLErrorHandler = TXMLErrorHandler_;
using TXMLErrorHandlerClass = TXMLErrorHandlerClass_;
using TXMLLexicalHandler = TXMLLexicalHandler_;
using TXMLLexicalHandlerClass = TXMLLexicalHandlerClass_;
using TXMLReaderInput = TXMLReaderInput_;
using TXMLTokenizeModule = TXMLTokenizeModule_;
using TxxMLSchema = TxxMLSchema_;
using TxxToken = TxxToken_;
using slim_int = int;
using slim_pix = slim_pix_*;
using XMLContentParser_NotifyEndElementProc = slim_int(*)(TXMLContentParser*, slim_pix, slim_pix);
using slim_split_ss = slim_split_ss_;
using XMLContentParser_NotifyStartElementProc = slim_int(*)(TXMLContentParser*, slim_pix, TOutlineNameID*, slim_split_ss*, slim_split_ss*, slim_pix, slim_int);
using XMLTokenizeModule_HandleTokenProc = slim_int(*)(TXMLTokenizeModule*, TxxToken*, TXMLReaderInput*);

struct TXMLContentParserClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
    TXMLErrorHandlerClass fErrorHandlerClass;  // offset: 0xf8
    TXMLContentHandlerClass fContentHandlerClass;  // offset: 0x118
    TXMLLexicalHandlerClass fLexicalHandlerClass;  // offset: 0x178
    TTextXMLReaderClass* fXMLReaderClass;  // offset: 0x1b8
    XMLTokenizeModule_HandleTokenProc fTextXMLHandleTokenProc;  // offset: 0x1c0
    XMLContentParser_NotifyStartElementProc fNotifyStartElementProc;  // offset: 0x1c8
    XMLContentParser_NotifyEndElementProc fNotifyEndElementProc;  // offset: 0x1d0
};

struct TXMLContentParser_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x298
    slim_int fEntityFlag;  // offset: 0x29c
    TTextXMLReader fXMLReader;  // offset: 0x2a0
    TXMLReaderInput fInput;  // offset: 0x550
    TXMLContentHandler fContentHandler;  // offset: 0x590
    TXMLErrorHandler fErrorHandler;  // offset: 0x5a0
    TXMLLexicalHandler fLexicalHandler;  // offset: 0x5b0
    TxxMLSchema* fDefaultSchema;  // offset: 0x5c0
    slim_pix fCurrentElement;  // offset: 0x5c8
    slim_int fElementsDepth;  // offset: 0x5d0
    TxxToken* fToken;  // offset: 0x5d8
    slim_int fRefChar;  // offset: 0x5e0
    slim_int fXMLTextStartOffset;  // offset: 0x5e4
    slim_int fXMLTextStartDepth;  // offset: 0x5e8
};

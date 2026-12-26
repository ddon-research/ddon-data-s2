#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/cdatafmt.h"
#include "../basis/coll_s.h"
#include "../basis/reader.h"
#include "../basis/xxmltknz.h"

// Forward declarations
struct TCDATAFormatterClass_;
struct TCDATAFormatter_;
struct TReaderInput_;
struct TTokenizer_;
struct TTree_;
struct TXMLAttributes_;
struct TXMLDTDHandler_;
struct TXMLDeclHandler_;
struct TXMLReaderCallbacks_;
struct TXMLTokenizerClass_;
struct TXMLTokenizer_;
struct TxxToken_;
struct iTFixedString_;
struct iTString_;
struct slim_opaque_;
struct slim_pix_;
struct slim_split_ss_;

// Declarations
struct TSAXParseException_;
struct TTextXMLReaderClass_;
struct TTextXMLReader_;
struct TXMLContentHandlerClass_;
struct TXMLContentHandler_;
struct TXMLErrorHandlerClass_;
struct TXMLErrorHandler_;
struct TXMLLexicalHandlerClass_;
struct TXMLLexicalHandler_;
struct TXMLLocator_;
struct TXMLReaderClass_;
struct TXMLReaderInput_;
struct TXMLReader_;
struct TXMLReader_ACSFeature_;
struct TXMLReader_ACSProperty_;
struct TXMLReader_StdFeature_;
struct TXMLReader_StdProperty_;
struct TXMLTokenizeModule_;

// Type aliases from DWARF
using TCDATAFormatter = TCDATAFormatter_;
using TCDATAFormatterClass = TCDATAFormatterClass_;
using TFixedString = iTFixedString_* *;
using TReaderInput = TReaderInput_;
using TSAXParseException = TSAXParseException_;
using TString = iTString_* *;
using TTokenizer = TTokenizer_;
using TTree = TTree_;
using TURLString = TFixedString;
using TXMLAttributes = TXMLAttributes_;
using TXMLContentHandler = TXMLContentHandler_;
using TXMLContentHandlerClass = TXMLContentHandlerClass_;
using TXMLDTDHandler = TXMLDTDHandler_;
using TXMLDeclHandler = TXMLDeclHandler_;
using TXMLErrorHandler = TXMLErrorHandler_;
using TXMLErrorHandlerClass = TXMLErrorHandlerClass_;
using TXMLLexicalHandler = TXMLLexicalHandler_;
using TXMLLexicalHandlerClass = TXMLLexicalHandlerClass_;
using TXMLLocator = TXMLLocator_;
using TXMLReader = TXMLReader_;
using TXMLReaderCallbacks = TXMLReaderCallbacks_;
using TXMLReaderClass = TXMLReaderClass_;
using TXMLReaderInput = TXMLReaderInput_;
using TXMLReader_ACSFeature = TXMLReader_ACSFeature_;
using TXMLReader_ACSProperty = TXMLReader_ACSProperty_;
using TXMLReader_StdFeature = TXMLReader_StdFeature_;
using TXMLReader_StdProperty = TXMLReader_StdProperty_;
using TXMLTokenizeModule = TXMLTokenizeModule_;
using TXMLTokenizer = TXMLTokenizer_;
using TXMLTokenizerClass = TXMLTokenizerClass_;
using TxxToken = TxxToken_;
using XMLContentHandler_TidyProc = void(*)(TXMLContentHandler*);
using XMLErrorHandler_TidyProc = void(*)(TXMLErrorHandler*);
using XMLLexicalHandler_TidyProc = void(*)(TXMLLexicalHandler*);
using slim_int = int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_bool = unsigned int;
using XMLReader_GetFeatureProc = slim_int(*)(TXMLReader*, slim_char*, slim_int, slim_bool*);
using slim_opaque = slim_opaque_*;
using XMLReader_GetPropertyProc = slim_int(*)(TXMLReader*, slim_char*, slim_int, slim_opaque*);
using XMLReader_ParseOneProc = slim_int(*)(TXMLReader*, TXMLReaderInput*);
using XMLReader_SetFeatureProc = slim_int(*)(TXMLReader*, slim_char*, slim_int, slim_bool);
using XMLReader_SetProtertyProc = slim_int(*)(TXMLReader*, slim_char*, slim_int, slim_opaque);
using XMLReader_TidyProc = void(*)(TXMLReader*);
using XMLTokenizeModule_HandleTokenProc = slim_int(*)(TXMLTokenizeModule*, TxxToken*, TXMLReaderInput*);
using slim_pix = slim_pix_*;
using slim_split_ss = slim_split_ss_;

struct TXMLContentHandlerClass_
{
public:
    XMLContentHandler_TidyProc fTidy;  // offset: 0x0
    slim_int(*fStartDocument)(TXMLContentHandler*);  // offset: 0x8
    slim_int(*fEndDocument)(TXMLContentHandler*);  // offset: 0x10
    slim_int(*fStartElement)(TXMLContentHandler*, slim_split_ss*, slim_split_ss*, slim_split_ss*, TXMLAttributes*);  // offset: 0x18
    slim_int(*fEndElement)(TXMLContentHandler*, slim_split_ss*, slim_split_ss*, slim_split_ss*);  // offset: 0x20
    slim_int(*fCharacters)(TXMLContentHandler*, slim_char*, slim_int, slim_int);  // offset: 0x28
    slim_int(*fIgnorableWhitespace)(TXMLContentHandler*, slim_char*, slim_int, slim_int);  // offset: 0x30
    slim_int(*fProcessingInstruction)(TXMLContentHandler*, slim_split_ss*, slim_split_ss*);  // offset: 0x38
    slim_int(*fSkippedEntity)(TXMLContentHandler*, slim_split_ss*);  // offset: 0x40
    slim_int(*fStartPrefixMapping)(TXMLContentHandler*, slim_split_ss*, slim_split_ss*, slim_bool);  // offset: 0x48
    slim_int(*fEndPrefixMapping)(TXMLContentHandler*, slim_split_ss*);  // offset: 0x50
    void(*fSetDocumentLocator)(TXMLContentHandler*, TXMLLocator*);  // offset: 0x58
};

struct TXMLContentHandler_
{
public:
    TXMLContentHandlerClass* fClass;  // offset: 0x0
    slim_opaque fUserData;  // offset: 0x8
};

struct TXMLErrorHandlerClass_
{
public:
    XMLErrorHandler_TidyProc fTidy;  // offset: 0x0
    slim_int(*fWarning)(TXMLErrorHandler*, TSAXParseException*);  // offset: 0x8
    slim_int(*fError)(TXMLErrorHandler*, TSAXParseException*);  // offset: 0x10
    slim_int(*fFatalError)(TXMLErrorHandler*, TSAXParseException*);  // offset: 0x18
};

struct TXMLErrorHandler_
{
public:
    TXMLErrorHandlerClass* fClass;  // offset: 0x0
    slim_opaque fUserData;  // offset: 0x8
};

struct TXMLLexicalHandlerClass_
{
public:
    XMLLexicalHandler_TidyProc fTidy;  // offset: 0x0
    slim_int(*fComment)(TXMLLexicalHandler*, slim_char*, slim_int, slim_int);  // offset: 0x8
    slim_int(*fStartCDATA)(TXMLLexicalHandler*);  // offset: 0x10
    slim_int(*fEndCDATA)(TXMLLexicalHandler*);  // offset: 0x18
    slim_int(*fStartDTD)(TXMLLexicalHandler*, slim_split_ss*, slim_split_ss*, slim_split_ss*);  // offset: 0x20
    slim_int(*fEndDTD)(TXMLLexicalHandler*);  // offset: 0x28
    slim_int(*fStartEntity)(TXMLLexicalHandler*, slim_split_ss*);  // offset: 0x30
    slim_int(*fEndEntity)(TXMLLexicalHandler*, slim_split_ss*);  // offset: 0x38
};

struct TXMLLexicalHandler_
{
public:
    TXMLLexicalHandlerClass* fClass;  // offset: 0x0
    slim_opaque fUserData;  // offset: 0x8
};

struct TXMLLocator_
{
public:
    slim_int fLine;  // offset: 0x0
    slim_int fColumn;  // offset: 0x4
    TFixedString fPublicID;  // offset: 0x8
    TURLString fSystemID;  // offset: 0x10
};

struct TXMLReaderClass_
{
public:
    XMLReader_ParseOneProc fParseOne;  // offset: 0x0
    XMLReader_TidyProc fTidy;  // offset: 0x8
    XMLReader_GetFeatureProc fGetFeature;  // offset: 0x10
    XMLReader_SetFeatureProc fSetFeature;  // offset: 0x18
    XMLReader_GetPropertyProc fGetProperty;  // offset: 0x20
    XMLReader_SetProtertyProc fSetProperty;  // offset: 0x28
    TCDATAFormatterClass fCDATAFormatterClass;  // offset: 0x30
};

struct TXMLReaderInput_
{
public:
    TReaderInput fBase;  // offset: 0x0
    TFixedString fPublicID;  // offset: 0x30
    TURLString fSystemID;  // offset: 0x38
};

struct TXMLReader_ACSFeature_
{
public:
    slim_bool fWBXML;  // offset: 0x0
    slim_bool fIgnoreGrammerError;  // offset: 0x4
    slim_bool fPermitInvalidReference;  // offset: 0x8
    slim_bool fResolveInternalEntity;  // offset: 0xc
};

struct TXMLReader_ACSProperty_
{
public:
    TXMLReaderCallbacks* fCallbacks;  // offset: 0x0
    TCDATAFormatter* fCDATAFormatter;  // offset: 0x8
};

struct TXMLReader_StdFeature_
{
public:
    slim_bool fStandAlone;  // offset: 0x0
    slim_bool fLexHNDL_PEntity;  // offset: 0x4
    slim_bool fNameSpaces;  // offset: 0x8
    slim_bool fNameSpacePrefixes;  // offset: 0xc
    slim_bool fValidation;  // offset: 0x10
};

struct TXMLReader_StdProperty_
{
public:
    TXMLDeclHandler* fDeclHandler;  // offset: 0x0
    TXMLLexicalHandler* fLexicalHandler;  // offset: 0x8
};

struct TXMLTokenizeModule_
{
public:
    slim_opaque fUserData;  // offset: 0x0
    TTokenizer* fTokenizer;  // offset: 0x8
    XMLTokenizeModule_HandleTokenProc fHandleToken;  // offset: 0x10
    XMLTokenizeModule_HandleTokenProc fHandleInvalidToken;  // offset: 0x18
};

struct TSAXParseException_
{
public:
    TString fExceptionID;  // offset: 0x0
    slim_int fExceptionType;  // offset: 0x8
    TXMLLocator fLocator;  // offset: 0x10
};

struct TTextXMLReaderClass_
{
public:
    TXMLReaderClass fBase;  // offset: 0x0
    TXMLTokenizerClass* fTokenizerClass;  // offset: 0x70
};

struct TXMLReader_
{
public:
    TXMLReaderClass* fClass;  // offset: 0x0
    TTree fTree;  // offset: 0x8
    slim_pix fElementStackRoot;  // offset: 0x30
    slim_pix fEmptyNSMap;  // offset: 0x38
    slim_pix fNSMapOfxml;  // offset: 0x40
    slim_opaque fUserData;  // offset: 0x48
    slim_int fFlag;  // offset: 0x50
    TXMLLocator fLocator;  // offset: 0x58
    TSAXParseException* fException;  // offset: 0x70
    TXMLContentHandler* fContentHandler;  // offset: 0x78
    TXMLDTDHandler* fDTDHandler;  // offset: 0x80
    TXMLErrorHandler* fErrorHandler;  // offset: 0x88
    TXMLReader_StdProperty fStdProperty;  // offset: 0x90
    TXMLReader_StdFeature fStdFeature;  // offset: 0xa0
    TXMLReader_ACSProperty fACSProperty;  // offset: 0xb8
    TXMLReader_ACSFeature fACSFeature;  // offset: 0xc8
    TCDATAFormatter fCDATAFormatter;  // offset: 0xd8
};

struct TTextXMLReader_
{
public:
    TXMLReader fBase;  // offset: 0x0
    TXMLTokenizer fTokenizer;  // offset: 0x228
    TXMLTokenizeModule fTokenizeModule;  // offset: 0x290
};

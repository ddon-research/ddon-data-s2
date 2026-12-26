#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/cdatafmt.h"
#include "../inet/contdtmn.h"
#include "../inet/content.h"
#include "../basis/i18n.h"

// Forward declarations
struct TBinaryContentReader_;
struct TCDATAFormatterClass_;
struct TCDATAFormatter_;
struct TContentDeterminerClass_;
struct TContentDeterminer_;
struct TContentReader_;
struct TI18NConverterClass_;
struct TI18NConverter_;
struct TInvokerInfo_;
struct TMIMEInfoClass_;
struct TNetDoc_;
struct TOutlineNameID_;
struct TPageDepotScriptEngine_;
struct TPageOutline_;
struct TTextContentReader_;
struct TURLSchemeInfoClass_;
struct TxxMLSchemaStore_;
struct TxxMLSchema_;
struct iTContent_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TAnonymousParser_;
struct TContentParserClass_;
struct TContentParser_;

// Type aliases from DWARF
using TBinaryContentReader = TBinaryContentReader_;
using TCDATAFormatter = TCDATAFormatter_;
using TCDATAFormatterClass = TCDATAFormatterClass_;
using TContent = iTContent_* *;
using TContentDeterminer = TContentDeterminer_;
using TContentDeterminerClass = TContentDeterminerClass_;
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TContentReader = TContentReader_;
using TI18NConverter = TI18NConverter_;
using TI18NConverterClass = TI18NConverterClass_;
using TInvokerInfo = TInvokerInfo_;
using TMIMEInfoClass = TMIMEInfoClass_;
using TNetDoc = TNetDoc_;
using TOutlineNameID = TOutlineNameID_;
using TPageDepotScriptEngine = TPageDepotScriptEngine_;
using TPageOutline = TPageOutline_;
using TTextContentReader = TTextContentReader_;
using TURLSchemeInfoClass = TURLSchemeInfoClass_;
using TxxMLSchema = TxxMLSchema_;
using TxxMLSchemaStore = TxxMLSchemaStore_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;

struct TContentParserClass_
{
public:
    slim_int fFlag;  // offset: 0x0
    TI18NConverterClass* fI18NConverterClass;  // offset: 0x8
    TMIMEInfoClass* fMIMEInfoClass;  // offset: 0x10
    TURLSchemeInfoClass* fURLSchemeInfoClass;  // offset: 0x18
    slim_int* fMaxStayTime;  // offset: 0x20
    slim_bool(*fStartProc)(TContentParser*, TContentParserClass*, TContent, TNetDoc*, TPageOutline*, slim_bool);  // offset: 0x28
    void(*fNotifyStartProc)(TContentParser*);  // offset: 0x30
    slim_int(*fParseProc)(TContentParser*, slim_char*, slim_int, slim_int, slim_bool, slim_int*);  // offset: 0x38
    void(*fTidyProc)(TContentParser*);  // offset: 0x40
    slim_int(*fProgressProc)(TContentParser*);  // offset: 0x48
    void(*fAbortProc)(TContentParser*);  // offset: 0x50
    void(*fTidyForRestartProc)(TContentParser*);  // offset: 0x58
    slim_int(*fRewindProc)(TContentParser*);  // offset: 0x60
    TCDATAFormatterClass* fCDATAFormatterClass;  // offset: 0x68
    void(*fInitCDATAFormatter)(TContentParser*);  // offset: 0x70
    TContentDeterminerClass* fContentDeterminerClass;  // offset: 0x78
    TxxMLSchemaStore* fSchemaStore;  // offset: 0x80
    TxxMLSchema* (*fSelectDefaultSchema)(TContentParser*, slim_int, TxxMLSchema*);  // offset: 0x88
    slim_int(*fStartPartialParseProc)(TContentParser*, slim_pix, slim_bool);  // offset: 0x90
    void(*fEndPartialParseProc)(TContentParser*, slim_int, slim_pix*);  // offset: 0x98
    slim_int(*fCreateElementProc)(TContentParser*, slim_char*, slim_int, slim_int, slim_pix*);  // offset: 0xa0
    slim_int(*fInsertBeforeNodeProc)(TContentParser*, slim_pix, slim_pix, slim_pix, slim_pix);  // offset: 0xa8
    slim_int(*fReplaceChildNodeProc)(TContentParser*, slim_pix, slim_pix, slim_pix, slim_pix);  // offset: 0xb0
    slim_int(*fRemoveChildNodeProc)(TContentParser*, slim_pix, slim_pix, slim_pix);  // offset: 0xb8
    slim_int(*fReplaceElementProc)(TContentParser*, slim_pix, slim_int, slim_pix, slim_opaque);  // offset: 0xc0
    slim_int(*fInsertElementProc)(TContentParser*, slim_pix, slim_int, slim_pix, slim_pix);  // offset: 0xc8
    slim_int(*fQueryUnchainProc)(TContentParser*, TInvokerInfo*, slim_pix);  // offset: 0xd0
    slim_int(*fNotifyUnchainProc)(TContentParser*, slim_pix);  // offset: 0xd8
    slim_int(*fQueryModifyAttributeProc)(TContentParser*, slim_pix, TOutlineNameID*, slim_int*);  // offset: 0xe0
    slim_int(*fNotifyModifyAttributeProc)(TContentParser*, slim_pix, TOutlineNameID*, slim_char*, slim_int);  // offset: 0xe8
    slim_int(*fParseScriptProc)(TContentParser*, slim_pix, TPageDepotScriptEngine* *, slim_opaque*);  // offset: 0xf0
};

struct TContentParser_
{
public:
    TContentParserClass* fClass;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    TContent fContent;  // offset: 0x10
    slim_int fContentType;  // offset: 0x18
    TNetDoc* fNetDoc;  // offset: 0x20
    TPageOutline* fPageOutline;  // offset: 0x28
    TI18NConverter fI18NConverter;  // offset: 0x30
    TCDATAFormatter fCDATAFormatter;  // offset: 0x40
    TContentDeterminer fContentDeterminer;  // offset: 0x190
    TxxMLSchema* fDefaultSchema;  // offset: 0x210
    slim_int fExternalParsingContents;  // offset: 0x218
    slim_char* fInternalString;  // offset: 0x220
    union
    {
    public:
        TContentReader Base;  // offset: 0x0
        TBinaryContentReader Binary;  // offset: 0x0
        TTextContentReader Text;  // offset: 0x0
    } fContentReader;  // offset: 0x228
};

struct TAnonymousParser_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_opaque fUserData;  // offset: 0x298
};

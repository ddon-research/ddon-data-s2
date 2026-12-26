#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/base.h"
#include "../basis/coll.h"
#include "../basis/coll_s.h"
#include "../basis/i18n.h"

// Forward declarations
struct TCSSPropInfo_;
struct TCSSRuleDecl_;
struct TCSSRuleValue_;
struct TCSSStyleCascadeItem_;
struct TCSSStyleCascade_;
struct THash_;
struct TI18NPatternInfo_;
struct TPageDepot_;
struct TPageOutline_;
struct TVarBag_;
struct iTFixedString_;
struct iTString_;
struct slim_handle_;
struct slim_opaque_;
struct slim_pix_;
struct slim_split_ss_;
struct slim_vhandle_;

// Declarations
struct TCSSDict_;
struct TCSSParserClass_;
struct TCSSParserConvertValue_;
struct TCSSParser_;
struct TCSSStyleCascadeResolver_;

// Type aliases from DWARF
using TCSSDict = TCSSDict_;
using TVarBag = TVarBag_;
using TCSSDictVarBag = TVarBag;
using slim_bool = unsigned int;
using TCSSRuleDecl = TCSSRuleDecl_;
using slim_int = int;
using TPageOutline = TPageOutline_;
using slim_pix = slim_pix_*;
using TCSSLookUpCheckProc = slim_bool(*)(TCSSDict*, TCSSRuleDecl*, slim_int, TPageOutline*, slim_pix);
using TCSSParser = TCSSParser_;
using TCSSParsePropValProc = slim_bool(*)(TCSSParser*, slim_int, slim_pix*, slim_pix*);
using TCSSPropInfo = TCSSPropInfo_;
using TCSSParsePropertyProc = TCSSPropInfo* (*)(TCSSParser*);
using TCSSParserClass = TCSSParserClass_;
using TCSSParserConvertValue = TCSSParserConvertValue_;
using TCSSPrecSelectorCheckProc = slim_bool(*)(TCSSDict*, slim_int, slim_pix);
using TCSSRuleValue = TCSSRuleValue_;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using TCSSSelectorCheckProc = slim_bool(*)(TCSSParser*, slim_char*, slim_int);
using TCSSStyleCascade = TCSSStyleCascade_;
using TCSSStyleCascadeItem = TCSSStyleCascadeItem_;
using TCSSValueCheckProc = slim_bool(*)(TCSSDict*, TCSSRuleDecl*, TCSSRuleValue*);
using slim_word = unsigned int;
using TColor = slim_word;
using TFixedString = iTFixedString_* *;
using THash = THash_;
using TI18NPatternInfo = TI18NPatternInfo_;
using TPageDepot = TPageDepot_;
using TString = iTString_* *;
using TURLString = TFixedString;
using slim_handle = slim_handle_*;
using slim_opaque = slim_opaque_*;
using slim_short = short;
using slim_split_ss = slim_split_ss_;
using slim_vhandle = slim_vhandle_*;

struct TCSSDict_
{
public:
    TCSSDictVarBag fVarBag;  // offset: 0x0
    TCSSParser* fParser;  // offset: 0x20
    slim_int fFlag;  // offset: 0x28
    slim_pix fDummyEntry;  // offset: 0x30
    slim_pix fResource;  // offset: 0x38
    slim_vhandle fToken;  // offset: 0x40
    slim_int fTokenLen;  // offset: 0x48
    THash fRuleHash;  // offset: 0x50
    slim_opaque fRuleEntries[89];  // offset: 0x98
    THash fSelHash;  // offset: 0x360
    slim_opaque fRuleSels[59];  // offset: 0x3a8
    THash fValueHash;  // offset: 0x580
    slim_opaque fRuleValues[23];  // offset: 0x5c8
    THash fLookUpHash;  // offset: 0x680
    slim_opaque fLookUpEntries[23];  // offset: 0x6c8
    slim_int fMaxStyleEntryItems;  // offset: 0x780
    slim_handle fCascade;  // offset: 0x788
    slim_handle fCascadeForCache;  // offset: 0x790
    slim_handle fNextIndexTable;  // offset: 0x798
    slim_handle fNextIndexTableForCache;  // offset: 0x7a0
    slim_handle fItemSortingBuf[2];  // offset: 0x7a8
    TI18NPatternInfo fPattern;  // offset: 0x7b8
    slim_int fMaxContainsValueLen;  // offset: 0x808
};

struct TCSSParserConvertValue_
{
public:
    slim_short fDPI;  // offset: 0x0
    slim_short fThick;  // offset: 0x2
    slim_short fMedium;  // offset: 0x4
    slim_short fThin;  // offset: 0x6
};

struct TCSSParser_
{
public:
    TCSSParserClass* fClass;  // offset: 0x0
    TPageDepot* fDepot;  // offset: 0x8
    TCSSParserConvertValue fConvertValue;  // offset: 0x10
    TCSSDict fDict;  // offset: 0x18
    slim_int fRecovery;  // offset: 0x828
    TString fEscapedIdent;  // offset: 0x830
    TURLString fBaseURL;  // offset: 0x838
    slim_split_ss fSS;  // offset: 0x840
    slim_int fCharset;  // offset: 0x850
    slim_int fType;  // offset: 0x854
    slim_int fFlag;  // offset: 0x858
    slim_int fSerialNo;  // offset: 0x85c
    slim_int fCurSpecificity;  // offset: 0x860
    slim_int fCurPseudo;  // offset: 0x864
};

struct TCSSStyleCascadeResolver_
{
public:
    TCSSDict* fDict;  // offset: 0x0
    slim_bool fCache;  // offset: 0x8
    TCSSStyleCascade* fCascade;  // offset: 0x10
    TCSSStyleCascadeItem* fItemSortingBuf[2];  // offset: 0x18
    slim_int* fNextIndexTable;  // offset: 0x28
    slim_int fStartIndex[113];  // offset: 0x30
};

struct TCSSParserClass_
{
public:
    TString fDefaultStyleSheet;  // offset: 0x0
    TString fUserStyleSheet;  // offset: 0x8
    TCSSParserConvertValue fDefaultConvertValue;  // offset: 0x10
    TCSSParsePropertyProc fParsePropertyProc;  // offset: 0x18
    TCSSParsePropValProc* fParsePropValProcTable;  // offset: 0x20
    slim_int fFlag;  // offset: 0x28
    slim_int fStandardsRecovery;  // offset: 0x2c
    slim_int fQuirksRecovery;  // offset: 0x30
    slim_int fPreCheckSelPrecThreshold[4];  // offset: 0x34
    slim_bool fDisableDimensions[15];  // offset: 0x44
    TCSSValueCheckProc fValueCheckProc;  // offset: 0x80
    TCSSLookUpCheckProc fLookUpCheckProc;  // offset: 0x88
    TCSSSelectorCheckProc fSelectorCheckProc;  // offset: 0x90
    TCSSPrecSelectorCheckProc fPrecSelectorCheckProc;  // offset: 0x98
    TColor* fSystemColorTable;  // offset: 0xa0
};

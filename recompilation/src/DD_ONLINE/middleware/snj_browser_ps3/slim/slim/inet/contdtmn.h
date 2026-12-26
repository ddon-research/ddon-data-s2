#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TI18NConverterClass_;
struct TMIMEInfoClass_;
struct iTContent_;

// Declarations
struct TCharSetGuessParam_;
struct TContentDeterminerClass_;
struct TContentDeterminer_;

// Type aliases from DWARF
using slim_int = int;
using TContentDeterminer = TContentDeterminer_;
using slim_bool = unsigned int;
using ContentDeterminer_AdoptProc = slim_int(*)(TContentDeterminer*, slim_bool, slim_bool);
using slim_byte = unsigned char;
using ContentDeterminer_GuessCharSetProc = slim_int(*)(TContentDeterminer*, slim_byte*, slim_int, slim_bool, slim_int*);
using ContentDeterminer_GuessProc = slim_int(*)(TContentDeterminer*, slim_byte*, slim_int, slim_bool);
using TCharSetGuessParam = TCharSetGuessParam_;
using TContent = iTContent_* *;
using TContentDeterminerClass = TContentDeterminerClass_;
using TI18NConverterClass = TI18NConverterClass_;
using TMIMEInfoClass = TMIMEInfoClass_;

struct TCharSetGuessParam_
{
public:
    slim_int fRequestedCharSet;  // offset: 0x0
    slim_int fAutoDetectLangSet;  // offset: 0x4
};

struct TContentDeterminerClass_
{
public:
    TMIMEInfoClass* fMIMEInfoClass;  // offset: 0x0
    TI18NConverterClass* fI18NConverterClass;  // offset: 0x8
    TCharSetGuessParam fDefaultGuessParam;  // offset: 0x10
    slim_int fMaxGuessLen[7];  // offset: 0x18
    ContentDeterminer_GuessProc fGuessText;  // offset: 0x38
    ContentDeterminer_GuessProc fGuessBinary;  // offset: 0x40
    ContentDeterminer_AdoptProc fAdoptMIMEType;  // offset: 0x48
    ContentDeterminer_GuessCharSetProc fGuessCharSet;  // offset: 0x50
    ContentDeterminer_GuessProc fDetectCharSet;  // offset: 0x58
    ContentDeterminer_AdoptProc fAdoptCharSet;  // offset: 0x60
};

struct TContentDeterminer_
{
public:
    TContentDeterminerClass* fClass;  // offset: 0x0
    TCharSetGuessParam fCharSetGuessParam;  // offset: 0x8
    TContent fContent;  // offset: 0x10
    slim_int fState;  // offset: 0x18
    slim_int fFlag;  // offset: 0x1c
    slim_int fMaxStayTime;  // offset: 0x20
    slim_int fDetectedMIMEType;  // offset: 0x24
    slim_int fExpectedMIMEType;  // offset: 0x28
    slim_int fGuessedMIMEType;  // offset: 0x2c
    slim_int fSurmisedMIMEType;  // offset: 0x30
    slim_int fAdoptedMIMEType;  // offset: 0x34
    slim_int fExpectedLangSet;  // offset: 0x38
    slim_int fDetectedCharSet;  // offset: 0x3c
    slim_int fGuessedCharSet;  // offset: 0x40
    slim_int fGuessedCharSetScore;  // offset: 0x44
    slim_int fGuessedUniversal;  // offset: 0x48
    slim_int fGuessedUniversalScore;  // offset: 0x4c
    slim_int fAdoptedCharSet;  // offset: 0x50
    slim_int fUCSCharSet;  // offset: 0x54
    slim_int fOriginalCharSet;  // offset: 0x58
    slim_int fElementCharSet;  // offset: 0x5c
    slim_int fMaxGuessLen[7];  // offset: 0x60
};

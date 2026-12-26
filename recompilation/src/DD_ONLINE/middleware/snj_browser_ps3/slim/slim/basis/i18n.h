#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TI18NCharLenInfo_;
struct TI18NConverterClass_;
struct TI18NConverter_;
struct TI18NPatternInfo_;

// Type aliases from DWARF
using TI18NCharLenInfo = TI18NCharLenInfo_;
using TI18NConverterClass = TI18NConverterClass_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_i18n_checkch_proc = slim_int(*)(slim_byte*, slim_int, slim_int*);
using slim_short = short;

struct TI18NCharLenInfo_
{
public:
    slim_bool fGLIsASCII;  // offset: 0x0
    slim_int* fCTypeFlags;  // offset: 0x8
    slim_i18n_checkch_proc fCheckCharProc;  // offset: 0x10
    slim_int fCharType;  // offset: 0x18
    slim_int fCheckType;  // offset: 0x1c
};

struct TI18NConverterClass_
{
public:
    slim_int fArchLangSet;  // offset: 0x0
};

struct TI18NConverter_
{
public:
    TI18NConverterClass* fClass;  // offset: 0x0
    slim_int fGuessedCharSet;  // offset: 0x8
    slim_short fDeterminedCharSet;  // offset: 0xc
    slim_short fDeterminedLangSet;  // offset: 0xe
};

struct TI18NPatternInfo_
{
public:
    slim_int fPatternFlag;  // offset: 0x0
    slim_int fSearchFlag;  // offset: 0x4
    slim_int* fBuffer;  // offset: 0x8
    slim_int fBufferLen;  // offset: 0x10
    slim_int* fMatchBytes;  // offset: 0x18
    slim_char* fPatternStr;  // offset: 0x20
    slim_int fPatternLen;  // offset: 0x28
    slim_int fPatternCharSet;  // offset: 0x2c
    TI18NCharLenInfo fCharLenInfo;  // offset: 0x30
};

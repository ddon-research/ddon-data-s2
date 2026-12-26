#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TFontMetrics_;
struct TFontStyle_;
struct TRect_;

// Type aliases from DWARF
using slim_byte = unsigned char;
using slim_int = int;

struct TFontMetrics_
{
public:
    slim_int fAscent;  // offset: 0x0
    slim_int fDescent;  // offset: 0x4
    slim_int fHeight;  // offset: 0x8
    slim_int fMinWidth;  // offset: 0xc
    slim_int fMaxWidth;  // offset: 0x10
};

struct TFontStyle_
{
public:
    slim_int fFontSize;  // offset: 0x0
    slim_int fFontSizeAdjust;  // offset: 0x4
    slim_byte fFontStretch;  // offset: 0x8
    slim_byte fFontStyle;  // offset: 0x9
    slim_byte fFontVariant;  // offset: 0xa
    slim_byte fFontWeight;  // offset: 0xb
};

struct TRect_
{
public:
    slim_int fX;  // offset: 0x0
    slim_int fY;  // offset: 0x4
    slim_int fWidth;  // offset: 0x8
    slim_int fHeight;  // offset: 0xc
};

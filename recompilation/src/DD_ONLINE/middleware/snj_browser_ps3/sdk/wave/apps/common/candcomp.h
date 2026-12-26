#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
struct TCandidateCompoMode_;
struct TCandidateCompoStyle_;

// Type aliases from DWARF
using slim_word = unsigned int;
using TColor = slim_word;
using slim_bool = unsigned int;
using slim_int = int;

struct TCandidateCompoMode_
{
public:
    slim_bool fCyclicScroll;  // offset: 0x0
    slim_int fFlag;  // offset: 0x4
};

struct TCandidateCompoStyle_
{
public:
    slim_int fMargin[4];  // offset: 0x0
    slim_int fTextMargin[4];  // offset: 0x10
    slim_int fItemGapV;  // offset: 0x20
    slim_int fItemGapH;  // offset: 0x24
    TColor fBackgroundColor;  // offset: 0x28
    TColor fItemBackgroundColor[2];  // offset: 0x2c
    TColor fItemFrameColor[2];  // offset: 0x34
    TColor fItemTextColor[2];  // offset: 0x3c
};

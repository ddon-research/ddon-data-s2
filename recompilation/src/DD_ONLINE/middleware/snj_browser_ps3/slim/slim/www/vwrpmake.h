#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "html.h"

// Forward declarations
struct THTMLPageMakerClass_;
struct THTMLPageMaker_;

// Declarations
struct TViewerContentPageMakerClass_;
struct TViewerContentPageMaker_;

// Type aliases from DWARF
using THTMLPageMaker = THTMLPageMaker_;
using THTMLPageMakerClass = THTMLPageMakerClass_;
using slim_int = int;

struct TViewerContentPageMakerClass_
{
public:
    THTMLPageMakerClass fBase;  // offset: 0x0
};

struct TViewerContentPageMaker_
{
public:
    THTMLPageMaker fBase;  // offset: 0x0
    slim_int fPrepareMode;  // offset: 0x240
    slim_int fCheckMode;  // offset: 0x244
    slim_int fFormatMode;  // offset: 0x248
};

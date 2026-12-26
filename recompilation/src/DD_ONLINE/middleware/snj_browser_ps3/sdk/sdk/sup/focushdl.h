#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/nf/browser/brwfocus.h"

// Forward declarations
struct TFocusHandler_;
struct TRect_;
struct slim_opaque_;

// Declarations
struct TSupFocusHandler_;

// Type aliases from DWARF
using slim_opaque = slim_opaque_*;
using TAWSPane = slim_opaque;
using TFocusHandler = TFocusHandler_;
using TRect = TRect_;
using TSupFocusHandler_GetPaneRectProc = void(*)(TAWSPane, TRect*);

struct TSupFocusHandler_
{
public:
    TFocusHandler fBase;  // offset: 0x0
    TSupFocusHandler_GetPaneRectProc fGetPaneRectProc;  // offset: 0x40
};

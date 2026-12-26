#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "editor.h"
#include "../basis/guibase.h"

// Forward declarations
struct TBrowserPane_;
struct TEditorStyle_BlockDisplayEx_;
struct TPageEditor_;
struct TRect_;
struct slim_pix_;

// Declarations
struct TPageLayoutClass_;
struct TPageLayout_;

// Type aliases from DWARF
using TBrowserPane = TBrowserPane_;
using slim_word = unsigned int;
using TColor = slim_word;
using TEditorStyle_BlockDisplayEx = TEditorStyle_BlockDisplayEx_;
using TPageEditor = TPageEditor_;
using TPageLayoutClass = TPageLayoutClass_;
using TRect = TRect_;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TPageLayoutClass_
{
public:
    slim_int fFlag;  // offset: 0x0
    slim_int fColumnRenderingAvailWidth;  // offset: 0x4
};

struct TPageLayout_
{
public:
    TPageLayoutClass* fClass;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    TPageEditor fPageEditor;  // offset: 0x10
    slim_int fViewPortWidth;  // offset: 0x2d0
    slim_int fViewPortHeight;  // offset: 0x2d4
    slim_int fRootBlockWidth;  // offset: 0x2d8
    slim_int fRootBlockHeight;  // offset: 0x2dc
    slim_int fVScrollBarWidth;  // offset: 0x2e0
    slim_int fHScrollBarHeight;  // offset: 0x2e4
    slim_int fOverflowVScrollBarWidth;  // offset: 0x2e8
    slim_int fOverflowHScrollBarHeight;  // offset: 0x2ec
    TRect fDrawRect;  // offset: 0x2f0
    TRect fClipRect;  // offset: 0x300
    TColor fCanvasBackgroundColor;  // offset: 0x310
    TEditorStyle_BlockDisplayEx fCanvasStyle;  // offset: 0x318
    slim_int fReqMarginWidth;  // offset: 0x3a0
    slim_int fReqMarginHeight;  // offset: 0x3a4
    TBrowserPane* fPane;  // offset: 0x3a8
    slim_int fFixedPosLayers;  // offset: 0x3b0
    slim_int fFixedPosBGImages;  // offset: 0x3b4
    slim_int fDocumentWidth;  // offset: 0x3b8
    slim_int fDocumentHeight;  // offset: 0x3bc
    slim_int fDisplayLeft;  // offset: 0x3c0
    slim_int fDisplayTop;  // offset: 0x3c4
    slim_int fPendingDisplayLeft;  // offset: 0x3c8
    slim_int fPendingDisplayTop;  // offset: 0x3cc
    slim_int fPendingFocusIndex;  // offset: 0x3d0
    slim_int fTrackingDisplayLeft;  // offset: 0x3d4
    slim_int fTrackingDisplayTop;  // offset: 0x3d8
    slim_int fTrackingFocusOffset;  // offset: 0x3dc
    slim_pix fTrackingFocusTarget;  // offset: 0x3e0
    slim_int fColumnRenderingAvailWidth;  // offset: 0x3e8
};

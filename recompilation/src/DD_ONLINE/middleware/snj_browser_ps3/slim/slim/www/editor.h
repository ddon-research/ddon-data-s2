#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/base.h"
#include "../basis/coll.h"
#include "../basis/coll_s.h"

// Forward declarations
struct TAWSEvent_;
struct TAWSInterface_;
struct TBrowserPane_;
struct TContentString_;
struct TEditorCompactStylePref_;
struct TEditorReplacedInfo_;
struct TElementStyleReader_;
struct THash_;
struct TNSPlugin_;
struct TNetDoc_;
struct TPageDepot_;
struct TPageEvent_;
struct TPageLayout_;
struct TTreeTraverse_;
struct TTree_;
struct TVarBag_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TEditorBeforeThis_;
struct TEditorElementPos_;
struct TEditorFormatCtx_;
struct TEditorParaFormatProgress_;
struct TEditorSelection_;
struct TEditorStyle_BlockDisplayEx_;
struct TEditorStyle_Ex_;
struct TEditorTree_;
struct TPageEditorClass_;
struct TPageEditor_;

// Type aliases from DWARF
using TAWSEvent = TAWSEvent_;
using TAWSInterface = TAWSInterface_;
using slim_opaque = slim_opaque_*;
using TAWSPane = slim_opaque;
using TBrowserPane = TBrowserPane_;
using slim_word = unsigned int;
using TColor = slim_word;
using TContentString = TContentString_;
using TEditorCompactStylePref = TEditorCompactStylePref_;
using TEditorElementPos = TEditorElementPos_;
using TEditorFormatCtx = TEditorFormatCtx_;
using TEditorParaFormatProgress = TEditorParaFormatProgress_;
using TEditorReplacedInfo = TEditorReplacedInfo_;
using TEditorSelection = TEditorSelection_;
using TVarBag = TVarBag_;
using TEditorStyleExVarBag = TVarBag;
using TEditorStyle_Ex = TEditorStyle_Ex_;
using TEditorTree = TEditorTree_;
using TElementStyleReader = TElementStyleReader_;
using THash = THash_;
using TNSPlugin = TNSPlugin_;
using TNetDoc = TNetDoc_;
using TPageDepot = TPageDepot_;
using TPageEditor = TPageEditor_;
using TPageEditorClass = TPageEditorClass_;
using TPageEvent = TPageEvent_;
using TTree = TTree_;
using TTreeTraverse = TTreeTraverse_;
using slim_bool = unsigned int;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TEditorBeforeThis_
{
public:
    slim_pix fElementPix;  // offset: 0x0
    slim_pix fPartialBlockPix;  // offset: 0x8
    slim_pix fBoxPix;  // offset: 0x10
};

struct TEditorElementPos_
{
public:
    slim_pix fPix;  // offset: 0x0
    slim_int fDir;  // offset: 0x8
    slim_int fOffset;  // offset: 0xc
};

struct TEditorParaFormatProgress_
{
public:
    slim_int fParaFormatProgressFlag;  // offset: 0x0
    slim_int fMinLeft;  // offset: 0x4
    slim_int fMaxRight;  // offset: 0x8
    slim_int fMaxMarginRight;  // offset: 0xc
    slim_int fRectWidth;  // offset: 0x10
    slim_int fParaTop;  // offset: 0x14
    slim_int fParaBottom;  // offset: 0x18
    slim_int fLetterSpacing;  // offset: 0x1c
    slim_int fStyleWordSpacing;  // offset: 0x20
    slim_int fClear;  // offset: 0x24
};

struct TEditorSelection_
{
public:
    TEditorElementPos fHead;  // offset: 0x0
    TEditorElementPos fTail;  // offset: 0x10
};

struct TEditorStyle_Ex_
{
public:
    slim_opaque fHashNext;  // offset: 0x0
    slim_int fUseCount;  // offset: 0x8
    slim_int fHash;  // offset: 0xc
    slim_int fType;  // offset: 0x10
};

struct TEditorTree_
{
public:
    TTree fBase;  // offset: 0x0
};

struct TPageEditorClass_
{
public:
    TNSPlugin* fNSPlugin;  // offset: 0x0
    TEditorCompactStylePref* fCompactStylePref;  // offset: 0x8
    slim_int fFlag;  // offset: 0x10
    slim_int fMouseDragThreshold;  // offset: 0x14
    void* fDefStyleEx[6];  // offset: 0x18
    void(*fGetFocusColor)(TPageEditor*, slim_pix, TColor*, TColor*);  // offset: 0x48
    void(*fGetSelectedTextColor)(TPageEditor*, slim_pix, TColor*, TColor*);  // offset: 0x50
    slim_bool(*fComputeCurrentInputStyleProc)(TPageEditor*, slim_pix);  // offset: 0x58
    slim_int(*fGetCursorContextShapeProc)(TPageEditor*, slim_pix, slim_pix, TAWSEvent*, TPageEvent*);  // offset: 0x60
    void(*fContBlockSizeOfFixedProc)(TPageEditor*, slim_int*, slim_int*);  // offset: 0x68
    void(*fAdjustBoxTypeStyleProc)(TPageEditor*, slim_int*, slim_int*, slim_int*, slim_int*, slim_int*, slim_int*, slim_bool);  // offset: 0x70
    slim_int(*fReadElementStyleVisibilityProc)(TPageEditor*, slim_pix, TElementStyleReader*);  // offset: 0x78
    void(*fPreAdjustImageSize)(TPageEditor*, TEditorReplacedInfo*);  // offset: 0x80
    void(*fPostAdjustImageSize)(TPageEditor*, TEditorReplacedInfo*);  // offset: 0x88
    slim_int fMaxStayTimeFG;  // offset: 0x90
    slim_int fMaxStayTimeBG;  // offset: 0x94
    slim_opaque fUIEventHandler;  // offset: 0x98
    slim_bool(*fEventDefaultActionProc)(TPageEditor*, TPageEvent*, slim_pix, slim_pix);  // offset: 0xa0
    slim_int fDefaultIFrameWidth;  // offset: 0xa8
    slim_int fDefaultIFrameHeight;  // offset: 0xac
    slim_int fDefaultEmbedWidth;  // offset: 0xb0
    slim_int fDefaultEmbedHeight;  // offset: 0xb4
    slim_int fMinTableScaleThreshold;  // offset: 0xb8
    slim_int fTabWidth;  // offset: 0xbc
    slim_int fDefaultCanvasWidth;  // offset: 0xc0
    slim_int fDefaultCanvasHeight;  // offset: 0xc4
};

struct TEditorFormatCtx_
{
public:
    slim_int fFormatFlag;  // offset: 0x0
    TTreeTraverse fAppendedFormatTrav;  // offset: 0x8
    slim_pix fNextPixInParagraph;  // offset: 0x18
    TEditorParaFormatProgress fParaFormatProgress;  // offset: 0x20
    slim_int fSizeFixedImageMinY;  // offset: 0x48
    slim_pix fTopTablePix;  // offset: 0x50
    TTreeTraverse fMeasureTableTrav;  // offset: 0x58
    slim_int fTableImageHeightNumer;  // offset: 0x68
    slim_int fTableImageHeightDenom;  // offset: 0x6c
    slim_int fTCellMinWidth;  // offset: 0x70
    slim_pix fClmnRndrngWidthCheckedFbPix;  // offset: 0x78
};

struct TEditorStyle_BlockDisplayEx_
{
public:
    TEditorStyle_Ex fBase;  // offset: 0x0
    slim_int fBackgroundAttachment;  // offset: 0x18
    slim_pix fBackgroundImage;  // offset: 0x20
    slim_int fBackgroundPosition[2];  // offset: 0x28
    slim_int fBackgroundPositionUnit[2];  // offset: 0x30
    slim_int fBackgroundRepeat;  // offset: 0x38
    TColor fBackgroundColor;  // offset: 0x3c
    TColor fBorderColor[4];  // offset: 0x40
    slim_int fBorderStyle[4];  // offset: 0x50
    slim_int fClip[4];  // offset: 0x60
    slim_int fVisibility;  // offset: 0x70
    TColor fOutlineColor;  // offset: 0x74
    slim_int fOutlineStyle;  // offset: 0x78
    slim_int fOutlineWidth;  // offset: 0x7c
    slim_int fOutlineOffset;  // offset: 0x80
};

struct TPageEditor_
{
public:
    TEditorTree fTree;  // offset: 0x0
    TPageEditorClass* fClass;  // offset: 0x28
    slim_int fEditorFlag;  // offset: 0x30
    TNetDoc* fNetDoc;  // offset: 0x38
    TBrowserPane* fPane;  // offset: 0x40
    TAWSPane fAWSPane;  // offset: 0x48
    TAWSInterface* fAWSInterface;  // offset: 0x50
    slim_pix fElementRoot;  // offset: 0x58
    slim_pix fContextRoot;  // offset: 0x60
    slim_pix fFirstScroll;  // offset: 0x68
    TPageLayout_* fPageLayout;  // offset: 0x70
    TPageDepot* fPageDepot;  // offset: 0x78
    slim_pix fFocusedPluginPix;  // offset: 0x80
    slim_pix fNextClickEventElementPix;  // offset: 0x88
    slim_pix fLastMouseDownPix;  // offset: 0x90
    slim_pix fLastMouseMovePix;  // offset: 0x98
    slim_pix fOmitDrawBGBoxPix;  // offset: 0xa0
    TEditorSelection fCurrentSelection;  // offset: 0xa8
    slim_pix fCursorPageInputPix;  // offset: 0xc8
    slim_pix fCursorPluginPix;  // offset: 0xd0
    slim_int fCursorContextShape;  // offset: 0xd8
    slim_opaque fCursorContextAux;  // offset: 0xe0
    slim_pix fFormattingContext;  // offset: 0xe8
    slim_int fDirtyContexts;  // offset: 0xf0
    TEditorFormatCtx fFormatCtx;  // offset: 0xf8
    TEditorStyleExVarBag fVarBag;  // offset: 0x178
    THash fHash;  // offset: 0x198
    slim_opaque fHashTable[23];  // offset: 0x1e0
    slim_int fColumnRenderingResizedWidth;  // offset: 0x298
    TContentString fContentString;  // offset: 0x2a0
};

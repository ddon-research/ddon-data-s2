#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../codec/codec.h"
#include "../basis/coll.h"
#include "../basis/guibase.h"

// Forward declarations
struct EventCommandProcList_;
struct TFontMetrics_;
struct TFontStyle_;
struct TOpaqueArray_;
struct TRect_;
struct TScreen_;
struct TSpecArray_;
struct TSpecList_;
struct TWWWPixelMapClassPool_;
struct TWWWPixelMap_;
struct iTFixedString_;
struct iTRegion_;
struct iTString_;
struct slim_opaque_;

// Declarations
struct TCursorShape_;
struct TCursorState_;
struct TEvent_;
struct TGUIStyle_;
struct TGraphics_;
struct TScrollBarStyle_;
struct TTableCompoCellInfo_;
struct TTableCompoMode_;
struct TWaveSystemPeerInterface_;
struct TWave_;
struct TWndBorderState_;
struct TWndClassHeader_;
struct TWndClass_;
struct TWndScrollState_;

// Type aliases from DWARF
using EventCommandProcList = EventCommandProcList_;
using slim_word = unsigned int;
using TColor = slim_word;
using TCursorShape = TCursorShape_;
using TSpecList = TSpecList_;
using TCursorShapeList = TSpecList;
using TCursorState = TCursorState_;
using TEvent = TEvent_;
using TFixedString = iTFixedString_* *;
using slim_int = int;
using TFont = slim_int;
using TFontMetrics = TFontMetrics_;
using TFontStyle = TFontStyle_;
using TGUIStyle = TGUIStyle_;
using TOpaqueArray = TOpaqueArray_;
using TRect = TRect_;
using TRegion = iTRegion_* *;
using TScreen = TScreen_;
using TScreenArray = TOpaqueArray;
using slim_opaque = slim_opaque_*;
using TScreenContext = slim_opaque;
using TScrollBarStyle = TScrollBarStyle_;
using TSpecArray = TSpecArray_;
using TSkinCache = TSpecArray;
using TString = iTString_* *;
using TWWWPixelMap = TWWWPixelMap_;
using TWWWPixelMapClassPool = TWWWPixelMapClassPool_;
using TWaveSystemPeerInterface = TWaveSystemPeerInterface_;
using slim_object = void*;
using TWnd = slim_object;
using TWndBorderState = TWndBorderState_;
using TWndClass = TWndClass_;
using TWndClassHandle = slim_int;
using TWndClassHeader = TWndClassHeader_;
using TWndScrollState = TWndScrollState_;
using slim_bool = unsigned int;
using WndBehaviorProc = slim_bool(*)(TWnd, TEvent*);
using slim_byte = unsigned char;
using slim_char = slim_byte;

struct TCursorShape_
{
public:
    slim_int fShape;  // offset: 0x0
    slim_int fHotspotX;  // offset: 0x4
    slim_int fHotspotY;  // offset: 0x8
    TWWWPixelMap* fPixelMap;  // offset: 0x10
    slim_opaque fData;  // offset: 0x18
};

struct TCursorState_
{
public:
    slim_int fMode;  // offset: 0x0
    slim_int fFlag;  // offset: 0x4
    slim_int fWidth;  // offset: 0x8
    slim_int fHeight;  // offset: 0xc
    slim_int fShowCount;  // offset: 0x10
    slim_int fCurrentShape;  // offset: 0x14
    slim_int fX;  // offset: 0x18
    slim_int fY;  // offset: 0x1c
};

struct TEvent_
{
public:
    slim_int fID;  // offset: 0x0
    TWnd fTarget;  // offset: 0x8
    slim_int fX;  // offset: 0x10
    slim_int fY;  // offset: 0x14
    slim_int fKeyCode;  // offset: 0x18
    slim_int fKeyChar;  // offset: 0x1c
    slim_int fModifiers;  // offset: 0x20
    slim_opaque fArg;  // offset: 0x28
};

struct TGraphics_
{
public:
    TScreen_* fScreen;  // offset: 0x0
    TFont fFont;  // offset: 0x8
    slim_int fCharset;  // offset: 0xc
    TColor fColor;  // offset: 0x10
    slim_int fXOrigin;  // offset: 0x14
    slim_int fYOrigin;  // offset: 0x18
    TRegion fVisibleRegion;  // offset: 0x20
    TRect fClipRect;  // offset: 0x28
    TColor(*fPenProc)(slim_opaque, slim_int, slim_int, slim_int);  // offset: 0x38
    slim_opaque fPenContext;  // offset: 0x40
    TFontMetrics fFontMetrics;  // offset: 0x48
};

struct TScrollBarStyle_
{
public:
    slim_int fScrollSize;  // offset: 0x0
    slim_int fSeparatorWidth;  // offset: 0x4
    slim_int fButtonBorder;  // offset: 0x8
    slim_int fKnobBorder;  // offset: 0xc
    TColor fScrollSeparatorColor;  // offset: 0x10
    TColor fScrollShaftColor;  // offset: 0x14
    TColor fScrollHighlightShaftColor;  // offset: 0x18
    TColor fScrollNoKnobShaftColor;  // offset: 0x1c
    TColor fScrollKnobColor;  // offset: 0x20
    TColor fScrollButtonColor;  // offset: 0x24
    TColor fScrollArrowColor;  // offset: 0x28
    TColor fScrollDimArrowColor;  // offset: 0x2c
    TColor fScrollCrossAreaColor;  // offset: 0x30
    slim_int fScrollShowButton;  // offset: 0x34
    slim_int fScrollKnobMinSize;  // offset: 0x38
    slim_bool fScrollAutoHideKnob;  // offset: 0x3c
    slim_int fScrollBarAlignment;  // offset: 0x40
    slim_int fScrollRepeatInitialDelay;  // offset: 0x44
    slim_int fScrollRepeatDelay;  // offset: 0x48
};

struct TTableCompoCellInfo_
{
public:
    slim_int fIndent;  // offset: 0x0
    slim_int fFlag;  // offset: 0x4
    slim_int fStringLength;  // offset: 0x8
    union
    {
    public:
        TString fTS;  // offset: 0x0
        slim_char* fSS;  // offset: 0x0
    } fString;  // offset: 0x10
    TWWWPixelMap* fImage;  // offset: 0x18
    TColor fBackgroundColor;  // offset: 0x20
    TColor fItemTextColor;  // offset: 0x24
};

struct TTableCompoMode_
{
public:
    slim_bool fDisableScrollBar;  // offset: 0x0
    slim_bool fNoHideHScrollBar;  // offset: 0x4
    slim_bool fNoHideVScrollBar;  // offset: 0x8
};

struct TWaveSystemPeerInterface_
{
public:
    slim_int(*fGetNextEvent)(TEvent*, slim_int);  // offset: 0x0
    slim_int(*fFindFont)(TScreenContext, slim_char*, TFontStyle*, slim_int);  // offset: 0x8
    void(*fGetFontInfo)(TScreenContext, slim_int, TFontMetrics*);  // offset: 0x10
    slim_int(*fGetTextWidth)(TScreenContext, slim_char*, slim_int, slim_int);  // offset: 0x18
    void(*fGetMousePos)(TScreenContext, slim_int*, slim_int*);  // offset: 0x20
    slim_int(*fGetModifiers)(TScreenContext);  // offset: 0x28
    slim_opaque(*fCreateCursorShape)(TScreenContext, void*, void*, slim_int, slim_int, slim_int, slim_int);  // offset: 0x30
    void(*fDisposeCursorShape)(TScreenContext, slim_opaque);  // offset: 0x38
    void(*fSetCursorShape)(TScreenContext, slim_opaque);  // offset: 0x40
    void(*fShowCursor)(TScreenContext, slim_bool);  // offset: 0x48
    void(*fSetCursorPos)(TScreenContext, slim_int, slim_int);  // offset: 0x50
};

struct TWndBorderState_
{
public:
    TWnd fWnd;  // offset: 0x0
    slim_bool fDragging;  // offset: 0x8
    slim_int fHit;  // offset: 0xc
    slim_int fStartX;  // offset: 0x10
    slim_int fStartY;  // offset: 0x14
    slim_int fX;  // offset: 0x18
    slim_int fY;  // offset: 0x1c
};

struct TWndClassHeader_
{
public:
    slim_int fOverridedClass;  // offset: 0x0
    TFixedString fClassName;  // offset: 0x8
    TWndClass* fWindowClass;  // offset: 0x10
};

struct TWndClass_
{
public:
    TWndClassHandle fMyClass;  // offset: 0x0
    TWndClassHandle fBaseClass;  // offset: 0x4
    slim_opaque fClassStyle;  // offset: 0x8
    slim_opaque fClassMode;  // offset: 0x10
    slim_int fAuxDataSize;  // offset: 0x18
    WndBehaviorProc fBehaviorProc;  // offset: 0x20
};

struct TWndScrollState_
{
public:
    TWnd fWnd;  // offset: 0x0
    slim_bool fDragging;  // offset: 0x8
    slim_bool fHorizontal;  // offset: 0xc
    slim_int fStartMinPos;  // offset: 0x10
    slim_int fStartMaxPos;  // offset: 0x14
    slim_int fStartPoint;  // offset: 0x18
    slim_int fStartLessShaftSize;  // offset: 0x1c
    slim_int fShaftSize;  // offset: 0x20
    slim_int fVirtualKnobSize;  // offset: 0x24
    slim_int fRepeating;  // offset: 0x28
    TRect fRepeatingRect;  // offset: 0x2c
};

struct TGUIStyle_
{
public:
    TColor fCompoFocusColor;  // offset: 0x0
    TColor fCompoNonFocusColor;  // offset: 0x4
    slim_int fFocusFrameThickness;  // offset: 0x8
    TColor fDesktopColor;  // offset: 0xc
    slim_int fKeyRepeatInitialDelay;  // offset: 0x10
    slim_int fKeyRepeatDelay;  // offset: 0x14
    TScrollBarStyle fScroll;  // offset: 0x18
};

struct TWave_
{
public:
    TString fFontFamily;  // offset: 0x0
    TFontStyle fFontStyle;  // offset: 0x8
    TFont fFont;  // offset: 0x14
    slim_int fCharset;  // offset: 0x18
    TGUIStyle fGUIStyle;  // offset: 0x1c
    TScreenArray fScreens;  // offset: 0x80
    TScreen* fPrimaryScreen;  // offset: 0x98
    TWWWPixelMapClassPool fWWWPixelMapClassPool;  // offset: 0xa0
    TWndClassHeader fWndClasses[48];  // offset: 0x888
    TWndClass fGenericWndClass;  // offset: 0xd08
    TWndClassHandle fGenericWndClassHandle;  // offset: 0xd30
    TWnd fWndTree;  // offset: 0xd38
    TWnd fActiveDesktopWnd;  // offset: 0xd40
    TWnd fActiveWnd;  // offset: 0xd48
    TWnd fFocusWnd;  // offset: 0xd50
    TWnd fCaptureWnd;  // offset: 0xd58
    TWnd fFrameCaptureWnd;  // offset: 0xd60
    slim_bool fCancelModalState;  // offset: 0xd68
    slim_opaque fCancelModalStateResult;  // offset: 0xd70
    TWndScrollState fScrollState;  // offset: 0xd78
    TWndBorderState fBorderState;  // offset: 0xdb8
    TCursorShapeList fCursorShapes;  // offset: 0xdd8
    TCursorState fCursorState;  // offset: 0xe08
    TCursorShape fCursorShape;  // offset: 0xe28
    slim_int fCursorDisplayed;  // offset: 0xe48
    TWWWPixelMap fCursorBackPixels;  // offset: 0xe50
    slim_bool fSuspending;  // offset: 0xea8
    TSpecList fEventQueueList;  // offset: 0xeb0
    TSpecList fWndTimerList;  // offset: 0xee0
    slim_int fWndTimerListSemaphore;  // offset: 0xf10
    slim_int fLastMouseMoveTime;  // offset: 0xf14
    slim_int fLastMouseMoveX;  // offset: 0xf18
    slim_int fLastMouseMoveY;  // offset: 0xf1c
    slim_int fMouseMoveRate;  // offset: 0xf20
    slim_bool fForcePeriodicMouseMove;  // offset: 0xf24
    slim_int fMainMouseButton;  // offset: 0xf28
    EventCommandProcList* fEventCommandProcList;  // offset: 0xf30
    slim_int fMaxPaintDelay;  // offset: 0xf38
    slim_int fLastPaintTime;  // offset: 0xf3c
    slim_int fLockScreen;  // offset: 0xf40
    slim_int fLastWndTimerCheckTime;  // offset: 0xf44
    slim_int fMinWndTimer;  // offset: 0xf48
    slim_bool(*fEventFilterProc)(TWave_*, TEvent*);  // offset: 0xf50
    slim_int(*fModalProgressProc)(TWave_*, slim_opaque);  // offset: 0xf58
    slim_opaque fModalProgressArg;  // offset: 0xf60
    void(*fScreenStateCallbackProc)(TWave_*, TScreen*, slim_int);  // offset: 0xf68
    slim_int fScreenStateCallbackMask;  // offset: 0xf70
    void(*fCalc3DColorProc)(TWave_*, TColor, slim_bool, TColor*, TColor*);  // offset: 0xf78
    TWaveSystemPeerInterface fPeerProc;  // offset: 0xf80
    TSkinCache fSkinCache;  // offset: 0xfd8
    slim_opaque* fClassContexts;  // offset: 0xff8
};

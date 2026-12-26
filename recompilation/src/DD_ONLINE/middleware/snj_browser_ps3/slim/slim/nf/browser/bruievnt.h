#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TBrowserPane_;
struct TBrowserWindow_;
struct TBrowser_;
struct slim_pix_;

// Declarations
struct TUIEventHandler_;
struct TUIEvent_;

// Type aliases from DWARF
using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using TBrowserWindow = TBrowserWindow_;
using slim_bool = unsigned int;
using UIEventHandler_FilterProc = slim_bool(*)(TUIEventHandler_*, TUIEvent_*);
using UIEventHandler_HandleProc = slim_bool(*)(TUIEventHandler_*, TUIEvent_*);
using slim_int = int;
using slim_pix = slim_pix_*;

struct TUIEventHandler_
{
public:
    TBrowser* fBrowser;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    UIEventHandler_FilterProc fDOMDefaultEventFilterProc[10];  // offset: 0x10
    UIEventHandler_FilterProc fAppDefaultEventFilterProc[10];  // offset: 0x60
    UIEventHandler_HandleProc fAppDefaultEventHandleProc[10];  // offset: 0xb0
    slim_pix fNextEventParamHolderPix;  // offset: 0x100
};

struct TUIEvent_
{
public:
    slim_int fListenerType;  // offset: 0x0
    TBrowser* fBrowser;  // offset: 0x8
    TBrowserWindow* fBrowserWindow;  // offset: 0x10
    TBrowserPane* fBrowserPane;  // offset: 0x18
    slim_pix fPix;  // offset: 0x20
    slim_pix fEventTargetPix;  // offset: 0x28
    slim_pix fParamHolderPix;  // offset: 0x30
    slim_int fEventType;  // offset: 0x38
    slim_int fEventFlag;  // offset: 0x3c
    slim_int fModifier;  // offset: 0x40
    slim_int fDetail;  // offset: 0x44
    union
    {
    public:
        struct
        {
        public:
            slim_int fKeyCode;  // offset: 0x0
            slim_int fKeyChar;  // offset: 0x4
        } KeyEvent;  // offset: 0x0
        struct
        {
        public:
            slim_int fButton;  // offset: 0x0
            slim_int fX;  // offset: 0x4
            slim_int fY;  // offset: 0x8
            slim_int fWheelDelta;  // offset: 0xc
        } MouseEvent;  // offset: 0x0
    } u;  // offset: 0x48
};

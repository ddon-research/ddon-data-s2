#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/wave/wave.h"

// Forward declarations
struct TBrowserCertDialogInfo_;
struct TTableCompoMode_;
struct TWWWPixelMap_;
struct iTCertList_;
struct iTListViewHandler_;
struct iTStandardBrowser_;
struct iTString_;
struct iTTabbedMenuHandler_;

// Declarations
struct TBrowserCertSubmenu_;
struct iTBrowserCertDialog_;

// Type aliases from DWARF
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using TBrowserCertDialogInfo = TBrowserCertDialogInfo_;
using TBrowserCertSubmenu = TBrowserCertSubmenu_;
using TCertList = iTCertList_* *;
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TString = iTString_* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTableCompoMode = TTableCompoMode_;
using TWWWPixelMap = TWWWPixelMap_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;

struct TBrowserCertSubmenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TBrowserCertDialog fBrowserCertDialog;  // offset: 0x10
};

struct iTBrowserCertDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fTableCompo;  // offset: 0x8
    TBrowserCertDialogInfo* fCertDialogInfo;  // offset: 0x10
    TListViewHandler fListViewHandler;  // offset: 0x18
    TCertList* fCertList;  // offset: 0x20
    slim_int fCertType;  // offset: 0x28
    TStandardBrowser fStandardBrowser;  // offset: 0x30
    TBrowserCertSubmenu* fBrowserCertSubmenu;  // offset: 0x38
    TWWWPixelMap* fCertValidNormalImage;  // offset: 0x40
    TWWWPixelMap* fCertValidSelctedImage;  // offset: 0x48
    TString* fStringBuffer;  // offset: 0x50
    slim_int fStringBufferLength;  // offset: 0x58
    TTableCompoMode fTableMode;  // offset: 0x5c
};

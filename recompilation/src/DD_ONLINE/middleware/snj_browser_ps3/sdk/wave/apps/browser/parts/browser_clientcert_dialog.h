#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/wave/wave.h"

// Forward declarations
struct TClientCertDialogInfo_;
struct TTableCompoMode_;
struct iTCertList_;
struct iTListViewHandler_;
struct iTStandardBrowser_;
struct iTString_;
struct iTTabbedMenuHandler_;

// Declarations
struct TClientCertSubmenu_;
struct iTClientCertDialog_;

// Type aliases from DWARF
using TCertList = iTCertList_* *;
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using TClientCertDialogInfo = TClientCertDialogInfo_;
using TClientCertSubmenu = TClientCertSubmenu_;
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TString = iTString_* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTableCompoMode = TTableCompoMode_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;

struct TClientCertSubmenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TClientCertDialog fClientCertDialog;  // offset: 0x10
};

struct iTClientCertDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fTableCompo;  // offset: 0x8
    TClientCertDialogInfo* fCertDialogInfo;  // offset: 0x10
    TListViewHandler fListViewHandler;  // offset: 0x18
    TCertList fCertList;  // offset: 0x20
    TStandardBrowser fStandardBrowser;  // offset: 0x28
    TClientCertSubmenu* fClientCertSubmenu;  // offset: 0x30
    TWnd fDeleteDialog;  // offset: 0x38
    TString* fStringBuffer;  // offset: 0x40
    slim_int fStringBufferLength;  // offset: 0x48
    TTableCompoMode fTableMode;  // offset: 0x4c
};

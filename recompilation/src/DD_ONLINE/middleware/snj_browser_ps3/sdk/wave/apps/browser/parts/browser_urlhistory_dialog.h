#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/wave/wave.h"

// Forward declarations
struct TTableCompoMode_;
struct TURLHistoryDialogInfo_;
struct iTListViewHandler_;
struct iTStandardBrowser_;
struct iTString_;
struct iTTabbedMenuHandler_;
struct iTURLHistory_;

// Declarations
struct TURLHistorySubmenu_;
struct iTURLHistoryDialog_;

// Type aliases from DWARF
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TString = iTString_* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTableCompoMode = TTableCompoMode_;
using iTURLHistory = iTURLHistory_;
using TURLHistory = iTURLHistory* *;
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using TURLHistoryDialogInfo = TURLHistoryDialogInfo_;
using TURLHistorySubmenu = TURLHistorySubmenu_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;

struct TURLHistorySubmenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TURLHistoryDialog fURLHistoryDialog;  // offset: 0x10
};

struct iTURLHistoryDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TURLHistory fURLHistory;  // offset: 0x8
    TURLHistoryDialogInfo* fURLHistoryDialogInfo;  // offset: 0x10
    TListViewHandler fListViewHandler;  // offset: 0x18
    TStandardBrowser fStandardBrowser;  // offset: 0x20
    TWnd fTableCompo;  // offset: 0x28
    TString* fURLStringBuffer;  // offset: 0x30
    slim_int fURLStringBufferLength;  // offset: 0x38
    TURLHistorySubmenu* fSubmenu;  // offset: 0x40
    TWnd fDeleteDialog;  // offset: 0x48
    TTableCompoMode fTableMode;  // offset: 0x50
};

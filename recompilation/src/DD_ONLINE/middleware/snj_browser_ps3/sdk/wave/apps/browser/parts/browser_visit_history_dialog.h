#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/wave/wave.h"

// Forward declarations
struct TBrowserVisit_;
struct TOpaqueArray_;
struct TTableCompoMode_;
struct TVisitHistoryDialogInfo_;
struct iTListViewHandler_;
struct iTStandardBrowser_;
struct iTString_;
struct iTTabbedMenuHandler_;

// Declarations
struct TVisitHistorySubmenu_;
struct iTVisitHistoryDialog_;

// Type aliases from DWARF
using TBrowserVisit = TBrowserVisit_;
using TOpaqueArray = TOpaqueArray_;
using TIntArray = TOpaqueArray;
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TString = iTString_* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTableCompoMode = TTableCompoMode_;
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using TVisitHistoryDialogInfo = TVisitHistoryDialogInfo_;
using TVisitHistorySubmenu = TVisitHistorySubmenu_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;

struct TVisitHistorySubmenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TVisitHistoryDialog fVisitHistoryDialog;  // offset: 0x10
};

struct iTVisitHistoryDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fTableCompo;  // offset: 0x8
    TWnd fURLText;  // offset: 0x10
    TVisitHistoryDialogInfo* fVisitHistoryDialogInfo;  // offset: 0x18
    TListViewHandler fListViewHandler;  // offset: 0x20
    TBrowserVisit* fVisitHistory;  // offset: 0x28
    TIntArray* fVisitHistoryIndices;  // offset: 0x30
    TStandardBrowser fStandardBrowser;  // offset: 0x38
    slim_bool fIsURLList;  // offset: 0x40
    TString* fURLStringBuffer;  // offset: 0x48
    slim_int fURLStringBufferLength;  // offset: 0x50
    TString* fTitleStringBuffer;  // offset: 0x58
    slim_int fTitleStringBufferLength;  // offset: 0x60
    TVisitHistorySubmenu* fSubmenu;  // offset: 0x68
    TWnd fVisitHistoryDeleteDialog;  // offset: 0x70
    TTableCompoMode fTableMode;  // offset: 0x78
};

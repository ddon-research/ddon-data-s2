#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/wave/wave.h"

// Forward declarations
struct TPageMemoDialogInfo_;
struct TPageMemoList_;
struct TTableCompoMode_;
struct TWWWPixelMap_;
struct iTListViewHandler_;
struct iTStandardBrowser_;
struct iTString_;
struct iTTabbedMenuHandler_;

// Declarations
struct TPageMemoSubmenu_;
struct iTPageMemoDialog_;

// Type aliases from DWARF
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using TPageMemoDialogInfo = TPageMemoDialogInfo_;
using TPageMemoList = TPageMemoList_;
using TPageMemoSubmenu = TPageMemoSubmenu_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using TString = iTString_* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTableCompoMode = TTableCompoMode_;
using TWWWPixelMap = TWWWPixelMap_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;

struct TPageMemoSubmenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TPageMemoDialog fPageMemoDialog;  // offset: 0x10
};

struct iTPageMemoDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fTableCompo;  // offset: 0x8
    TWnd fURLText;  // offset: 0x10
    TPageMemoDialogInfo* fPageMemoDialogInfo;  // offset: 0x18
    TListViewHandler fListViewHandler;  // offset: 0x20
    TPageMemoList* fPageMemoList;  // offset: 0x28
    TStandardBrowser fStandardBrowser;  // offset: 0x30
    TWWWPixelMap* fPageMemoLockNormalImage;  // offset: 0x38
    TWWWPixelMap* fPageMemoLockSelectedImage;  // offset: 0x40
    slim_bool fIsURLList;  // offset: 0x48
    TPageMemoSubmenu* fSubmenu;  // offset: 0x50
    TWnd fPageMemoEditDialog;  // offset: 0x58
    TWnd fPageMemoDeleteDialog;  // offset: 0x60
    TString* fURLStringBuffer;  // offset: 0x68
    slim_int fURLStringBufferLength;  // offset: 0x70
    TTableCompoMode fTableMode;  // offset: 0x74
};

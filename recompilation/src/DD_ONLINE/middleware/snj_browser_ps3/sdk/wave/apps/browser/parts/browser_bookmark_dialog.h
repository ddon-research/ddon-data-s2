#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../../slim/slim/basis/coll.h"
#include "../../../../../../../../generated/shared/pgthmbnl.h"
#include "../../../../../slim/slim/wave/wave.h"

// Forward declarations
struct TBookTree_;
struct TBookmarkDialogInfo_;
struct TPageThumbnailCacheKey_;
struct TPageThumbnail_;
struct TSpecList_;
struct TTableCompoMode_;
struct TWWWPixelMap_;
struct iTListViewHandler_;
struct iTPageThumbnailCache_;
struct iTStandardBrowser_;
struct iTTabbedMenuHandler_;

// Declarations
struct TBookmarkSubmenu_;
struct iTBookmarkDialog_;
struct iTBookmarkSubWndUserItem_;

// Type aliases from DWARF
using TBookTree = TBookTree_;
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using TBookmarkDialogInfo = TBookmarkDialogInfo_;
using iTBookmarkSubWndUserItem = iTBookmarkSubWndUserItem_;
using TBookmarkSubWndUserItem = iTBookmarkSubWndUserItem* *;
using TBookmarkSubmenu = TBookmarkSubmenu_;
using iTListViewHandler = iTListViewHandler_;
using TListViewHandler = iTListViewHandler* *;
using TPageThumbnail = TPageThumbnail_;
using TPageThumbnailCache = iTPageThumbnailCache_* *;
using TPageThumbnailCacheKey = TPageThumbnailCacheKey_;
using TSpecList = TSpecList_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTableCompoMode = TTableCompoMode_;
using TWWWPixelMap = TWWWPixelMap_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;

struct TBookmarkSubmenu_
{
public:
    TWnd fWnd;  // offset: 0x0
    TTabbedMenuHandler fMenuHandler;  // offset: 0x8
    TBookmarkDialog fBookmarkDialog;  // offset: 0x10
    slim_int fVindex;  // offset: 0x18
};

struct iTBookmarkDialog_
{
public:
    TWnd fWnd;  // offset: 0x0
    TWnd fTableCompo;  // offset: 0x8
    TWnd fURLText;  // offset: 0x10
    TBookmarkDialogInfo* fBookmarkDialogInfo;  // offset: 0x18
    TListViewHandler fListViewHandler;  // offset: 0x20
    TBookTree* fBookTree;  // offset: 0x28
    TStandardBrowser fStandardBrowser;  // offset: 0x30
    TWWWPixelMap* fBookmarkLockNormalImage;  // offset: 0x38
    TWWWPixelMap* fBookmarkLockSelectedImage;  // offset: 0x40
    slim_bool fIsURLList;  // offset: 0x48
    TBookmarkSubmenu* fSubmenuList;  // offset: 0x50
    TBookmarkSubmenu* fSubmenuVisual;  // offset: 0x58
    TWnd fBookmarkEditDialog;  // offset: 0x60
    TWnd fBookmarkDeleteDialog;  // offset: 0x68
    TSpecList fItemboxCompoList;  // offset: 0x70
    slim_int fItemboxPageNum;  // offset: 0xa0
    slim_int fItemboxLastPageNum;  // offset: 0xa4
    slim_bool fIsForcusSearch;  // offset: 0xa8
    slim_int fCurrentIndex;  // offset: 0xac
    slim_bool fIsVisual;  // offset: 0xb0
    TBookmarkSubWndUserItem fItemData;  // offset: 0xb8
    TPageThumbnailCache fThumbCache;  // offset: 0xc0
    TPageThumbnail fThumb;  // offset: 0xc8
    TPageThumbnailCacheKey fKey;  // offset: 0xe8
    slim_bool fMoveCaret;  // offset: 0xf0
    slim_int fSelectIndex;  // offset: 0xf4
    slim_int fFlag;  // offset: 0xf8
    TTableCompoMode fTableMode;  // offset: 0xfc
};

struct iTBookmarkSubWndUserItem_
{
public:
    TBookmarkDialog fTBookmark;  // offset: 0x0
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../slim/slim/nf/browser/brwfocus.h"
#include "../../../../slim/slim/codec/codec.h"
#include "../../../sdk/sup/focushdl.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "../../../../slim/slim/nf/queryfmt/queryfmt.h"

// Forward declarations
struct TDialogTemplate_;
struct TFocusHandler_;
struct TQueryFormatter_;
struct TRect_;
struct TSupFocusHandler_;
struct TWWWPixelMap_;
struct TWebDataManager_;
struct iTApplication_;
struct iTBookmarkDialog_;
struct iTBrowserCertDialog_;
struct iTBrowserMenu_;
struct iTCertInfoDialog_;
struct iTClientCertDialog_;
struct iTClientCertSelectDialog_;
struct iTDownloadDialog_;
struct iTEnterURLDialog_;
struct iTPageMemoDialog_;
struct iTTextSearchDialog_;
struct iTTitleArea_;
struct iTToolBar_;
struct iTTranslateDialog_;
struct iTURLHistoryDialog_;
struct iTURLHistory_;
struct iTVisitHistoryDialog_;
struct iTWebSearchDialog_;
struct slim_handle_;

// Declarations
struct iTStandardBrowser_;

// Type aliases from DWARF
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using iTBookmarkDialog = iTBookmarkDialog_;
using TBookmarkDialog = iTBookmarkDialog* *;
using iTBrowserCertDialog = iTBrowserCertDialog_;
using TBrowserCertDialog = iTBrowserCertDialog* *;
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
using iTCertInfoDialog = iTCertInfoDialog_;
using TCertInfoDialog = iTCertInfoDialog* *;
using iTClientCertDialog = iTClientCertDialog_;
using TClientCertDialog = iTClientCertDialog* *;
using iTClientCertSelectDialog = iTClientCertSelectDialog_;
using TClientCertSelectDialog = iTClientCertSelectDialog* *;
using TDialogTemplate = TDialogTemplate_;
using iTDownloadDialog = iTDownloadDialog_;
using TDownloadDialog = iTDownloadDialog* *;
using iTEnterURLDialog = iTEnterURLDialog_;
using TEnterURLDialog = iTEnterURLDialog* *;
using TFocusHandler = TFocusHandler_;
using iTPageMemoDialog = iTPageMemoDialog_;
using TPageMemoDialog = iTPageMemoDialog* *;
using TQueryFormatter = TQueryFormatter_;
using TRect = TRect_;
using TSupFocusHandler = TSupFocusHandler_;
using iTTextSearchDialog = iTTextSearchDialog_;
using TTextSearchDialog = iTTextSearchDialog* *;
using iTTitleArea = iTTitleArea_;
using TTitleArea = iTTitleArea* *;
using iTToolBar = iTToolBar_;
using TToolBar = iTToolBar* *;
using iTTranslateDialog = iTTranslateDialog_;
using TTranslateDialog = iTTranslateDialog* *;
using iTURLHistory = iTURLHistory_;
using TURLHistory = iTURLHistory* *;
using iTURLHistoryDialog = iTURLHistoryDialog_;
using TURLHistoryDialog = iTURLHistoryDialog* *;
using iTVisitHistoryDialog = iTVisitHistoryDialog_;
using TVisitHistoryDialog = iTVisitHistoryDialog* *;
using TWWWPixelMap = TWWWPixelMap_;
using TWebDataManager = TWebDataManager_;
using iTWebSearchDialog = iTWebSearchDialog_;
using TWebSearchDialog = iTWebSearchDialog* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_handle = slim_handle_*;

struct iTStandardBrowser_
{
public:
    TAppBrowser fAppBrowser;  // offset: 0x0
    TURLHistory fURLHistory;  // offset: 0x8
    TSupFocusHandler fFocusHandler;  // offset: 0x10
    TFocusHandler fFocusHandlerForTabFocus;  // offset: 0x58
    TFocusHandler fScrollHandler;  // offset: 0x98
    TQueryFormatter fWebSearchFormatter;  // offset: 0xd8
    TQueryFormatter fTranslationFormatter;  // offset: 0x118
    TWebDataManager* fWebDataManager;  // offset: 0x158
    TDialogTemplate* fDialogTemplate;  // offset: 0x160
    TDialogTemplate* fDmyDialogTemplate;  // offset: 0x168
    TWWWPixelMap* fWebDataNewInputImage;  // offset: 0x170
    TToolBar fToolBar;  // offset: 0x178
    TBrowserMenu fBrowserMenu;  // offset: 0x180
    TTitleArea fTitleArea;  // offset: 0x188
    TBookmarkDialog fBookmarkDialog;  // offset: 0x190
    TURLHistoryDialog fURLHistoryDialog;  // offset: 0x198
    TPageMemoDialog fPageMemoDialog;  // offset: 0x1a0
    TBrowserCertDialog fCertDialog;  // offset: 0x1a8
    TClientCertDialog fClientCertDialog;  // offset: 0x1b0
    TCertInfoDialog fCertInfoDialog;  // offset: 0x1b8
    TClientCertSelectDialog fClientCertSelectDialog;  // offset: 0x1c0
    TVisitHistoryDialog fVisitHistoryDialog;  // offset: 0x1c8
    TEnterURLDialog fEnterURLDialog;  // offset: 0x1d0
    TTextSearchDialog fTextSearchDialog;  // offset: 0x1d8
    TWebSearchDialog fWebSearchDialog;  // offset: 0x1e0
    TTranslateDialog fTranslateDialog;  // offset: 0x1e8
    TDownloadDialog fDownloadDialog;  // offset: 0x1f0
    TWnd fTabMenuButton;  // offset: 0x1f8
    TWnd fBackButton;  // offset: 0x200
    TWnd fForwardButton;  // offset: 0x208
    TWnd fPageLoadButton;  // offset: 0x210
    TWnd fHomeButton;  // offset: 0x218
    TWnd fURLButton;  // offset: 0x220
    TWnd fBookmarkButton;  // offset: 0x228
    TWnd fAddBookmarkButton;  // offset: 0x230
    TWnd fHistoryButton;  // offset: 0x238
    TWnd fVPOnButton;  // offset: 0x240
    TWnd fSearchButton;  // offset: 0x248
    TWnd fMenuButton;  // offset: 0x250
    TWnd fURLTextBox;  // offset: 0x258
    TWnd fConnectionIcon;  // offset: 0x260
    TWnd fConnectStateIcon;  // offset: 0x268
    TWnd fSSLIcon;  // offset: 0x270
    TWnd fToolBarIcon;  // offset: 0x278
    TWnd fURLJumpIcon;  // offset: 0x280
    TWnd fURLHistoryIcon;  // offset: 0x288
    TWnd fScrollIndicatorLeftIcon;  // offset: 0x290
    TWnd fScrollIndicatorUpIcon;  // offset: 0x298
    TWnd fScrollIndicatorDownIcon;  // offset: 0x2a0
    TWnd fScrollIndicatorRightIcon;  // offset: 0x2a8
    TWnd fVPMenu;  // offset: 0x2b0
    TWnd fBookmarkMenu;  // offset: 0x2b8
    TWnd fSearchMenu;  // offset: 0x2c0
    slim_handle fTabSelect;  // offset: 0x2c8
    slim_bool fIsDocStarted;  // offset: 0x2d0
    slim_bool fIsSecurePage;  // offset: 0x2d4
    TRect fContentAreaRect;  // offset: 0x2d8
    slim_bool fIsForDownload;  // offset: 0x2e8
    TWWWPixelMap fTilePixelMap;  // offset: 0x2f0
};

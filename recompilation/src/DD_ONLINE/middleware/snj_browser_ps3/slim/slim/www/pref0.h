#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTFixedString_;
struct iTString_;

// Declarations
struct TBrowserPref_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TString = iTString_* *;
using TURLString = TFixedString;
using slim_bool = unsigned int;
using slim_int = int;
using slim_fixed_point = slim_int;

struct TBrowserPref_
{
public:
    slim_bool fAccesskeyFocusOnlySubmitReset;  // offset: 0x0
    slim_bool fAllowHTTPandHTTPS;  // offset: 0x4
    slim_bool fAnimateImage;  // offset: 0x8
    slim_int fAnimationImageMaxLoops;  // offset: 0xc
    slim_int fAutoLoadImageBound;  // offset: 0x10
    slim_bool fAutoSetFocus;  // offset: 0x14
    slim_int fBlinkLimitTime;  // offset: 0x18
    slim_int fBlinkOffPeriod;  // offset: 0x1c
    slim_int fBlinkOnPeriod;  // offset: 0x20
    slim_int fBlockHeightPolicy;  // offset: 0x24
    slim_int fBlockquoteMargin_bottom;  // offset: 0x28
    slim_int fBlockquoteMargin_left;  // offset: 0x2c
    slim_int fBlockquoteMargin_right;  // offset: 0x30
    slim_int fBlockquoteMargin_top;  // offset: 0x34
    slim_int fCSSDisables;  // offset: 0x38
    slim_int fCSSMediaTypes;  // offset: 0x3c
    slim_int fCacheExpirePeriod;  // offset: 0x40
    slim_int fCacheMode;  // offset: 0x44
    slim_int fCacheProtectInMemoryCrisis;  // offset: 0x48
    slim_int fCanvasMarginHeight;  // offset: 0x4c
    slim_int fCanvasMarginWidth;  // offset: 0x50
    slim_int fContentParserMaxStayTime;  // offset: 0x54
    slim_int fContentPersistentMaxStayTime;  // offset: 0x58
    slim_int fCookieMode;  // offset: 0x5c
    slim_int fDNSMaxCacheEntries;  // offset: 0x60
    slim_int fDNSMaxRetry;  // offset: 0x64
    slim_int fDNSPort;  // offset: 0x68
    TString fDNSPrimary;  // offset: 0x70
    slim_int fDNSRetryInterval;  // offset: 0x78
    TString fDNSSecondary;  // offset: 0x80
    slim_int fDOMSettings;  // offset: 0x88
    slim_int fDaysToExpireVisits;  // offset: 0x8c
    TString fDefaultStyleSheet;  // offset: 0x90
    slim_int fDeleteImageBound;  // offset: 0x98
    slim_bool fDisableFilep;  // offset: 0x9c
    slim_bool fDisplayCompact;  // offset: 0xa0
    slim_bool fDisplayTable;  // offset: 0xa4
    slim_int fDocTypeMode;  // offset: 0xa8
    slim_int fDragThreshold;  // offset: 0xac
    slim_int fEditorDrawDelayPeriod;  // offset: 0xb0
    slim_int fEditorMaxStayTimeBG;  // offset: 0xb4
    slim_int fEditorMaxStayTimeFG;  // offset: 0xb8
    slim_bool fEnableBlink;  // offset: 0xbc
    slim_bool fEnableCanvasElement;  // offset: 0xc0
    slim_bool fEnableClientPull;  // offset: 0xc4
    slim_bool fEnableCursor;  // offset: 0xc8
    slim_bool fEnableEmbed;  // offset: 0xcc
    slim_bool fEnableFrameSet;  // offset: 0xd0
    slim_bool fEnableIECompatDOM;  // offset: 0xd4
    slim_bool fEnableIFrame;  // offset: 0xd8
    slim_bool fEnableImageDefaultAlt;  // offset: 0xdc
    slim_bool fEnableMarquee;  // offset: 0xe0
    slim_bool fEnableTabIndex;  // offset: 0xe4
    slim_bool fEnableUserScript;  // offset: 0xe8
    slim_int fFilepCharSet;  // offset: 0xec
    slim_bool fFitIntoPane;  // offset: 0xf0
    slim_int fFocusOutlineWidth;  // offset: 0xf4
    slim_int fFocusOutlineWidthForControl;  // offset: 0xf8
    slim_int fFocusOutlineWidthForIFrame;  // offset: 0xfc
    slim_int fFocusOutlineWidthForPlugin;  // offset: 0x100
    slim_int fFrameSetThumbnail;  // offset: 0x104
    slim_int fHTTPConnectTimeout;  // offset: 0x108
    slim_int fHTTPKeepAliveTimeout;  // offset: 0x10c
    slim_int fHTTPMaxPipelineRequests;  // offset: 0x110
    slim_int fHTTPMaxStreams;  // offset: 0x114
    slim_int fHTTPPort;  // offset: 0x118
    slim_int fHTTPReqTimeout;  // offset: 0x11c
    slim_int fHTTPRspTimeout;  // offset: 0x120
    slim_int fHTTPSPort;  // offset: 0x124
    slim_int fI18NArchLangSet;  // offset: 0x128
    slim_int fI18NAutoDetectLangSet;  // offset: 0x12c
    slim_int fI18NRequestedCharSet;  // offset: 0x130
    slim_int fImageDecodeMaxStayTime;  // offset: 0x134
    slim_int fImageDisables;  // offset: 0x138
    slim_fixed_point fImageMag;  // offset: 0x13c
    slim_bool fImageRectAlt;  // offset: 0x140
    slim_int fImageResizeAlgorithm;  // offset: 0x144
    slim_bool fIncrementalReflow;  // offset: 0x148
    slim_bool fJavaScriptAdjustTime;  // offset: 0x14c
    slim_int fJavaScriptSettings;  // offset: 0x150
    slim_bool fKeepResizedImage;  // offset: 0x154
    slim_bool fKinsoku;  // offset: 0x158
    slim_int fL1ContentSize;  // offset: 0x15c
    slim_int fL1Entries;  // offset: 0x160
    slim_int fL1TotalSize;  // offset: 0x164
    slim_int fL2ContentSize;  // offset: 0x168
    slim_int fL2Entries;  // offset: 0x16c
    slim_int fL2TotalSize;  // offset: 0x170
    slim_int fLineHeightPolicy;  // offset: 0x174
    slim_int fListMarkerPadding;  // offset: 0x178
    slim_bool fLoadPageAsIs;  // offset: 0x17c
    slim_fixed_point fMag;  // offset: 0x180
    slim_int fMaxActiveDecoders;  // offset: 0x184
    slim_int fMaxCookiesPerDomain;  // offset: 0x188
    slim_int fMaxHistories;  // offset: 0x18c
    slim_int fMaxImageDelayTime;  // offset: 0x190
    slim_int fMaxImageHeight;  // offset: 0x194
    slim_int fMaxImageWidth;  // offset: 0x198
    slim_int fMaxLenPerCookie;  // offset: 0x19c
    slim_int fMaxPageAuth;  // offset: 0x1a0
    slim_int fMaxPixelsPerDecodedPixelMap;  // offset: 0x1a4
    slim_int fMaxPixelsPerImage;  // offset: 0x1a8
    slim_int fMaxProxyAuth;  // offset: 0x1ac
    slim_int fMaxRedirect;  // offset: 0x1b0
    slim_int fMaxRequestBody;  // offset: 0x1b4
    slim_int fMaxRequestHeader;  // offset: 0x1b8
    slim_int fMaxStreams;  // offset: 0x1bc
    slim_int fMaxTotalContentsSize;  // offset: 0x1c0
    slim_int fMaxTotalCookies;  // offset: 0x1c4
    slim_int fMaxTotalCookiesLen;  // offset: 0x1c8
    slim_int fMaxVisits;  // offset: 0x1cc
    slim_int fMinImageDelayTime;  // offset: 0x1d0
    slim_int fMinSleepTimeInNetworking;  // offset: 0x1d4
    slim_bool fMobileLinkDiscovery;  // offset: 0x1d8
    slim_int fMultipleSelectDefaultSize;  // offset: 0x1dc
    TString fNavigatorAppCodeName;  // offset: 0x1e0
    TString fNavigatorAppMinorVersion;  // offset: 0x1e8
    TString fNavigatorAppName;  // offset: 0x1f0
    TString fNavigatorAppVersion;  // offset: 0x1f8
    TString fNavigatorBrowserLanguage;  // offset: 0x200
    TString fNavigatorCPUClass;  // offset: 0x208
    TString fNavigatorLanguage;  // offset: 0x210
    TString fNavigatorOSCPU;  // offset: 0x218
    slim_bool fNavigatorOnLine;  // offset: 0x220
    TString fNavigatorPlatform;  // offset: 0x228
    TString fNavigatorProduct;  // offset: 0x230
    TString fNavigatorProductSub;  // offset: 0x238
    TString fNavigatorSystemLanguage;  // offset: 0x240
    TString fNavigatorUserAgent;  // offset: 0x248
    TString fNavigatorUserLanguage;  // offset: 0x250
    TString fNavigatorVendor;  // offset: 0x258
    TString fNavigatorVendorSub;  // offset: 0x260
    TString fNoProxyHosts;  // offset: 0x268
    slim_bool fNotifyFrameSetState;  // offset: 0x270
    slim_int fNotifyInclError;  // offset: 0x274
    slim_int fNotifyStreamState;  // offset: 0x278
    slim_int fPDConfig;  // offset: 0x27c
    slim_int fPageMakerMaxStayTime;  // offset: 0x280
    slim_bool fPixelMapProtectInMemoryCrisis;  // offset: 0x284
    slim_bool fPriorityOverMetaHTTPEquiv_cache_control;  // offset: 0x288
    slim_bool fPriorityOverMetaHTTPEquiv_refresh;  // offset: 0x28c
    slim_bool fProgressiveOnlyDisplayed;  // offset: 0x290
    slim_int fProxyHTTPPort;  // offset: 0x294
    slim_int fProxyHTTPSPort;  // offset: 0x298
    TFixedString fProxyHost;  // offset: 0x2a0
    slim_int fQueryRequestInclMask;  // offset: 0x2a8
    slim_bool fQueryStartScript;  // offset: 0x2ac
    slim_bool fRememberFormValue;  // offset: 0x2b0
    slim_bool fRunJavaScript;  // offset: 0x2b4
    slim_int fSSLVersion;  // offset: 0x2b8
    slim_int fScriptDisables;  // offset: 0x2bc
    slim_int fScriptMaxStayTime;  // offset: 0x2c0
    slim_int fScriptTimeout;  // offset: 0x2c4
    slim_int fJSGCDelayPeriodOnProg;  // offset: 0x2c8
    slim_bool fSendCookie;  // offset: 0x2cc
    slim_bool fSendProxyKeepAlive;  // offset: 0x2d0
    slim_bool fSendReferer;  // offset: 0x2d4
    slim_bool fSimpleImagePlaceHolder;  // offset: 0x2d8
    slim_int fSingleSelectDefaultSize;  // offset: 0x2dc
    slim_int fSplitBltThreshold;  // offset: 0x2e0
    TURLString fStartPage;  // offset: 0x2e8
    slim_int fTabOrder;  // offset: 0x2f0
    slim_int fTabWidth;  // offset: 0x2f4
    slim_int fTableLayout;  // offset: 0x2f8
    slim_fixed_point fTextMag;  // offset: 0x2fc
    slim_int fTextareaCols;  // offset: 0x300
    slim_int fTextareaRows;  // offset: 0x304
    slim_bool fUTF8EncodedURL;  // offset: 0x308
    slim_bool fUseHTTP11OverProxy;  // offset: 0x30c
    slim_bool fUseHTTP11PipeLine;  // offset: 0x310
    slim_bool fUseIDN;  // offset: 0x314
    slim_bool fUseProxy;  // offset: 0x318
    TString fUserStyleSheet;  // offset: 0x320
    slim_int fWaitDecodeImage;  // offset: 0x328
    slim_bool fWaitStartMarquee;  // offset: 0x32c
    slim_int fWapMarqueeSpeedFast;  // offset: 0x330
    slim_int fWapMarqueeSpeedNormal;  // offset: 0x334
    slim_int fWapMarqueeSpeedSlow;  // offset: 0x338
    slim_int fWindowInherits;  // offset: 0x33c
    slim_int fWindowInheritsX;  // offset: 0x340
    slim_bool fWordWrap;  // offset: 0x344
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "ml/feed/atom.h"
#include "html.h"
#include "outline.h"
#include "parser.h"
#include "ml/feed/rss.h"
#include "txtparse.h"
#include "vwrparse.h"
#include "wwwbase.h"
#include "xmlparse.h"

// Forward declarations
struct TAnonymousParser_;
struct TAtomTransformer_;
struct TBrowserPane_;
struct TBrowser_;
struct TContentClass_;
struct TContentDeterminerClass_;
struct TContentParserClass_;
struct TContentParser_;
struct TInvokerInfo_;
struct TObjectAnyParser_;
struct TOutlineNameID_;
struct TPageOutlineClass_;
struct TPageOutline_;
struct TPlasticTextParser_;
struct TRSSTransformer_;
struct TTextHTMLParser_;
struct TViewerContentParser_;
struct TXMLContentParser_;
struct iTContent_;
struct iTFixedString_;
struct iTString_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
union TContentParserStore_;
struct TNetDocChainClass_;
struct TNetDocChain_;
struct TNetDocClass_;
struct TNetDocEvaluator_;
struct TNetDocProcessorClass_;
struct TNetDocScript_;
struct TNetDoc_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using TNetDoc = TNetDoc_;
using slim_int = int;
using slim_pix = slim_pix_*;
using NetDoc_NotifyMetainfoPoolProc = slim_bool(*)(TNetDoc*, slim_int, slim_pix);
using TOutlineNameID = TOutlineNameID_;
using PageOutline_ItemSizeProc = slim_int(*)(slim_int, TOutlineNameID*, slim_int);
using TAnonymousParser = TAnonymousParser_;
using TXMLContentParser = TXMLContentParser_;
using TAtomParser = TXMLContentParser;
using TAtomTransformer = TAtomTransformer_;
using TBrowser = TBrowser_;
using TBrowserPane = TBrowserPane_;
using TContent = iTContent_* *;
using TContentClass = TContentClass_;
using TContentDeterminerClass = TContentDeterminerClass_;
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TContentParserStore = TContentParserStore_;
using TFixedString = iTFixedString_* *;
using TInvokerInfo = TInvokerInfo_;
using TNetDocChain = TNetDocChain_;
using TNetDocChainClass = TNetDocChainClass_;
using TNetDocClass = TNetDocClass_;
using TNetDocEvaluator = TNetDocEvaluator_;
using TNetDocProcessorClass = TNetDocProcessorClass_;
using TNetDocScript = TNetDocScript_;
using TNetDoc_StartProcessorProc = slim_bool(*)(TNetDoc*);
using TObjectAnyParser = TObjectAnyParser_;
using TPageOutline = TPageOutline_;
using TPageOutlineClass = TPageOutlineClass_;
using TPlasticTextParser = TPlasticTextParser_;
using TRDFParser = TXMLContentParser;
using TRSSParser = TXMLContentParser;
using TRSSTransformer = TRSSTransformer_;
using TString = iTString_* *;
using TTextHTMLParser = TTextHTMLParser_;
using TURLString = TFixedString;
using TViewerContentParser = TViewerContentParser_;
using slim_opaque = slim_opaque_*;

union TContentParserStore_
{
public:
    TContentParser uContentParser;  // offset: 0x0
    TTextHTMLParser uTextHTMLParser;  // offset: 0x0
    TPlasticTextParser uTextPlainParser;  // offset: 0x0
    TObjectAnyParser uObjectAnyParser;  // offset: 0x0
    TViewerContentParser uViewerContentParser;  // offset: 0x0
    TAnonymousParser uAnonymousParser;  // offset: 0x0
    TXMLContentParser uXMLContentParser;  // offset: 0x0
    TRDFParser uRDFParser;  // offset: 0x0
    TRSSParser uRSSParser;  // offset: 0x0
    TRSSTransformer uRSSTransformer;  // offset: 0x0
    TAtomParser uAtomParser;  // offset: 0x0
    TAtomTransformer uAtomTransformer;  // offset: 0x0
};

struct TNetDocChainClass_
{
public:
    TNetDocClass* fNetDocClass;  // offset: 0x0
};

struct TNetDocClass_
{
public:
    slim_int fMaxNetDocs;  // offset: 0x0
    TNetDoc* fNetDoc;  // offset: 0x8
    TBrowser* fBrowser;  // offset: 0x10
    void* (*fAltAllocProc)(slim_int);  // offset: 0x18
    void(*fAltFreeProc)(void*);  // offset: 0x20
    TPageOutlineClass* fPageOutlineClass;  // offset: 0x28
    TContentClass* fContentClass;  // offset: 0x30
    TContentDeterminerClass* fDeterminerClass;  // offset: 0x38
};

struct TNetDocEvaluator_
{
public:
    TContentParserClass* fContentParserClass;  // offset: 0x0
    TNetDocProcessorClass* fNetDocProcessorClass;  // offset: 0x8
};

struct TNetDocProcessorClass_
{
public:
    TNetDoc_StartProcessorProc fStartProc;  // offset: 0x0
    PageOutline_ItemSizeProc fItemSizeProc;  // offset: 0x8
};

struct TNetDocScript_
{
public:
    slim_pix fPageThread;  // offset: 0x0
    TString fWrittenText;  // offset: 0x8
    slim_int fWrittenTextLen;  // offset: 0x10
};

struct TNetDoc_
{
public:
    TNetDocClass* fClass;  // offset: 0x0
    TNetDocChain* fNetDocChain;  // offset: 0x8
    slim_int fFlag;  // offset: 0x10
    TContent fContent;  // offset: 0x18
    TNetDocEvaluator* fEvaluator;  // offset: 0x20
    TURLString fBaseURL;  // offset: 0x28
    TFixedString fBaseTarget;  // offset: 0x30
    TContentParserStore fContentParserStore;  // offset: 0x38
    TPageOutline fPageOutline;  // offset: 0x628
    TNetDoc* fNext;  // offset: 0x1340
    TNetDoc* fPrev;  // offset: 0x1348
    slim_int fScriptDepth;  // offset: 0x1350
    TNetDocScript fScriptStack[4];  // offset: 0x1358
    TString fWrittenText;  // offset: 0x13b8
    slim_int fWrittenTextLen;  // offset: 0x13c0
    slim_int fWrittenTextCharSet;  // offset: 0x13c4
    slim_int fDocWriteExpired;  // offset: 0x13c8
    TURLString fWrittenTextURL;  // offset: 0x13d0
    slim_int fWrittenTextMIMEType;  // offset: 0x13d8
    TString fReplaceText;  // offset: 0x13e0
    slim_int fReplaceTextLen;  // offset: 0x13e8
    slim_pix fReplaceElement;  // offset: 0x13f0
    slim_opaque fReplaceRequester;  // offset: 0x13f8
    slim_int fReplaceType;  // offset: 0x1400
    slim_opaque fMetainfoPool;  // offset: 0x1408
    NetDoc_NotifyMetainfoPoolProc fNotifyMetainfoPoolProc;  // offset: 0x1410
    TInvokerInfo fInvokerInfo;  // offset: 0x1418
};

struct TNetDocChain_
{
public:
    TNetDocChainClass* fClass;  // offset: 0x0
    TNetDoc fFirstNetDoc;  // offset: 0x8
    TNetDoc* fLastNetDoc;  // offset: 0x1440
    TBrowserPane* fPane;  // offset: 0x1448
};

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "../basis/coll_s.h"
#include "pagemake.h"
#include "parser.h"
#include "../basis/reader.h"
#include "../basis/util.h"
#include "wwwbase.h"
#include "../basis/xxmltknz.h"

// Forward declarations
struct TContentParserClass_;
struct TContentParser_;
struct TElementStyleInitializer_;
union THTMLBox_;
struct THTMLElementInfo_;
struct THTMLTokenizerClass_;
struct THTMLTokenizer_;
struct TInvokerInfo_;
struct TPageMakerClass_;
struct TPageMaker_;
struct TReaderInput_;
struct TReader_;
struct TSpecFastArray_;
struct TTokenHandlerClass_;
struct TTokenHandler_;
struct TTreeTraverse_;
struct TTree_;
struct TVarLenBitFlag_;
struct TxxMLSchemaStore_;
struct TxxMLSchema_;
struct TxxMLToken_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct THTMLAttrBuilderClass_;
struct THTMLAttrBuilder_;
struct THTMLBoxHandlers_;
struct THTMLMutateManager_;
struct THTMLPageMakerClass_;
struct THTMLPageMakerCompactStylePref_;
struct THTMLPageMakerProgressState_;
struct THTMLPageMakerStylePref_;
struct THTMLPageMaker_;
struct THTMLTokenHandlerClass_;
struct THTMLTokenHandler_;
struct TObjectAnyParserClass_;
struct TObjectAnyParser_;
struct TTextHTMLParserClass_;
struct TTextHTMLParserProgressState_;
struct TTextHTMLParser_;

// Type aliases from DWARF
using slim_int = int;
using THTMLAttrBuilder = THTMLAttrBuilder_;
using THTMLElementInfo = THTMLElementInfo_;
using slim_pix = slim_pix_*;
using HTMLAttrBuilder_ReviseAttrsProc = slim_int(*)(THTMLAttrBuilder*, THTMLElementInfo*, slim_pix);
using THTMLPageMaker = THTMLPageMaker_;
using THTMLBox = THTMLBox_;
using HTMLBoxHandlers_HandleProc = slim_int(*)(THTMLPageMaker*, slim_pix, THTMLBox*);
using slim_bool = unsigned int;
using TElementStyleInitializer = TElementStyleInitializer_;
using HTMLPageMaker_CallDefaultStyleProc = slim_bool(*)(THTMLPageMaker*, slim_pix, THTMLBox*, TElementStyleInitializer*);
using HTMLPageMaker_InitStyleProc = slim_bool(*)(THTMLPageMaker*, slim_pix, THTMLBox*, TElementStyleInitializer*);
using HTMLPageMaker_NotifyDoneProc = void(*)(THTMLPageMaker*);
using slim_word = unsigned int;
using TColor = slim_word;
using TContentParser = TContentParser_;
using TContentParserClass = TContentParserClass_;
using TTreeTraverse = TTreeTraverse_;
using TDocTreeTraverse = TTreeTraverse;
using THTMLAttrBuilderClass = THTMLAttrBuilderClass_;
using THTMLBoxHandlers = THTMLBoxHandlers_;
using THTMLMutateManager = THTMLMutateManager_;
using THTMLPageMakerCompactStylePref = THTMLPageMakerCompactStylePref_;
using THTMLPageMakerProgressState = THTMLPageMakerProgressState_;
using THTMLPageMakerStylePref = THTMLPageMakerStylePref_;
using THTMLTokenHandler = THTMLTokenHandler_;
using THTMLTokenHandlerClass = THTMLTokenHandlerClass_;
using THTMLTokenizer = THTMLTokenizer_;
using THTMLTokenizerClass = THTMLTokenizerClass_;
using TInvokerInfo = TInvokerInfo_;
using TPageMaker = TPageMaker_;
using TPageMakerClass = TPageMakerClass_;
using TPageOutlineTraverse = TDocTreeTraverse;
using TReader = TReader_;
using TReaderInput = TReaderInput_;
using TSpecFastArray = TSpecFastArray_;
using TTextHTMLParser = TTextHTMLParser_;
using TTextHTMLParserClass = TTextHTMLParserClass_;
using TTextHTMLParserProgressState = TTextHTMLParserProgressState_;
using TTokenHandler = TTokenHandler_;
using TTokenHandlerClass = TTokenHandlerClass_;
using TTree = TTree_;
using TVarLenBitFlag = TVarLenBitFlag_;
using TxxMLToken = TxxMLToken_;
using TextHTMLParser_HandleTokenProc = slim_int(*)(TTextHTMLParser*, TxxMLToken*);
using TxxMLSchema = TxxMLSchema_;
using TxxMLSchemaStore = TxxMLSchemaStore_;
using slim_byte = unsigned char;
using slim_opaque = slim_opaque_*;
using slim_short = short;

struct THTMLAttrBuilderClass_
{
public:
    HTMLAttrBuilder_ReviseAttrsProc fReviseAttrs;  // offset: 0x0
    TxxMLSchemaStore* fSchemaStore;  // offset: 0x8
};

struct THTMLAttrBuilder_
{
public:
    THTMLAttrBuilderClass* fClass;  // offset: 0x0
    slim_bool fHasFSItem;  // offset: 0x8
    TSpecFastArray fAttrList;  // offset: 0x10
    TVarLenBitFlag fExistFlag;  // offset: 0x28
    slim_byte fBitField[32];  // offset: 0x38
    TxxMLSchema* fDefaultSchema;  // offset: 0x58
    slim_opaque fUserData;  // offset: 0x60
};

struct THTMLBoxHandlers_
{
public:
    struct
    {
    public:
        HTMLBoxHandlers_HandleProc fOpen;  // offset: 0x0
        HTMLBoxHandlers_HandleProc fClose;  // offset: 0x8
    } fRoot;  // offset: 0x0
    struct
    {
    public:
        HTMLBoxHandlers_HandleProc fOpen;  // offset: 0x0
        HTMLBoxHandlers_HandleProc fClose;  // offset: 0x8
    } fText;  // offset: 0x10
    struct
    {
    public:
        HTMLBoxHandlers_HandleProc fOpen;  // offset: 0x0
        HTMLBoxHandlers_HandleProc fClose;  // offset: 0x8
    } fElement;  // offset: 0x20
};

struct THTMLMutateManager_
{
public:
    TTree fTree;  // offset: 0x0
};

struct THTMLPageMakerCompactStylePref_
{
public:
    slim_int fCanvasVertMargin;  // offset: 0x0
    slim_int fCanvasVertMarginDenom;  // offset: 0x4
    slim_int fCanvasVertMarginUnit;  // offset: 0x8
    slim_int fCanvasHorzMargin;  // offset: 0xc
    slim_int fCanvasHorzMarginDenom;  // offset: 0x10
    slim_int fCanvasHorzMarginUnit;  // offset: 0x14
    slim_int fDDStartMargin;  // offset: 0x18
    slim_int fDDStartMarginDenom;  // offset: 0x1c
    slim_int fDDStartMarginUnit;  // offset: 0x20
    slim_int fDDStartPadding;  // offset: 0x24
    slim_int fDDStartPaddingDenom;  // offset: 0x28
    slim_int fDDStartPaddingUnit;  // offset: 0x2c
    slim_int fListStartMargin;  // offset: 0x30
    slim_int fListStartMarginDenom;  // offset: 0x34
    slim_int fListStartMarginUnit;  // offset: 0x38
    slim_int fListStartPadding;  // offset: 0x3c
    slim_int fListStartPaddingDenom;  // offset: 0x40
    slim_int fListStartPaddingUnit;  // offset: 0x44
    slim_int fListVertMargin;  // offset: 0x48
    slim_int fListVertMarginDenom;  // offset: 0x4c
    slim_int fListVertMarginUnit;  // offset: 0x50
    slim_int fPVertMargin;  // offset: 0x54
    slim_int fPVertMarginDenom;  // offset: 0x58
    slim_int fPVertMarginUnit;  // offset: 0x5c
    slim_int fPreVertMargin;  // offset: 0x60
    slim_int fPreVertMarginDenom;  // offset: 0x64
    slim_int fPreVertMarginUnit;  // offset: 0x68
    slim_int fBlockquoteVertMargin;  // offset: 0x6c
    slim_int fBlockquoteVertMarginDenom;  // offset: 0x70
    slim_int fBlockquoteVertMarginUnit;  // offset: 0x74
    slim_int fBlockquoteLeftMargin;  // offset: 0x78
    slim_int fBlockquoteLeftMarginDenom;  // offset: 0x7c
    slim_int fBlockquoteLeftMarginUnit;  // offset: 0x80
    slim_int fBlockquoteRightMargin;  // offset: 0x84
    slim_int fBlockquoteRightMarginDenom;  // offset: 0x88
    slim_int fBlockquoteRightMarginUnit;  // offset: 0x8c
    slim_int fH1VertMargin;  // offset: 0x90
    slim_int fH1VertMarginDenom;  // offset: 0x94
    slim_int fH1VertMarginUnit;  // offset: 0x98
    slim_int fH2VertMargin;  // offset: 0x9c
    slim_int fH2VertMarginDenom;  // offset: 0xa0
    slim_int fH2VertMarginUnit;  // offset: 0xa4
    slim_int fH3VertMargin;  // offset: 0xa8
    slim_int fH3VertMarginDenom;  // offset: 0xac
    slim_int fH3VertMarginUnit;  // offset: 0xb0
    slim_int fH4VertMargin;  // offset: 0xb4
    slim_int fH4VertMarginDenom;  // offset: 0xb8
    slim_int fH4VertMarginUnit;  // offset: 0xbc
    slim_int fH5VertMargin;  // offset: 0xc0
    slim_int fH5VertMarginDenom;  // offset: 0xc4
    slim_int fH5VertMarginUnit;  // offset: 0xc8
    slim_int fH6VertMargin;  // offset: 0xcc
    slim_int fH6VertMarginDenom;  // offset: 0xd0
    slim_int fH6VertMarginUnit;  // offset: 0xd4
};

struct THTMLPageMakerProgressState_
{
public:
    slim_int fStateFlag;  // offset: 0x0
    slim_int fState;  // offset: 0x4
    TPageOutlineTraverse fTraversePrepare;  // offset: 0x8
    TPageOutlineTraverse fTraverseCheck;  // offset: 0x18
    TPageOutlineTraverse fTraverseFormat;  // offset: 0x28
    slim_pix fCheckableBoxPix;  // offset: 0x38
    slim_int fCheckableBoxDir;  // offset: 0x40
    slim_pix fFormatableBoxPix;  // offset: 0x48
    slim_int fFormatableBoxDir;  // offset: 0x50
    slim_int fStopFormatCount;  // offset: 0x54
    slim_int fStopCheckCount;  // offset: 0x58
    slim_int fPseudoA;  // offset: 0x5c
    TColor fBasefontColor;  // offset: 0x60
    slim_int fBasefontSize;  // offset: 0x64
    TColor fBodyColor;  // offset: 0x68
    slim_pix fPartialParentPix;  // offset: 0x70
    slim_pix fPartialStartPix;  // offset: 0x78
    slim_pix fPartialEndPix;  // offset: 0x80
    slim_pix fUnformatParentPix;  // offset: 0x88
    slim_pix fUnformatStartPix;  // offset: 0x90
    slim_pix fUnformatEndPix;  // offset: 0x98
    slim_bool fDeleteElement;  // offset: 0xa0
    TPageOutlineTraverse fTraverseUnformat;  // offset: 0xa8
    TInvokerInfo fInvokerInfo;  // offset: 0xb8
};

struct THTMLPageMakerStylePref_
{
public:
    slim_int fDDStartMargin;  // offset: 0x0
    slim_int fDDStartMarginDenom;  // offset: 0x4
    slim_int fDDStartMarginUnit;  // offset: 0x8
    slim_int fDDStartPadding;  // offset: 0xc
    slim_int fDDStartPaddingDenom;  // offset: 0x10
    slim_int fDDStartPaddingUnit;  // offset: 0x14
    slim_int fListStartMargin;  // offset: 0x18
    slim_int fListStartMarginDenom;  // offset: 0x1c
    slim_int fListStartMarginUnit;  // offset: 0x20
    slim_int fListStartPadding;  // offset: 0x24
    slim_int fListStartPaddingDenom;  // offset: 0x28
    slim_int fListStartPaddingUnit;  // offset: 0x2c
    slim_int fListTopMargin;  // offset: 0x30
    slim_int fListBottomMargin;  // offset: 0x34
    slim_int fListVertMarginDenom;  // offset: 0x38
    slim_int fListVertMarginUnit;  // offset: 0x3c
    slim_int fPTopMargin;  // offset: 0x40
    slim_int fPBottomMargin;  // offset: 0x44
    slim_int fPVertMarginDenom;  // offset: 0x48
    slim_int fPVertMarginUnit;  // offset: 0x4c
    slim_int fPreTopMargin;  // offset: 0x50
    slim_int fPreBottomMargin;  // offset: 0x54
    slim_int fPreVertMarginDenom;  // offset: 0x58
    slim_int fPreVertMarginUnit;  // offset: 0x5c
    slim_int fBlockquoteTopMargin;  // offset: 0x60
    slim_int fBlockquoteTopMarginDenom;  // offset: 0x64
    slim_int fBlockquoteTopMarginUnit;  // offset: 0x68
    slim_int fBlockquoteBottomMargin;  // offset: 0x6c
    slim_int fBlockquoteBottomMarginDenom;  // offset: 0x70
    slim_int fBlockquoteBottomMarginUnit;  // offset: 0x74
    slim_int fBlockquoteLeftMargin;  // offset: 0x78
    slim_int fBlockquoteLeftMarginDenom;  // offset: 0x7c
    slim_int fBlockquoteLeftMarginUnit;  // offset: 0x80
    slim_int fBlockquoteRightMargin;  // offset: 0x84
    slim_int fBlockquoteRightMarginDenom;  // offset: 0x88
    slim_int fBlockquoteRightMarginUnit;  // offset: 0x8c
    slim_int fH1TopMargin;  // offset: 0x90
    slim_int fH1BottomMargin;  // offset: 0x94
    slim_int fH2TopMargin;  // offset: 0x98
    slim_int fH2BottomMargin;  // offset: 0x9c
    slim_int fH3TopMargin;  // offset: 0xa0
    slim_int fH3BottomMargin;  // offset: 0xa4
    slim_int fH4TopMargin;  // offset: 0xa8
    slim_int fH4BottomMargin;  // offset: 0xac
    slim_int fH5TopMargin;  // offset: 0xb0
    slim_int fH5BottomMargin;  // offset: 0xb4
    slim_int fH6TopMargin;  // offset: 0xb8
    slim_int fH6BottomMargin;  // offset: 0xbc
};

struct THTMLPageMaker_
{
public:
    TPageMaker fBase;  // offset: 0x0
    slim_int fPageMakerFlag;  // offset: 0x58
    slim_int fNextFormatTime;  // offset: 0x5c
    THTMLPageMakerProgressState* fCurrentState;  // offset: 0x60
    THTMLPageMakerProgressState fPrimaryState;  // offset: 0x68
    THTMLPageMakerProgressState fPartialState;  // offset: 0x140
    THTMLMutateManager fManager;  // offset: 0x218
};

struct THTMLTokenHandlerClass_
{
public:
    TTokenHandlerClass fBase;  // offset: 0x0
    TextHTMLParser_HandleTokenProc fHandleText;  // offset: 0x8
    TextHTMLParser_HandleTokenProc fHandleStartTag;  // offset: 0x10
    TextHTMLParser_HandleTokenProc fHandleEndTag;  // offset: 0x18
    TextHTMLParser_HandleTokenProc fHandleCDSect;  // offset: 0x20
    TextHTMLParser_HandleTokenProc fHandleDTD;  // offset: 0x28
    TextHTMLParser_HandleTokenProc fHandleComment;  // offset: 0x30
    TextHTMLParser_HandleTokenProc fHandlePI;  // offset: 0x38
    TextHTMLParser_HandleTokenProc fHandleReference;  // offset: 0x40
};

struct THTMLTokenHandler_
{
public:
    TTokenHandler fBase;  // offset: 0x0
};

struct TTextHTMLParserClass_
{
public:
    TContentParserClass fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0xf8
    THTMLTokenizerClass* fTokenizerClass;  // offset: 0x100
    THTMLTokenHandlerClass fTokenHandlerClass;  // offset: 0x108
    THTMLAttrBuilderClass fAttrBuilderClass;  // offset: 0x150
};

struct TTextHTMLParserProgressState_
{
public:
    slim_int fFlag;  // offset: 0x0
    slim_pix fWriterPix;  // offset: 0x8
    slim_int fTokenizerMode;  // offset: 0x10
    slim_short fModeTerminator;  // offset: 0x14
    slim_short fTableNests;  // offset: 0x16
    slim_short fPreNests;  // offset: 0x18
    slim_pix fFormPix;  // offset: 0x20
    slim_int fRewindOffset;  // offset: 0x28
};

struct TTextHTMLParser_
{
public:
    TContentParser fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x298
    slim_pix fWriterPix;  // offset: 0x2a0
    slim_pix fPartialRoot;  // offset: 0x2a8
    slim_short fModeTerminator;  // offset: 0x2b0
    slim_short fTableNests;  // offset: 0x2b2
    slim_short fPreNests;  // offset: 0x2b4
    slim_pix fFormPix;  // offset: 0x2b8
    THTMLTokenizer fTokenizer;  // offset: 0x2c0
    THTMLTokenHandler fTokenHandler;  // offset: 0x338
    TReader fReader;  // offset: 0x340
    TReaderInput fInput;  // offset: 0x358
    THTMLAttrBuilder fAttrBuilder;  // offset: 0x388
    slim_int fEOLs;  // offset: 0x3f0
    slim_int fRewindOffset;  // offset: 0x3f4
    slim_pix fNSMapRoot;  // offset: 0x3f8
    TxxMLSchema* fElementSchema;  // offset: 0x400
    TTextHTMLParserProgressState fSaveStorage;  // offset: 0x408
    slim_pix fScriptStatePix;  // offset: 0x438
};

struct THTMLPageMakerClass_
{
public:
    TPageMakerClass fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0xc8
    slim_bool fEnableScriptEngine;  // offset: 0xcc
    THTMLPageMakerStylePref fStylePref;  // offset: 0xd0
    THTMLPageMakerCompactStylePref fCompactStylePref;  // offset: 0x190
    THTMLBoxHandlers fPrepareHandlers;  // offset: 0x268
    THTMLBoxHandlers fCheckHandlers;  // offset: 0x298
    THTMLBoxHandlers fFormatHandlers;  // offset: 0x2c8
    HTMLPageMaker_InitStyleProc* fInitElementStyleProcTable;  // offset: 0x2f8
    slim_int fInitElementStyleProcTableSize;  // offset: 0x300
    HTMLPageMaker_InitStyleProc* fInitAttrStyleProcTable;  // offset: 0x308
    slim_int fInitAttrStyleProcTableSize;  // offset: 0x310
    HTMLPageMaker_CallDefaultStyleProc fCallDefaultStyleProc;  // offset: 0x318
    slim_int fDefaultBaseFontSize;  // offset: 0x320
    HTMLPageMaker_NotifyDoneProc fNotifyDoneProc;  // offset: 0x328
};

struct TObjectAnyParserClass_
{
public:
    TTextHTMLParserClass fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x160
};

struct TObjectAnyParser_
{
public:
    TTextHTMLParser fBase;  // offset: 0x0
};

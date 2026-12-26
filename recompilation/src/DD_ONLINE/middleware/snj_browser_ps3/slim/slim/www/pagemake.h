#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "editor.h"

// Forward declarations
struct TAWSInterface_;
struct TBrowserPane_;
struct TContentRequest_;
struct TEditorBeforeThis_;
struct TElementStyleInitializer_;
struct TInvokerInfo_;
struct TNetDoc_;
union TOutlineItem_;
struct TOutlineNameID_;
struct TPageEditor_;
struct TPageLayout_;
struct TPageOutline_;
struct iTFixedString_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TAnonymousPageMaker_;
struct TPageMakerClass_;
struct TPageMaker_;

// Type aliases from DWARF
using slim_int = int;
using TPageMaker = TPageMaker_;
using slim_pix = slim_pix_*;
using PageMaker_DoChainNodeProc = slim_int(*)(TPageMaker*, slim_pix, slim_pix, slim_pix);
using PageMaker_DoDeleteNodeProc = slim_int(*)(TPageMaker*, slim_pix);
using PageMaker_DoUnchainNodeProc = slim_int(*)(TPageMaker*, slim_pix);
using TInvokerInfo = TInvokerInfo_;
using PageMaker_InsertBeforeNodeProc = slim_int(*)(TPageMaker*, slim_pix, slim_pix, slim_pix, slim_pix, TInvokerInfo*);
using PageMaker_InsertElementProc = slim_int(*)(TPageMaker*, slim_pix, slim_int, slim_pix, slim_pix, TInvokerInfo*);
using slim_bool = unsigned int;
using slim_opaque = slim_opaque_*;
using PageMaker_IsRequestingMutationProc = slim_bool(*)(TPageMaker*, slim_opaque);
using TOutlineItem = TOutlineItem_;
using TFixedString = iTFixedString_* *;
using TURLString = TFixedString;
using PageMaker_IsValidURIProc = slim_bool(*)(TPageMaker*, slim_pix, TOutlineItem*, TURLString);
using PageMaker_IsWaitForFormatProc = slim_bool(*)(TPageMaker*, slim_pix);
using PageMaker_IsWaitForMutationProc = slim_bool(*)(TPageMaker*, slim_pix);
using PageMaker_NotifyCreateElementProc = slim_int(*)(TPageMaker*, slim_pix);
using TOutlineNameID = TOutlineNameID_;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using PageMaker_NotifyModifyAttributeProc = slim_int(*)(TPageMaker*, slim_pix, TOutlineNameID*, slim_char*, slim_int, TInvokerInfo*);
using PageMaker_QueryModifyAttributeProc = slim_int(*)(TPageMaker*, slim_pix, TOutlineNameID*, slim_int*);
using PageMaker_RemoveChildNodeProc = slim_int(*)(TPageMaker*, slim_pix, slim_pix, slim_pix, TInvokerInfo*);
using PageMaker_ReplaceChildNodeProc = slim_int(*)(TPageMaker*, slim_pix, slim_pix, slim_pix, slim_pix, TInvokerInfo*);
using PageMaker_ReplaceElementProc = slim_int(*)(TPageMaker*, slim_pix, slim_int, slim_pix, slim_opaque, TInvokerInfo*);
using PageMaker_RequestRePagemakeProc = slim_int(*)(TPageMaker*, slim_pix, slim_int);
using TAWSInterface = TAWSInterface_;
using TAWSPane = slim_opaque;
using TBrowserPane = TBrowserPane_;
using TContentRequest = TContentRequest_;
using TEditorBeforeThis = TEditorBeforeThis_;
using TElementStyleInitializer = TElementStyleInitializer_;
using TNetDoc = TNetDoc_;
using TPageEditor = TPageEditor_;
using TPageLayout = TPageLayout_;
using TPageMakerClass = TPageMakerClass_;
using TPageOutline = TPageOutline_;

struct TPageMakerClass_
{
public:
    slim_int fPageMakerType;  // offset: 0x0
    void(*fTidyProc)(TPageMaker*, slim_int);  // offset: 0x8
    slim_bool(*fStartProc)(TPageMaker*, TPageMakerClass*, TNetDoc*, TBrowserPane*);  // offset: 0x10
    slim_int(*fProgressProc)(TPageMaker*);  // offset: 0x18
    void(*fAbortProc)(TPageMaker*);  // offset: 0x20
    slim_bool(*fInitStyleProc)(TPageMaker*, slim_pix, TOutlineItem*, TElementStyleInitializer*);  // offset: 0x28
    slim_int(*fNotifyChangeContentProc)(TPageMaker*, TBrowserPane*, TContentRequest*, TInvokerInfo*, slim_bool*);  // offset: 0x30
    PageMaker_IsValidURIProc fIsValidURI;  // offset: 0x38
    slim_int(*fRegisterStyleProc)(TPageMaker*, slim_pix, slim_pix, slim_int);  // offset: 0x40
    slim_bool(*fRegisterClientPullProc)(TPageMaker*, slim_char*, slim_int, slim_int);  // offset: 0x48
    PageMaker_DoChainNodeProc fDoChainNodeProc;  // offset: 0x50
    PageMaker_DoUnchainNodeProc fDoUnchainNodeProc;  // offset: 0x58
    PageMaker_DoDeleteNodeProc fDoDeleteNodeProc;  // offset: 0x60
    PageMaker_InsertBeforeNodeProc fInsertBeforeNodeProc;  // offset: 0x68
    PageMaker_ReplaceChildNodeProc fReplaceChildNodeProc;  // offset: 0x70
    PageMaker_ReplaceElementProc fReplaceElementProc;  // offset: 0x78
    PageMaker_InsertElementProc fInsertElementProc;  // offset: 0x80
    PageMaker_RemoveChildNodeProc fRemoveChildNodeProc;  // offset: 0x88
    PageMaker_RequestRePagemakeProc fRequestRePagemakeProc;  // offset: 0x90
    PageMaker_QueryModifyAttributeProc fQueryModifyAttributeProc;  // offset: 0x98
    PageMaker_NotifyModifyAttributeProc fNotifyModifyAttributeProc;  // offset: 0xa0
    PageMaker_IsRequestingMutationProc fIsRequestingMutationProc;  // offset: 0xa8
    PageMaker_IsWaitForMutationProc fIsWaitForMutationProc;  // offset: 0xb0
    PageMaker_IsWaitForFormatProc fIsWaitForFormatProc;  // offset: 0xb8
    PageMaker_NotifyCreateElementProc fNotifyCreateElementProc;  // offset: 0xc0
};

struct TPageMaker_
{
public:
    TPageMakerClass_* fClass;  // offset: 0x0
    TNetDoc* fNetDoc;  // offset: 0x8
    TPageOutline* fPageOutline;  // offset: 0x10
    TBrowserPane_* fPane;  // offset: 0x18
    TPageLayout* fPageLayout;  // offset: 0x20
    TAWSPane fAWSPane;  // offset: 0x28
    TAWSInterface* fAWSInterface;  // offset: 0x30
    TPageEditor* fPageEditor;  // offset: 0x38
    TEditorBeforeThis fBeforeThis;  // offset: 0x40
};

struct TAnonymousPageMaker_
{
public:
    TPageMaker fBase;  // offset: 0x0
    slim_opaque fUserData;  // offset: 0x58
};

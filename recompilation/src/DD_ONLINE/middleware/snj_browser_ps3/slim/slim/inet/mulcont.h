#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "content.h"
#include "../basis/imsgtknz.h"
#include "../basis/reader.h"

// Forward declarations
struct TContentChannelClass_;
struct TContentClass_;
struct TContentRequest_;
struct TDataArena_;
struct TInetMsgTokenizerClass_;
struct TMultiContentInfo_;
struct TMultiContentItem_;
struct TTokenHandlerClass_;
struct TUserContentItem_;
struct iTContentSpec_;
struct iTMultiContentReviver_;
struct iTMultiContent_;
struct iTUserContent_;

// Declarations
struct TMIMEMPContentClass_;
struct TMIMEMPContentReviverClass_;
struct TMultiContentChannelClass_;
struct TMultiContentClass_;
struct TMultiContentReviverClass_;
struct TUserContentClass_;

// Type aliases from DWARF
using slim_bool = unsigned int;
using iTMultiContentReviver = iTMultiContentReviver_;
using MultiContentReviver_EqualProc = slim_bool(*)(iTMultiContentReviver*, iTMultiContentReviver*);
using slim_int = int;
using TMultiContentReviverClass = TMultiContentReviverClass_;
using iTMultiContent = iTMultiContent_;
using TMultiContentReviver = iTMultiContentReviver_* *;
using MultiContentReviver_NewProc = slim_int(*)(TMultiContentReviverClass*, iTMultiContent*, TMultiContentReviver*);
using TMultiContent = iTMultiContent_* *;
using MultiContentReviver_ReviveProc = slim_int(*)(iTMultiContentReviver*, TMultiContent*);
using MultiContentReviver_TidyProc = void(*)(iTMultiContentReviver*);
using MultiContent_AbortProc = void(*)(iTMultiContent*);
using TMultiContentInfo = TMultiContentInfo_;
using MultiContent_GetInfoProc = slim_int(*)(iTMultiContent*, TMultiContentInfo*);
using TContentRequest = TContentRequest_;
using TContentSpec = iTContentSpec_* *;
using MultiContent_NewContentSpecProc = slim_int(*)(iTMultiContent*, TContentRequest*, TContentSpec*);
using TMultiContentItem = TMultiContentItem_;
using MultiContent_TidyItemProc = void(*)(iTMultiContent*, TMultiContentItem*, slim_bool);
using MultiContent_TidyProc = void(*)(iTMultiContent*);
using MultiContent_UpdateContentSpecProc = slim_int(*)(iTMultiContent*, TContentSpec);
using TContentChannelClass = TContentChannelClass_;
using TContentClass = TContentClass_;
using TDataArena = TDataArena_;
using TInetMsgTokenizerClass = TInetMsgTokenizerClass_;
using TMIMEMPContentReviverClass = TMIMEMPContentReviverClass_;
using TMultiContentChannelClass = TMultiContentChannelClass_;
using TMultiContentClass = TMultiContentClass_;
using TTokenHandlerClass = TTokenHandlerClass_;
using TUserContentItem = TUserContentItem_;
using iTUserContent = iTUserContent_;
using UserContent_InitItemProc = slim_bool(*)(iTUserContent*, TUserContentItem*);

struct TMultiContentChannelClass_
{
public:
    TContentChannelClass fBase;  // offset: 0x0
};

struct TMultiContentClass_
{
public:
    TContentClass* fContentClass;  // offset: 0x0
    TDataArena* fArena;  // offset: 0x8
    slim_int fClassID;  // offset: 0x10
    TMultiContentChannelClass* fMultiContentChannelClass;  // offset: 0x18
    TMultiContentReviverClass* fReviverClass;  // offset: 0x20
    MultiContent_NewContentSpecProc fNewContentSpec;  // offset: 0x28
    MultiContent_TidyProc fTidy;  // offset: 0x30
    MultiContent_TidyItemProc fTidyItem;  // offset: 0x38
    MultiContent_UpdateContentSpecProc fUpdateContentSpec;  // offset: 0x40
    MultiContent_AbortProc fAbort;  // offset: 0x48
    MultiContent_GetInfoProc fGetInfo;  // offset: 0x50
};

struct TMultiContentReviverClass_
{
public:
    TMultiContentClass* fMultiContentClass;  // offset: 0x0
    MultiContentReviver_NewProc fNew;  // offset: 0x8
    MultiContentReviver_EqualProc fEqual;  // offset: 0x10
    MultiContentReviver_ReviveProc fRevive;  // offset: 0x18
    MultiContentReviver_TidyProc fTidy;  // offset: 0x20
};

struct TUserContentClass_
{
public:
    TMultiContentClass fBase;  // offset: 0x0
    slim_int fItemSize;  // offset: 0x58
    UserContent_InitItemProc fInitItem;  // offset: 0x60
};

struct TMIMEMPContentReviverClass_
{
public:
    TMultiContentReviverClass fBase;  // offset: 0x0
};

struct TMIMEMPContentClass_
{
public:
    TMultiContentClass fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x58
    slim_int fMaxStayTime;  // offset: 0x5c
    TInetMsgTokenizerClass fTokenizerClass;  // offset: 0x60
    TTokenHandlerClass fHandlerClass;  // offset: 0xa0
    TMIMEMPContentReviverClass fReviverClass;  // offset: 0xa8
};

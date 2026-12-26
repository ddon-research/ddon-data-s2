#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "memory_s.h"

// Forward declarations
struct TListItemHolder_;
struct TStdMemNode_;
struct TTreeItemHolder_;
struct slim_handle_;
struct slim_pix_;

// Declarations
struct TArray_;
struct TBag_;
struct TFastArray_;
struct TListVisit_;
struct TList_;
struct TTreeTraverse_;
struct TTreeVisit_;
struct TTree_;
struct TVarBag_;

// Type aliases from DWARF
using TBag = TBag_;
using TListItemHolder = TListItemHolder_;
using TStdMemNode = TStdMemNode_;
using TMemNode = TStdMemNode;
using TTreeItemHolder = TTreeItemHolder_;
using TVarBag = TVarBag_;
using slim_handle = slim_handle_*;
using slim_int = int;
using slim_pix = slim_pix_*;
using slim_short = short;

struct TArray_
{
public:
    TMemNode fBase;  // offset: 0x0
    slim_short fItemSize;  // offset: 0x10
    slim_short fHolderSize;  // offset: 0x12
    slim_short fHoldersPerPage;  // offset: 0x14
    slim_short fPagePadding;  // offset: 0x16
    slim_int fItems;  // offset: 0x18
};

struct TBag_
{
public:
    TMemNode fBase;  // offset: 0x0
    slim_short fHeaderSize;  // offset: 0x10
    slim_short fItemSize;  // offset: 0x12
    slim_short fHolderSize;  // offset: 0x14
    slim_short fHoldersPerPage;  // offset: 0x16
    slim_int fItems;  // offset: 0x18
    slim_int fAllocHint;  // offset: 0x1c
};

struct TFastArray_
{
public:
    TMemNode fBase;  // offset: 0x0
    slim_short fItemSize;  // offset: 0x10
    slim_short fSizeLog;  // offset: 0x12
    slim_int fItems;  // offset: 0x14
};

struct TListVisit_
{
public:
    slim_pix fIndex;  // offset: 0x0
    slim_handle fHandle;  // offset: 0x8
    TListItemHolder* fItemHolder;  // offset: 0x10
};

struct TList_
{
public:
    TBag fBase;  // offset: 0x0
    slim_pix fFirst;  // offset: 0x20
    slim_int fLength;  // offset: 0x28
};

struct TTreeTraverse_
{
public:
    slim_pix fPix;  // offset: 0x0
    slim_short fDirection;  // offset: 0x8
    slim_short fVisited;  // offset: 0xa
};

struct TTreeVisit_
{
public:
    slim_pix fIndex;  // offset: 0x0
    slim_handle fHandle;  // offset: 0x8
    TTreeItemHolder* fItemHolder;  // offset: 0x10
};

struct TVarBag_
{
public:
    TMemNode fBase;  // offset: 0x0
    slim_int fItems;  // offset: 0x10
    slim_short fHeaderSize;  // offset: 0x14
    slim_short fAllocHint;  // offset: 0x16
    slim_int fLastPage;  // offset: 0x18
};

struct TTree_
{
public:
    TVarBag fBase;  // offset: 0x0
    slim_pix fRoot;  // offset: 0x20
};

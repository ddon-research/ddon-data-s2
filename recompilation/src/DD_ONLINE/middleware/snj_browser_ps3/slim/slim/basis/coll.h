#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "coll_s.h"

// Forward declarations
struct TArray_;
struct TFastArray_;
struct TList_;
struct slim_handle_;
struct slim_opaque_;

// Declarations
struct THashTableNode_;
struct THash_;
struct TMultiTableHash_;
struct TOpaqueArray_;
struct TOpaqueList_;
struct TSpecArray_;
struct TSpecFastArray_;
struct TSpecList_;

// Type aliases from DWARF
using TArray = TArray_;
using TFastArray = TFastArray_;
using slim_bool = unsigned int;
using slim_opaque = slim_opaque_*;
using slim_int = int;
using THashEqualProc = slim_bool(*)(slim_opaque, slim_opaque, slim_opaque, slim_int);
using THashExtHashProc = slim_int(*)(slim_opaque);
using THashGetKeyProc = slim_opaque(*)(void*);
using THashItemHashProc = slim_int(*)(slim_opaque, slim_opaque);
using THashLockItemProc = void* (*)(slim_opaque, slim_opaque);
using THashTableNode = THashTableNode_;
using THashUnlockItemProc = void(*)(slim_opaque, slim_opaque);
using TList = TList_;
using slim_handle = slim_handle_*;
using slim_short = short;

struct THashTableNode_
{
public:
    slim_handle fHashTable;  // offset: 0x0
    slim_int fTableSize;  // offset: 0x8
    slim_int fTableSizeMask;  // offset: 0xc
    slim_int fLevel;  // offset: 0x10
    slim_int fItemCount;  // offset: 0x14
};

struct THash_
{
public:
    slim_short fTableOffset;  // offset: 0x0
    slim_short fTableSize;  // offset: 0x2
    slim_short fTableSizeMask;  // offset: 0x4
    slim_short fNextOffset;  // offset: 0x6
    slim_opaque fItemColl;  // offset: 0x8
    slim_opaque fKeyColl;  // offset: 0x10
    THashGetKeyProc fGetKeyProc;  // offset: 0x18
    THashItemHashProc fItemHashProc;  // offset: 0x20
    THashExtHashProc fExtHashProc;  // offset: 0x28
    THashEqualProc fEqualProc1;  // offset: 0x30
    THashLockItemProc fLockItemProc;  // offset: 0x38
    THashUnlockItemProc fUnlockItemProc;  // offset: 0x40
};

struct TMultiTableHash_
{
public:
    THashTableNode* fTableNode;  // offset: 0x0
    slim_short fMaxTableLevel;  // offset: 0x8
    slim_short fNextOffset;  // offset: 0xa
    slim_opaque fItemColl;  // offset: 0x10
    slim_opaque fKeyColl;  // offset: 0x18
    THashGetKeyProc fGetKeyProc;  // offset: 0x20
    THashItemHashProc fItemHashProc;  // offset: 0x28
    THashExtHashProc fExtHashProc;  // offset: 0x30
    THashEqualProc fEqualProc1;  // offset: 0x38
    THashLockItemProc fLockItemProc;  // offset: 0x40
    THashUnlockItemProc fUnlockItemProc;  // offset: 0x48
};

struct TOpaqueArray_
{
public:
    TFastArray fBase;  // offset: 0x0
};

struct TOpaqueList_
{
public:
    TList fBase;  // offset: 0x0
};

struct TSpecArray_
{
public:
    TArray fBase;  // offset: 0x0
};

struct TSpecFastArray_
{
public:
    TFastArray fBase;  // offset: 0x0
};

struct TSpecList_
{
public:
    TList fBase;  // offset: 0x0
};

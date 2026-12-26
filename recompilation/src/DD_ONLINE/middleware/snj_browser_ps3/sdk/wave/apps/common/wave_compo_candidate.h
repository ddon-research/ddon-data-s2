#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../slim/slim/basis/coll_s.h"
#include "../../../../slim/slim/basis/guibase.h"

// Forward declarations
struct TRect_;
struct TTree_;
struct iTString_;
struct slim_opaque_;

// Declarations
struct TCandidateCompoItemList_;
struct TCandidateCompoItem_;
struct TPreviousCaretInfo_;

// Type aliases from DWARF
using TRect = TRect_;
using TString = iTString_* *;
using TTree = TTree_;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct TCandidateCompoItemList_
{
public:
    TTree fBase;  // offset: 0x0
    slim_int fItems;  // offset: 0x28
};

struct TCandidateCompoItem_
{
public:
    TString fText;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    slim_int fTextWidth;  // offset: 0xc
    slim_int fLine;  // offset: 0x10
    TRect fRect;  // offset: 0x14
    slim_opaque fData;  // offset: 0x28
};

struct TPreviousCaretInfo_
{
public:
    slim_int fOriginCaretIndex;  // offset: 0x0
    slim_int fDestinationCaretIndex;  // offset: 0x4
    slim_int fKeyCode;  // offset: 0x8
};

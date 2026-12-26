#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../basis/coll_s.h"
#include "../../pagemake.h"

// Forward declarations
struct TPageMakerClass_;
struct TPageMaker_;
struct TTreeTraverse_;
struct slim_pix_;

// Declarations
struct TMetaPageMakerClass_;
struct TMetaPageMaker_;

// Type aliases from DWARF
using TTreeTraverse = TTreeTraverse_;
using TDocTreeTraverse = TTreeTraverse;
using TPageMaker = TPageMaker_;
using TPageMakerClass = TPageMakerClass_;
using TPageOutlineTraverse = TDocTreeTraverse;
using slim_int = int;
using slim_pix = slim_pix_*;

struct TMetaPageMakerClass_
{
public:
    TPageMakerClass fBase;  // offset: 0x0
};

struct TMetaPageMaker_
{
public:
    TPageMaker fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x58
    slim_pix fElementPix;  // offset: 0x60
    TPageOutlineTraverse fTrav;  // offset: 0x68
};

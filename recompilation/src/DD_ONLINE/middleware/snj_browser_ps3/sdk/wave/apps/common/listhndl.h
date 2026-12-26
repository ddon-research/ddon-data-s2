#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TTableCompoCellInfo_;
struct slim_opaque_;

// Declarations
struct TListViewInfo_;

// Type aliases from DWARF
using TTableCompoCellInfo = TTableCompoCellInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct TListViewInfo_
{
public:
    slim_int* fIndicatorIDArray;  // offset: 0x0
    slim_int fMaxPageNum;  // offset: 0x8
    slim_int* fNumKeyActionIDArray;  // offset: 0x10
    slim_int* fNumKeyNormalImageIDArray;  // offset: 0x18
    slim_int* fNumKeySelectedImageIDArray;  // offset: 0x20
    slim_int fItemNumPerPage;  // offset: 0x28
    slim_int fActiveIndicatorSkinID;  // offset: 0x2c
    slim_int fNonactiveIndicatorSkinID;  // offset: 0x30
    slim_int fNextPageActionID;  // offset: 0x34
    slim_int fPrevPageActionID;  // offset: 0x38
    slim_int fCloseActionID;  // offset: 0x3c
    slim_int fNextItemActionID;  // offset: 0x40
    slim_int fPrevItemActionID;  // offset: 0x44
    slim_int fExecuteActionID;  // offset: 0x48
    slim_int fOpenMenuActionID;  // offset: 0x4c
    slim_int* fColumnWidthArray;  // offset: 0x50
    slim_int fColumnNum;  // offset: 0x58
    slim_int fRowHeight;  // offset: 0x5c
    slim_int fCyclicNumCount;  // offset: 0x60
    slim_bool fNumKeyIsSelectOnly;  // offset: 0x64
    slim_bool fClickIsSelectOnly;  // offset: 0x68
    slim_bool fDisplayMenuColumn;  // offset: 0x6c
    slim_int fMenuColumnIndex;  // offset: 0x70
    slim_int fMenuNormalImageID;  // offset: 0x74
    slim_int fMenuSelectedImageID;  // offset: 0x78
    slim_int fTableCompoSkinID;  // offset: 0x7c
    slim_int fTableCompoBehaindSkinID;  // offset: 0x80
    slim_bool(*fTableCompoSetupProc)(TWnd, slim_int, slim_int, TTableCompoCellInfo*);  // offset: 0x88
    void(*fExecuteAtProc)(slim_opaque, slim_opaque, slim_int);  // offset: 0x90
    void(*fOpenMenuAtProc)(slim_opaque, slim_opaque, slim_int);  // offset: 0x98
    void(*fUpdateInfoAtProc)(slim_opaque, slim_opaque, slim_int);  // offset: 0xa0
    slim_int(*fItemNumProc)(slim_opaque, slim_opaque);  // offset: 0xa8
    void(*fCloseProc)(slim_opaque);  // offset: 0xb0
    void(*fProcessEmptyListProc)(slim_opaque);  // offset: 0xb8
};

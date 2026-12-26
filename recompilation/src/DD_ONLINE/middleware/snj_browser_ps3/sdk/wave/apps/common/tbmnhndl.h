#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TTabbedMenuPageInfo_;
struct iTTabbedMenuHandler_;
struct slim_opaque_;

// Declarations
struct TTabbedMenuInfo_;

// Type aliases from DWARF
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using TTabbedMenuPageInfo = TTabbedMenuPageInfo_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct TTabbedMenuInfo_
{
public:
    TTabbedMenuPageInfo* fPageInfoArray;  // offset: 0x0
    slim_int fPageNum;  // offset: 0x8
    slim_int fDialogID;  // offset: 0xc
    slim_int fButtonListID;  // offset: 0x10
    slim_int fHelpAreaID;  // offset: 0x14
    slim_int fActiveSkinID;  // offset: 0x18
    slim_int fNonactiveSkinID;  // offset: 0x1c
    slim_int fNextPageActionID;  // offset: 0x20
    slim_int fPrevPageActionID;  // offset: 0x24
    slim_int fNextItemActionID;  // offset: 0x28
    slim_int fPrevItemActionID;  // offset: 0x2c
    slim_int fCloseActionID;  // offset: 0x30
    slim_int fExecuteActionID;  // offset: 0x34
    slim_int* fNumKeyActionIDArray;  // offset: 0x38
    slim_int fRowNum;  // offset: 0x40
    slim_int fTextGap;  // offset: 0x44
    slim_bool fKeepMenuItemIndex;  // offset: 0x48
    void(*fHandleActionProc)(TTabbedMenuHandler, slim_int, slim_opaque);  // offset: 0x50
    void(*fSetupItemProc)(TTabbedMenuHandler, TWnd, slim_int, slim_opaque);  // offset: 0x58
    void(*fCloseProc)(TTabbedMenuHandler, slim_opaque);  // offset: 0x60
    void(*fGetHelpStringRscIDProc)(TTabbedMenuHandler, slim_int, slim_int, slim_opaque, slim_int*);  // offset: 0x68
};

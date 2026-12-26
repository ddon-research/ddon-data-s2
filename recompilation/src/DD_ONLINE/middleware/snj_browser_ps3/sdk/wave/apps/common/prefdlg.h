#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TEvent_;
struct TRepository_;
struct slim_opaque_;

// Declarations
struct TDecoPrefDialogItem_;
struct TDecoPrefDialogListItem_;
struct TDecoPrefDialog_;

// Type aliases from DWARF
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TEvent = TEvent_;
using TRepository = TRepository_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using WndBehaviorProc = slim_bool(*)(TWnd, TEvent*);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_opaque = slim_opaque_*;

struct TDecoPrefDialogItem_
{
public:
    slim_int fCompoID;  // offset: 0x0
    slim_char* fCollection;  // offset: 0x8
    slim_int fItemID;  // offset: 0x10
    slim_opaque fData;  // offset: 0x18
    slim_int fParam;  // offset: 0x20
};

struct TDecoPrefDialogListItem_
{
public:
    slim_int fValue;  // offset: 0x0
    slim_int fLabelID;  // offset: 0x4
};

struct TDecoPrefDialog_
{
public:
    slim_int fRscID;  // offset: 0x0
    TRepository* fRepository;  // offset: 0x8
    TWnd fDialog;  // offset: 0x10
    TDecoPrefDialogItem* fItems;  // offset: 0x18
    slim_int fItemLen;  // offset: 0x20
    WndBehaviorProc fDialogWBP;  // offset: 0x28
    slim_opaque fUserData;  // offset: 0x30
};

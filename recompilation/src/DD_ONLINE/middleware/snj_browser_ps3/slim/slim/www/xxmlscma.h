#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TToken_;
struct TxxMLAttrInfo_;
struct TxxMLElementInfo_;
struct TxxMLItem_;
struct slim_split_ss_;

// Declarations
struct TxxMLInfo_;
struct TxxMLSchemaStore_;
struct TxxMLSchema_;

// Type aliases from DWARF
using TToken = TToken_;
using TxxMLAttrInfo = TxxMLAttrInfo_;
using TxxMLElementInfo = TxxMLElementInfo_;
using TxxMLInfo = TxxMLInfo_;
using TxxMLItem = TxxMLItem_;
using TxxMLSchema = TxxMLSchema_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_split_ss = slim_split_ss_;
using xxMLInfo_AttrValInfoProc = slim_int(*)(TxxMLInfo*, TxxMLItem*, TxxMLInfo*, TxxMLItem*, slim_char*, slim_int);
using xxMLInfo_CheckSpecialAttrProc = slim_int(*)(TxxMLInfo*, TxxMLItem*, TxxMLInfo*, TxxMLItem*, slim_int*);
using xxMLInfo_GetItemTokenProc = TToken* (*)(TxxMLInfo*, TxxMLItem*, slim_split_ss*);
using xxMLInfo_LockItemSSProc = slim_bool(*)(TxxMLInfo*, TxxMLItem*, slim_split_ss*);
using xxMLInfo_UnlockItemSSProc = void(*)(TxxMLInfo*, TxxMLItem*);
using xxMLSchema_FindAttribute2ByXProc = slim_int(*)(TxxMLSchema*, slim_char*, slim_int, slim_char*, slim_int, TxxMLSchema*, slim_char*, slim_int, slim_char*, slim_int, TxxMLSchema* *, TxxMLAttrInfo* *);
using xxMLSchema_FindAttributeByXProc = TxxMLAttrInfo* (*)(slim_char*, slim_int, slim_char*, slim_int);
using xxMLSchema_FindElementByXProc = TxxMLElementInfo* (*)(slim_char*, slim_int);
using xxMLSchema_IsKnownXProc = slim_bool(*)(slim_char*, slim_int);

struct TxxMLInfo_
{
public:
    slim_int fxxMLID;  // offset: 0x0
    slim_int fFlag;  // offset: 0x4
    xxMLInfo_GetItemTokenProc fGetElementInfoProc;  // offset: 0x8
    xxMLInfo_LockItemSSProc fLockElementProc;  // offset: 0x10
    xxMLInfo_UnlockItemSSProc fUnlockElementProc;  // offset: 0x18
    xxMLInfo_GetItemTokenProc fGetAttrInfoProc;  // offset: 0x20
    xxMLInfo_LockItemSSProc fLockAttrProc;  // offset: 0x28
    xxMLInfo_UnlockItemSSProc fUnlockAttrProc;  // offset: 0x30
    xxMLInfo_CheckSpecialAttrProc fCheckSpecialAttrProc;  // offset: 0x38
    xxMLInfo_AttrValInfoProc fAttrValInfoProc;  // offset: 0x40
    TxxMLSchema* fDefaultSchema;  // offset: 0x48
};

struct TxxMLSchema_
{
public:
    slim_int fSchemaID;  // offset: 0x0
    slim_int fxxMLID;  // offset: 0x4
    xxMLSchema_FindElementByXProc fFindElementByX;  // offset: 0x8
    xxMLSchema_FindAttributeByXProc fFindAttrByX;  // offset: 0x10
    xxMLSchema_FindAttribute2ByXProc fFindAttr2ByX;  // offset: 0x18
    xxMLSchema_IsKnownXProc fIsKnownNameSpaceProc;  // offset: 0x20
    xxMLSchema_IsKnownXProc fIsKnownPublicIDProc;  // offset: 0x28
};

struct TxxMLSchemaStore_
{
public:
    TxxMLInfo fAnonInfo;  // offset: 0x0
    TxxMLInfo fUnknownInfo;  // offset: 0x50
    TxxMLInfo fInfo[24];  // offset: 0xa0
    TxxMLSchema fUnknownSchema;  // offset: 0x820
    slim_int fSchemaLength;  // offset: 0x850
    TxxMLSchema fSchema[32];  // offset: 0x858
};

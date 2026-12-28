#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

namespace nItem {
    enum E_STORAGE_TYPE
    {
        STORAGE_TYPE_INVALID = 0,
        STORAGE_TYPE_TOP = 1,
        STORAGE_TYPE_BAG_USE = 1,
        STORAGE_TYPE_BAG_MATERIAL = 2,
        STORAGE_TYPE_BAG_EQUIP = 3,
        STORAGE_TYPE_NO_USE_0 = 4,
        STORAGE_TYPE_NO_USE_1 = 5,
        STORAGE_TYPE_NO_USE_2 = 6,
        STORAGE_TYPE_KEY = 7,
        STORAGE_TYPE_REWARD = 8,
        STORAGE_TYPE_NO_USE_3 = 9,
        STORAGE_TYPE_NO_USE_4 = 10,
        STORAGE_TYPE_CHAR_EQUIP = 11,
        STORAGE_TYPE_PAWN_EQUIP = 12,
        STORAGE_TYPE_BAG_JOB = 13,
        STORAGE_TYPE_NO_USE_5 = 14,
        STORAGE_TYPE_POST = 15,
        STORAGE_TYPE_STORAGE_ALL = 16,
        STORAGE_TYPE_STORAGE_EX1_ALL = 17,
        STORAGE_TYPE_NO_USE_6 = 18,
        STORAGE_TYPE_CHAR_VISUAL_EQUIP = 19,
        STORAGE_TYPE_PAWN_VISUAL_EQUIP = 20,
        STORAGE_TYPE_OLD_TEMPORARY_USE_BAG = 21,
        STORAGE_TYPE_CRAFT_RECIPE = 22,
        STORAGE_TYPE_TEMPORARY_USE_BAG = 23,
        STORAGE_TYPE_PROFILE_BG = 24,
        STORAGE_TYPE_EDIT_PARTS = 25,
        STORAGE_TYPE_EMOTION = 26,
        STORAGE_TYPE_ABILITY = 27,
        STORAGE_TYPE_PAWN_TALK = 28,
        STORAGE_TYPE_BAGGAGE = 29,
        STORAGE_TYPE_BAGGAGE_FREE = 30,
        STORAGE_TYPE_BAGGAGE_RENTAL01 = 31,
        STORAGE_TYPE_FURNITURE = 32,
        STORAGE_TYPE_BAGGAGE_RENTAL02 = 33,
        STORAGE_TYPE_MAX = 34,
        STORAGE_TYPE_NUM = 33,
        STORAGE_TYPE_GROUP_BAG = 220,
        STORAGE_TYPE_GROUP_STORAGE = 221,
        STORAGE_TYPE_GROUP_ASSETS = 222,
        STORAGE_TYPE_GROUP_USABLE = 223,
        STORAGE_TYPE_GROUP_ALL_USABLE = 224,
    };
}  // namespace nItem

// Declarations
class CDataC2SChangeCharacterEquipInfo;
class CDataChangeEquipJobItem;
class CDataCharacterItemSlotInfo;
class CDataEquipBindNotice;
class CDataEquipElementParam;
class CDataEquipItemInfo;
class CDataEquipJobItem;
class CDataEquipPreset;
class CDataFurnitureLayout;
class CDataFurnitureLayoutData;
class CDataFurnitureRecipe;
class CDataGameItemStorage;
class CDataGameItemStorageInfo;
class CDataItemEquipElement;
class CDataItemList;
class CDataItemUIDList;
class CDataItemUpdateResult;
class CDataJewelryEquipLimit;
class CDataMoveItemUID;
class CDataMoveItemUIDFromTo;
class CDataMoveSlotItem;
class CDataMoveSlotItemResult;
class CDataPresetEquipInfo;
class CDataS2CCharacterEquipInfo;
class CDataS2CPawnEquipInfo;
class CDataStorageItemUIDList;

// Type aliases from DWARF
using CGameItemStorage = CDataGameItemStorage;
using CItemList = CDataItemList;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataC2SChangeCharacterEquipInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataC2SChangeCharacterEquipInfo();
    explicit CDataC2SChangeCharacterEquipInfo(const char* in_strEquipItemUID, u8 in_EquipCategory, u8 in_EquipType);
public:
    MtString m_wstrEquipItemUID;  // offset: 0x8
    u8 m_ucEquipCategory;  // offset: 0x10
    u8 m_ucEquipType;  // offset: 0x11
    static MyDTI DTI;
};

class CDataChangeEquipJobItem : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataChangeEquipJobItem();
    explicit CDataChangeEquipJobItem(const char* in_strEquipJobItemUID, u8 in_EquipSlotNo);
public:
    MtString m_wstrEquipJobItemUID;  // offset: 0x8
    u8 m_ucEquipSlotNo;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCharacterItemSlotInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataCharacterItemSlotInfo();
    explicit CDataCharacterItemSlotInfo(u8, u16);
public:
    u8 m_ucStorageType;  // offset: 0x8
    u16 m_usSlotMax;  // offset: 0xa
    static MyDTI DTI;
};

class CDataEquipBindNotice : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataEquipBindNotice();
    explicit CDataEquipBindNotice(const char*, b8, u8, u16, u32, u32);
public:
    MtString m_wstrUID;  // offset: 0x8
    b8 m_bBind;  // offset: 0x10
    u8 m_ucStorageType;  // offset: 0x11
    u16 m_usSlotNo;  // offset: 0x12
    u32 m_unEquipCharacterID;  // offset: 0x14
    u32 m_unEquipPawnID;  // offset: 0x18
    static MyDTI DTI;
};

class CDataEquipElementParam : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataEquipElementParam();
    explicit CDataEquipElementParam(u8 in_SlotNo, u32 in_ItemID);
public:
    u8 m_ucSlotNo;  // offset: 0x8
    u32 m_unItemID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataEquipItemInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataEquipItemInfo();
    explicit CDataEquipItemInfo(u8, u8, u32, u8, u8, const MtTypedArray<CDataEquipElementParam>&);
public:
    u8 m_ucEquipType;  // offset: 0x8
    u8 m_ucEquipSlot;  // offset: 0x9
    u32 m_unItemID;  // offset: 0xc
    u8 m_ucColor;  // offset: 0x10
    u8 m_ucPlusValue;  // offset: 0x11
    MtTypedArray<CDataEquipElementParam> m_EquipElementParamList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataEquipJobItem : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataEquipJobItem();
    explicit CDataEquipJobItem(u32, u8);
public:
    u32 m_unJobItemID;  // offset: 0x8
    u8 m_ucEquipSlotNo;  // offset: 0xc
    static MyDTI DTI;
};

class CDataFurnitureLayout : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataFurnitureLayout();
    explicit CDataFurnitureLayout(u32, u32, u8);
public:
    u32 m_unItemID;  // offset: 0x8
    u32 m_unOmID;  // offset: 0xc
    u8 m_ucLayoutID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataFurnitureLayoutData : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataFurnitureLayoutData();
    explicit CDataFurnitureLayoutData(u32, u8);
public:
    u32 m_unItemID;  // offset: 0x8
    u8 m_ucLayoutID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataFurnitureRecipe : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataFurnitureRecipe();
    explicit CDataFurnitureRecipe(u32, u32, u32);
public:
    u32 m_unRecipeID;  // offset: 0x8
    u32 m_unItemID;  // offset: 0xc
    u32 m_unFurnitureItemID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataGameItemStorage : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataGameItemStorage();
    explicit CDataGameItemStorage(u8 in_StorageType);
public:
    u8 m_ucStorageType;  // offset: 0x8
    static MyDTI DTI;
};

class CDataGameItemStorageInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataGameItemStorageInfo();
    explicit CDataGameItemStorageInfo(const CGameItemStorage&, u16, u16);
public:
    CGameItemStorage m_GameItemStorage;  // offset: 0x8
    u16 m_usUsedSlotNum;  // offset: 0x18
    u16 m_usMaxSlotNum;  // offset: 0x1a
    static MyDTI DTI;
};

class CDataItemEquipElement : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataItemEquipElement();
    explicit CDataItemEquipElement(const char*, const MtTypedArray<CDataEquipElementParam>&);
public:
    MtString m_wstrItemUID;  // offset: 0x8
    MtTypedArray<CDataEquipElementParam> m_EquipElementList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataItemList : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataItemList();
    explicit CDataItemList(u8, u16, const char*, u32, u32, u32, u32, u32, u8, const MtTypedArray<CDataEquipElementParam>&, u8, b8);
public:
    u8 m_ucStorageType;  // offset: 0x8
    u16 m_usSlotNo;  // offset: 0xa
    MtString m_wstrUID;  // offset: 0x10
    u32 m_unItemID;  // offset: 0x18
    u32 m_unItemNum;  // offset: 0x1c
    u32 m_unEquipCharacterID;  // offset: 0x20
    u32 m_unEquipPawnID;  // offset: 0x24
    u32 m_unEquipPoint;  // offset: 0x28
    u8 m_ucColor;  // offset: 0x2c
    MtTypedArray<CDataEquipElementParam> m_EquipElementParamList;  // offset: 0x30
    u8 m_ucPlusValue;  // offset: 0x50
    b8 m_bBind;  // offset: 0x51
    static MyDTI DTI;
};

class CDataItemUIDList : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataItemUIDList();
    explicit CDataItemUIDList(const char* in_strUID, u32 in_Num);
public:
    MtString m_wstrUID;  // offset: 0x8
    u32 m_unNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataItemUpdateResult : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataItemUpdateResult();
    explicit CDataItemUpdateResult(const CItemList&, s32);
public:
    CItemList m_ItemInfo;  // offset: 0x8
    s32 m_nUpdateItemNum;  // offset: 0x60
    static MyDTI DTI;
};

class CDataJewelryEquipLimit : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataJewelryEquipLimit();
    explicit CDataJewelryEquipLimit(u8, u8);
public:
    u8 m_ucJewelryType;  // offset: 0x8
    u8 m_ucEquipNumMax;  // offset: 0x9
    static MyDTI DTI;
};

class CDataMoveItemUID : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataMoveItemUID();
    explicit CDataMoveItemUID(const char*, u32, u16);
public:
    MtString m_wstrUID;  // offset: 0x8
    u32 m_unNum;  // offset: 0x10
    u16 m_usSlotNo;  // offset: 0x14
    static MyDTI DTI;
};

class CDataMoveItemUIDFromTo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataMoveItemUIDFromTo();
    explicit CDataMoveItemUIDFromTo(const char*, u32, u8, u8, u16);
public:
    MtString m_wstrUID;  // offset: 0x8
    u32 m_unNum;  // offset: 0x10
    u8 m_ucSrcStorageType;  // offset: 0x14
    u8 m_ucDstStorageType;  // offset: 0x15
    u16 m_usSlotNo;  // offset: 0x16
    static MyDTI DTI;
};

class CDataMoveSlotItem : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataMoveSlotItem();
    explicit CDataMoveSlotItem(const char*, u32, u8, u16);
public:
    MtString m_wstrUID;  // offset: 0x8
    u32 m_unNum;  // offset: 0x10
    u8 m_ucStorageType;  // offset: 0x14
    u16 m_usSlotNo;  // offset: 0x16
    static MyDTI DTI;
};

class CDataMoveSlotItemResult : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataMoveSlotItemResult();
    explicit CDataMoveSlotItemResult(const char*, u32, u32, u8, u8, u16);
public:
    MtString m_wstrUID;  // offset: 0x8
    u32 m_unItemID;  // offset: 0x10
    u32 m_unItemNum;  // offset: 0x14
    u8 m_ucStorageType;  // offset: 0x18
    u8 m_ucSlotType;  // offset: 0x19
    u16 m_usSlotNo;  // offset: 0x1a
    static MyDTI DTI;
};

class CDataPresetEquipInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataPresetEquipInfo();
    explicit CDataPresetEquipInfo(const char*, u32, u8, u8, const MtTypedArray<CDataEquipElementParam>&, u8);
public:
    MtString m_wstrItemUID;  // offset: 0x8
    u32 m_unItemID;  // offset: 0x10
    u8 m_ucEquipSlotNo;  // offset: 0x14
    u8 m_ucColor;  // offset: 0x15
    MtTypedArray<CDataEquipElementParam> m_EquipElementParamList;  // offset: 0x18
    u8 m_ucPlusValue;  // offset: 0x38
    static MyDTI DTI;
};

class CDataS2CCharacterEquipInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataS2CCharacterEquipInfo();
    explicit CDataS2CCharacterEquipInfo(const char*, u8, u8);
public:
    MtString m_wstrEquipItemUID;  // offset: 0x8
    u8 m_ucEquipCategory;  // offset: 0x10
    u8 m_ucEquipType;  // offset: 0x11
    static MyDTI DTI;
};

class CDataS2CPawnEquipInfo : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataS2CPawnEquipInfo();
    explicit CDataS2CPawnEquipInfo(u32, const MtTypedArray<CDataS2CCharacterEquipInfo>&, const MtTypedArray<CDataEquipJobItem>&);
public:
    u32 m_unPawnID;  // offset: 0x8
    MtTypedArray<CDataS2CCharacterEquipInfo> m_CharacterEquipList;  // offset: 0x10
    MtTypedArray<CDataEquipJobItem> m_EquipJobItemList;  // offset: 0x30
    static MyDTI DTI;
};

class CDataStorageItemUIDList : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataStorageItemUIDList();
    explicit CDataStorageItemUIDList(const char* in_strUID, u32 in_Num, u8 in_StorageType, u16 in_SlotNo);
public:
    MtString m_wstrUID;  // offset: 0x8
    u32 m_unNum;  // offset: 0x10
    u8 m_ucStorageType;  // offset: 0x14
    u16 m_usSlotNo;  // offset: 0x16
    static MyDTI DTI;
};

class CDataEquipPreset : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataEquipPreset();
    explicit CDataEquipPreset(u32, const char*, u8, const MtTypedArray<CDataPresetEquipInfo>&, const MtTypedArray<CDataEquipJobItem>&);
public:
    u32 m_unPresetNo;  // offset: 0x8
    MtString m_wstrPresetName;  // offset: 0x10
    u8 m_ucJob;  // offset: 0x18
    MtTypedArray<CDataPresetEquipInfo> m_PresetEquipInfoList;  // offset: 0x20
    MtTypedArray<CDataEquipJobItem> m_PresetJobItemList;  // offset: 0x40
    static MyDTI DTI;
};

inline void* CDataC2SChangeCharacterEquipInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataC2SChangeCharacterEquipInfo::CDataC2SChangeCharacterEquipInfo() {
    this->m_ucEquipCategory = 0;
    this->m_ucEquipType = 0;
}

inline void* CDataChangeEquipJobItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataChangeEquipJobItem::CDataChangeEquipJobItem() {
    this->m_ucEquipSlotNo = 0;
}

inline void* CDataCharacterItemSlotInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterItemSlotInfo::CDataCharacterItemSlotInfo() {
    this->m_ucStorageType = 0;
    this->m_usSlotMax = 0;
}

inline void* CDataEquipBindNotice::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEquipBindNotice::CDataEquipBindNotice() {
    this->m_unEquipPawnID = 0;
    this->m_bBind = false;
    this->m_ucStorageType = 0;
    this->m_usSlotNo = 0;
    this->m_unEquipCharacterID = 0;
}

inline void* CDataEquipElementParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEquipElementParam::CDataEquipElementParam() {
    this->m_ucSlotNo = 0;
    this->m_unItemID = 0;
}

inline void* CDataEquipItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEquipItemInfo::CDataEquipItemInfo() : m_ucEquipType(static_cast<u8>(0)), m_ucEquipSlot(static_cast<u8>(0)), m_unItemID(0u), m_ucColor(static_cast<u8>(0)), m_ucPlusValue(static_cast<u8>(0)) {
}

inline void* CDataEquipJobItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEquipJobItem::CDataEquipJobItem() {
    this->m_unJobItemID = 0;
    this->m_ucEquipSlotNo = 0;
}

inline void* CDataEquipPreset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEquipPreset::CDataEquipPreset() : m_unPresetNo(0u), m_ucJob(static_cast<u8>(0)) {
}

inline void* CDataFurnitureLayout::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFurnitureLayout::CDataFurnitureLayout() {
    this->m_unItemID = 0;
    this->m_unOmID = 0;
    this->m_ucLayoutID = 0;
}

inline void* CDataFurnitureLayoutData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFurnitureLayoutData::CDataFurnitureLayoutData() {
    this->m_unItemID = 0;
    this->m_ucLayoutID = 0;
}

inline void* CDataFurnitureRecipe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFurnitureRecipe::CDataFurnitureRecipe() {
    this->m_unRecipeID = 0;
    this->m_unItemID = 0;
    this->m_unFurnitureItemID = 0;
}

inline void* CDataGameItemStorage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGameItemStorage::CDataGameItemStorage() {
    this->m_ucStorageType = 0;
}

inline void* CDataGameItemStorageInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGameItemStorageInfo::CDataGameItemStorageInfo() {
    this->m_usUsedSlotNum = 0;
    this->m_usMaxSlotNum = 0;
}

inline void* CDataItemEquipElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataItemEquipElement::CDataItemEquipElement() {
}

inline void* CDataItemList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataItemUIDList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataItemUIDList::CDataItemUIDList() {
    this->m_unNum = 0;
}

inline void* CDataItemUpdateResult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataJewelryEquipLimit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJewelryEquipLimit::CDataJewelryEquipLimit() {
    this->m_ucJewelryType = 0;
    this->m_ucEquipNumMax = 0;
}

inline void* CDataMoveItemUID::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMoveItemUID::CDataMoveItemUID() {
    this->m_unNum = 0;
    this->m_usSlotNo = 0;
}

inline void* CDataMoveItemUIDFromTo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMoveItemUIDFromTo::CDataMoveItemUIDFromTo() {
    this->m_unNum = 0;
    this->m_ucSrcStorageType = 0;
    this->m_ucDstStorageType = 0;
    this->m_usSlotNo = 0;
}

inline void* CDataMoveSlotItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMoveSlotItem::CDataMoveSlotItem() {
    this->m_unNum = 0;
    this->m_ucStorageType = 0;
    this->m_usSlotNo = 0;
}

inline void* CDataMoveSlotItemResult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMoveSlotItemResult::CDataMoveSlotItemResult() {
    this->m_ucStorageType = 0;
    this->m_ucSlotType = 0;
    this->m_usSlotNo = 0;
    this->m_unItemID = 0;
    this->m_unItemNum = 0;
}

inline void* CDataPresetEquipInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataS2CCharacterEquipInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataS2CCharacterEquipInfo::CDataS2CCharacterEquipInfo() {
    this->m_ucEquipCategory = 0;
    this->m_ucEquipType = 0;
}

inline void* CDataS2CPawnEquipInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataS2CPawnEquipInfo::CDataS2CPawnEquipInfo() : m_unPawnID(0u) {
}

inline void* CDataStorageItemUIDList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataStorageItemUIDList::CDataStorageItemUIDList() {
    this->m_unNum = 0;
    this->m_ucStorageType = 0;
    this->m_usSlotNo = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataC2SChangeCharacterEquipInfo::CDataC2SChangeCharacterEquipInfo(const char* in_strEquipItemUID, u8 in_EquipCategory, u8 in_EquipType) : m_wstrEquipItemUID(in_strEquipItemUID), m_ucEquipCategory(in_EquipCategory), m_ucEquipType(in_EquipType) {
}

inline CDataEquipElementParam::CDataEquipElementParam(u8 in_SlotNo, u32 in_ItemID) {
    m_ucSlotNo = in_SlotNo;
    m_unItemID = in_ItemID;
}

inline CDataGameItemStorage::CDataGameItemStorage(u8 in_StorageType) {
    m_ucStorageType = in_StorageType;
}

inline CDataItemList::CDataItemList() : m_ucStorageType(0), m_usSlotNo(0), m_unItemID(0), m_unItemNum(0), m_unEquipCharacterID(0), m_unEquipPawnID(0), m_unEquipPoint(0), m_ucColor(0), m_ucPlusValue(0), m_bBind(false) {
}

inline CDataItemUIDList::CDataItemUIDList(const char* in_strUID, u32 in_Num) : m_wstrUID(in_strUID), m_unNum(in_Num) {
}

inline CDataItemUpdateResult::CDataItemUpdateResult() : m_nUpdateItemNum(0) {
}

inline CDataPresetEquipInfo::CDataPresetEquipInfo() : m_unItemID(0), m_ucEquipSlotNo(0), m_ucColor(0), m_ucPlusValue(0) {
}

inline CDataStorageItemUIDList::CDataStorageItemUIDList(const char* in_strUID, u32 in_Num, u8 in_StorageType, u16 in_SlotNo) : m_wstrUID(in_strUID) {
    m_unNum = in_Num;
    m_ucStorageType = in_StorageType;
    m_usSlotNo = in_SlotNo;
}

inline MtAllocator* CDataC2SChangeCharacterEquipInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataC2SChangeCharacterEquipInfo::DTI);
}

inline void CDataC2SChangeCharacterEquipInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataC2SChangeCharacterEquipInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataChangeEquipJobItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataChangeEquipJobItem::DTI);
}

inline void CDataChangeEquipJobItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataChangeEquipJobItem::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCharacterItemSlotInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterItemSlotInfo::DTI);
}

inline MtAllocator* CDataEquipBindNotice::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipBindNotice::DTI);
}

inline MtAllocator* CDataEquipElementParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipElementParam::DTI);
}

inline MtAllocator* CDataEquipItemInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipItemInfo::DTI);
}

inline MtAllocator* CDataEquipJobItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipJobItem::DTI);
}

inline MtAllocator* CDataEquipPreset::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEquipPreset::DTI);
}

inline MtAllocator* CDataFurnitureLayout::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFurnitureLayout::DTI);
}

inline MtAllocator* CDataFurnitureLayoutData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFurnitureLayoutData::DTI);
}

inline void* CDataFurnitureRecipe::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataFurnitureRecipe::DTI)->memAlloc(sz, align, ::CDataFurnitureRecipe::DTI.::MtDTI::getID());
}

inline void CDataFurnitureRecipe::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataFurnitureRecipe::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataGameItemStorage::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGameItemStorage::DTI);
}

inline MtAllocator* CDataGameItemStorageInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGameItemStorageInfo::DTI);
}

inline MtAllocator* CDataItemEquipElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataItemEquipElement::DTI);
}

inline MtAllocator* CDataItemList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataItemList::DTI);
}

inline MtAllocator* CDataItemUIDList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataItemUIDList::DTI);
}

inline MtAllocator* CDataItemUpdateResult::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataItemUpdateResult::DTI);
}

inline MtAllocator* CDataJewelryEquipLimit::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJewelryEquipLimit::DTI);
}

inline void* CDataMoveItemUID::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMoveItemUID::DTI)->memAlloc(sz, align, ::CDataMoveItemUID::DTI.::MtDTI::getID());
}

inline void CDataMoveItemUID::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataMoveItemUID::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataMoveItemUIDFromTo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMoveItemUIDFromTo::DTI);
}

inline void* CDataMoveSlotItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMoveSlotItem::DTI)->memAlloc(sz, align, ::CDataMoveSlotItem::DTI.::MtDTI::getID());
}

inline void CDataMoveSlotItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataMoveSlotItem::DTI)->memFree(p_addr);
}

inline void* CDataMoveSlotItemResult::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMoveSlotItemResult::DTI)->memAlloc(sz, align, ::CDataMoveSlotItemResult::DTI.::MtDTI::getID());
}

inline void CDataMoveSlotItemResult::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataMoveSlotItemResult::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataPresetEquipInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPresetEquipInfo::DTI);
}

inline MtAllocator* CDataS2CCharacterEquipInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataS2CCharacterEquipInfo::DTI);
}

inline MtAllocator* CDataS2CPawnEquipInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataS2CPawnEquipInfo::DTI);
}

inline MtAllocator* CDataStorageItemUIDList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataStorageItemUIDList::DTI);
}

template <> inline int nPacket::Write<CDataEquipElementParam>(CPacket& packet, const MtTypedArray<CDataEquipElementParam>& mtar);

template <> inline int nPacket::Write<CDataEquipElementParam>(CPacket& packet, const CDataEquipElementParam& d) {
    if (::nPacket::Write(packet, d.m_ucSlotNo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unItemID) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataEquipElementParam>(CPacket& packet, CDataEquipElementParam& d) {
    if (::nPacket::Read(packet, d.m_ucSlotNo) != 0) {
        return ::nPacket::Read(packet, d.m_unItemID) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataEquipItemInfo>(CPacket& packet, const CDataEquipItemInfo& d) {
    if (::nPacket::Write(packet, d.m_ucEquipType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEquipSlot) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unItemID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucColor) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucPlusValue) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_EquipElementParamList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataEquipItemInfo>(CPacket& packet, CDataEquipItemInfo& d) {
    if (::nPacket::Read(packet, d.m_ucEquipType) != 0) {
        if (::nPacket::Read(packet, d.m_ucEquipSlot) != 0) {
            if (::nPacket::Read(packet, d.m_unItemID) != 0) {
                if (::nPacket::Read(packet, d.m_ucColor) != 0) {
                    if (::nPacket::Read(packet, d.m_ucPlusValue) != 0) {
                        return ::nPacket::Read(packet, d.m_EquipElementParamList) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataItemList>(CPacket& packet, CDataItemList& d) {
    if (::nPacket::Read(packet, d.m_ucStorageType) != 0) {
        if (::nPacket::Read(packet, d.m_usSlotNo) != 0) {
            if (::nPacket::Read(packet, d.m_wstrUID) != 0) {
                if (::nPacket::Read(packet, d.m_unItemID) != 0) {
                    if (::nPacket::Read(packet, d.m_unItemNum) != 0) {
                        if (::nPacket::Read(packet, d.m_unEquipCharacterID) != 0) {
                            if (::nPacket::Read(packet, d.m_unEquipPawnID) != 0) {
                                if (::nPacket::Read(packet, d.m_unEquipPoint) != 0) {
                                    if (::nPacket::Read(packet, d.m_ucColor) != 0) {
                                        if (::nPacket::Read(packet, d.m_EquipElementParamList) != 0) {
                                            if (::nPacket::Read(packet, d.m_ucPlusValue) != 0) {
                                                return ::nPacket::Read(packet, d.m_bBind) != 0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataItemUpdateResult>(CPacket& packet, CDataItemUpdateResult& d) {
    if (::nPacket::Read(packet, d.m_ItemInfo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nUpdateItemNum) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataItemUIDList>(CPacket& packet, const CDataItemUIDList& d) {
    if (::nPacket::Write(packet, d.m_wstrUID) != 0) {
        if (::nPacket::Write(packet, d.m_unNum) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataStorageItemUIDList>(CPacket& packet, const CDataStorageItemUIDList& d) {
    if (::nPacket::Write(packet, d.m_wstrUID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucStorageType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usSlotNo) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Write<CDataC2SChangeCharacterEquipInfo>(CPacket& packet, const CDataC2SChangeCharacterEquipInfo& d) {
    if (::nPacket::Write(packet, d.m_wstrEquipItemUID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEquipCategory) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEquipType) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Write<CDataChangeEquipJobItem>(CPacket& packet, const CDataChangeEquipJobItem& d) {
    if (::nPacket::Write(packet, d.m_wstrEquipJobItemUID) != 0) {
        if (::nPacket::Write(packet, d.m_ucEquipSlotNo) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataS2CCharacterEquipInfo>(CPacket& packet, CDataS2CCharacterEquipInfo& d) {
    if (::nPacket::Read(packet, d.m_wstrEquipItemUID) != 0) {
        if (::nPacket::Read(packet, d.m_ucEquipCategory) != 0) {
            return ::nPacket::Read(packet, d.m_ucEquipType) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataEquipJobItem>(CPacket& packet, const CDataEquipJobItem& d) {
    if (::nPacket::Write(packet, d.m_unJobItemID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEquipSlotNo) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataEquipJobItem>(CPacket& packet, CDataEquipJobItem& d) {
    if (::nPacket::Read(packet, d.m_unJobItemID) != 0) {
        return ::nPacket::Read(packet, d.m_ucEquipSlotNo) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataS2CPawnEquipInfo>(CPacket& packet, CDataS2CPawnEquipInfo& d) {
    if (::nPacket::Read(packet, d.m_unPawnID) != 0) {
        if (::nPacket::Read(packet, d.m_CharacterEquipList) != 0) {
            return ::nPacket::Read(packet, d.m_EquipJobItemList) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPresetEquipInfo>(CPacket& packet, CDataPresetEquipInfo& d) {
    if (::nPacket::Read(packet, d.m_wstrItemUID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unItemID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEquipSlotNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucColor) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_EquipElementParamList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPlusValue) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataEquipPreset>(CPacket& packet, CDataEquipPreset& d) {
    if (::nPacket::Read(packet, d.m_unPresetNo) != 0) {
        if (::nPacket::Read(packet, d.m_wstrPresetName) != 0) {
            if (::nPacket::Read(packet, d.m_ucJob) != 0) {
                if (::nPacket::Read(packet, d.m_PresetEquipInfoList) != 0) {
                    return ::nPacket::Read(packet, d.m_PresetJobItemList) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataItemEquipElement>(CPacket& packet, CDataItemEquipElement& d) {
    if (::nPacket::Read(packet, d.m_wstrItemUID) != 0) {
        return ::nPacket::Read(packet, d.m_EquipElementList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataEquipBindNotice>(CPacket& packet, CDataEquipBindNotice& d) {
    if (::nPacket::Read(packet, d.m_wstrUID) != 0) {
        if (::nPacket::Read(packet, d.m_bBind) != 0) {
            if (::nPacket::Read(packet, d.m_ucStorageType) != 0) {
                if (::nPacket::Read(packet, d.m_usSlotNo) != 0) {
                    if (::nPacket::Read(packet, d.m_unEquipCharacterID) != 0) {
                        return ::nPacket::Read(packet, d.m_unEquipPawnID) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataCharacterItemSlotInfo>(CPacket& packet, const CDataCharacterItemSlotInfo& d) {
    if (::nPacket::Write(packet, d.m_ucStorageType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usSlotMax) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataCharacterItemSlotInfo>(CPacket& packet, CDataCharacterItemSlotInfo& d) {
    if (::nPacket::Read(packet, d.m_ucStorageType) != 0) {
        return ::nPacket::Read(packet, d.m_usSlotMax) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataGameItemStorageInfo>(CPacket& packet, CDataGameItemStorageInfo& d) {
    if (::nPacket::Read(packet, d.m_GameItemStorage.m_ucStorageType) != 0) {
        if (::nPacket::Read(packet, d.m_usUsedSlotNum) != 0) {
            return ::nPacket::Read(packet, d.m_usMaxSlotNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataFurnitureLayoutData>(CPacket& packet, const CDataFurnitureLayoutData& d) {
    if (::nPacket::Write(packet, d.m_unItemID) != 0) {
        if (::nPacket::Write(packet, d.m_ucLayoutID) != 0) {
            packet.Update();
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataFurnitureLayout>(CPacket& packet, CDataFurnitureLayout& d) {
    if (::nPacket::Read(packet, d.m_unItemID) != 0) {
        if (::nPacket::Read(packet, d.m_unOmID) != 0) {
            return ::nPacket::Read(packet, d.m_ucLayoutID) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataJewelryEquipLimit>(CPacket& packet, CDataJewelryEquipLimit& d) {
    if (::nPacket::Read(packet, d.m_ucJewelryType) != 0) {
        return ::nPacket::Read(packet, d.m_ucEquipNumMax) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataItemUIDList>(CPacket& packet, const MtTypedArray<CDataItemUIDList>& mtar) {
    u32 num = mtar.mLength;
    if (num > mtar.mBufsiz) {
        return 0;
    }
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}

template <> inline int nPacket::Write<CDataChangeEquipJobItem>(CPacket& packet, const MtTypedArray<CDataChangeEquipJobItem>& mtar) {
    u32 num = mtar.mLength;
    if (num > mtar.mBufsiz) {
        return 0;
    }
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}

template <> inline int nPacket::Write<CDataFurnitureLayoutData>(CPacket& packet, const MtTypedArray<CDataFurnitureLayoutData>& mtar) {
    u32 num = mtar.mLength;
    if (num > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, num);
    if (nRet > 0) {
        for (u32 i = 0; i < num; i++) {
            ::nPacket::Write(packet, *mtar.at(i));
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataEquipJobItem>(CPacket& packet, const MtTypedArray<CDataEquipJobItem>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataEquipJobItem& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataEquipItemInfo>(CPacket& packet, const MtTypedArray<CDataEquipItemInfo>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataEquipItemInfo& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataEquipElementParam>(CPacket& packet, const MtTypedArray<CDataEquipElementParam>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataEquipElementParam& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataCharacterItemSlotInfo>(CPacket& packet, const MtTypedArray<CDataCharacterItemSlotInfo>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataCharacterItemSlotInfo& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> int nPacket::Write<CDataStorageItemUIDList>(CPacket& packet, const MtTypedArray<CDataStorageItemUIDList>& mtar);

template <> int nPacket::Write<CDataC2SChangeCharacterEquipInfo>(CPacket& packet, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& mtar);
